# Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# SPDX-License-Identifier: Apache-2.0
"""Relink a built bench with an isolated, reusable ACL session and fresh case inputs."""
import argparse
import fcntl
import hashlib
import json
import logging
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile


def sha256(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()


def link_args(build, target):
    instructions = build / f"CMakeFiles/{target}.dir/link.txt"
    if instructions.exists():
        return shlex.split(instructions.read_text())
    if (build / "build.ninja").exists():
        lines = subprocess.check_output(["ninja", "-t", "commands", target], cwd=build, text=True).splitlines()
        parts = shlex.split(lines[-1])
        if parts[:2] == [":", "&&"]:
            parts = parts[2:]
        if parts[-2:] == ["&&", ":"]:
            parts = parts[:-2]
        if "&&" not in parts and "-o" in parts:
            return parts
    raise ValueError(f"cannot read CMake link instructions for {target}")


def inputs(build, target):
    link = link_args(build, target)
    objects = {str((build / token).resolve()): sha256((build / token).resolve())
               for token in link if token.endswith(".o")}
    if not objects:
        raise ValueError("link command has no explicit object files")
    driver = Path(__file__).resolve().with_name("repeat_driver.cpp")
    return {"target": target, "original_link": link, "objects": objects,
            "original_binary_sha256": sha256(build / target), "driver_sha256": sha256(driver),
            "builder_sha256": sha256(Path(__file__).resolve())}


def relink(build, target, out, signature):
    header = os.environ.get("ASCEND_HOME_PATH")
    if not header:
        raise ValueError("source the CANN set_env.sh before linking")
    objects = [Path(o) for o in signature["objects"]]
    def defines_main(obj):
        syms = subprocess.check_output(["nm", "--defined-only", obj], text=True)
        return any(line.split()[-2:] == ["T", "main"] for line in syms.splitlines())
    main_obj, = (obj for obj in objects if defines_main(obj))
    case_object = out / "case.o"
    cmd = ["objcopy"]
    aliases = {"main": "bench_case_main", "aclInit": "case_init", "aclrtSetDevice": "case_set_device",
               "aclrtResetDevice": "case_reset_device", "aclFinalize": "case_finalize"}
    for original, alias in aliases.items():
        cmd += ["--redefine-sym", f"{original}={alias}"]
    subprocess.run([*cmd, str(main_obj), str(case_object)], check=True)
    driver = out / "driver.o"
    src = Path(__file__).resolve().with_name("repeat_driver.cpp")
    subprocess.run(["g++", "-std=c++17", "-O2", "-I" + header + "/include", "-c", str(src), "-o", str(driver)],
                   check=True)
    link = signature["original_link"].copy()
    index = next(i for i, a in enumerate(link) if a.endswith(".o") and (build / a).resolve() == main_obj)
    link[index:index+1] = [str(case_object), str(driver)]
    exe = out / target
    link[link.index("-o") + 1] = str(exe)
    subprocess.run(link, cwd=build, check=True)
    if inputs(build, target) != signature:
        raise RuntimeError(f"inputs changed while relinking {target}")
    manifest = {**signature, "binary_sha256": sha256(exe)}
    (out / "build-manifest.json").write_text(json.dumps(manifest, indent=2))


def ensure_driver(build, target, cache):
    build = Path(build).resolve(strict=True)
    cache = Path(cache).resolve()
    cache.mkdir(parents=True, exist_ok=True)
    with (cache / (target + ".lock")).open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        sig = inputs(build, target)
        key = hashlib.sha256(json.dumps(sig, sort_keys=True).encode()).hexdigest()
        dest = cache / target / key
        exe = dest / target
        if dest.exists():
            manifest = json.loads((dest / "build-manifest.json").read_text())
            if manifest.get("binary_sha256") != sha256(exe):
                raise RuntimeError(f"damaged cached driver at {dest}")
            return exe
        dest.parent.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=dest.parent) as scratch:
            staging = Path(scratch) / "payload"
            staging.mkdir()
            relink(build, target, staging, sig)
            staging.rename(dest)
        return exe


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("target")
    parser.add_argument("cache", type=Path)
    args = parser.parse_args()
    logging.basicConfig(level=logging.INFO, format="%(message)s", stream=sys.stdout)
    logging.info("%s", ensure_driver(args.build, args.target, args.cache))
