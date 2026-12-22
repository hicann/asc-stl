#!/usr/bin/env python3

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
"""Profile five full, freshly constructed cases in one msprof process; keep every launched stage."""
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
from functools import lru_cache
import json
import logging
import math
from pathlib import Path
import re
import statistics
import subprocess
import sys


@lru_cache(maxsize=None)
def kernel_matches(expected, symbol):
    if expected == symbol:
        return True
    signature = subprocess.check_output(["c++filt", "--no-params", symbol], text=True).strip()
    while "<" in signature:
        stripped = re.sub(r"<[^<>]*>", "", signature)
        if signature == stripped:
            return False
        signature = stripped
    return signature.rsplit("::", 1)[-1] == expected


def read_cases(log, variant, n):
    starts = re.compile(r"Start profiling on device (\d+), kernel: (\S+)")
    targets = [(phase, i) for phase in ("warmup", "sample") for i in range(1, 6)]
    observed = []
    active = None
    successes = 0
    all_names = []
    devices = set()
    for line in log.splitlines():
        if line.startswith("CASE_BEGIN "):
            _, phase, idx = line.split()
            active_expected = targets[len(observed)] if len(observed) < len(targets) else None
            if active is not None or (phase, int(idx)) != active_expected:
                raise ValueError(f"unexpected begin {line}")
            active = (phase, int(idx), [])
            successes = 0
        elif line.startswith("PASS "):
            if active is None or line != f"PASS {variant} {n}":
                raise ValueError(f"unexpected correctness receipt {line}")
            successes += 1
        elif starts.search(line):
            if active is None:
                raise ValueError("profile event outside case")
            device, name = starts.search(line).groups()
            devices.add(device)
            active[2].append(name)
            all_names.append(name)
        elif line.startswith("CASE_OK "):
            _, phase, idx = line.split()
            if active is None or active[:2] != (phase, int(idx)) or successes != 1:
                raise ValueError(f"incorrect/missing PASS for {line}")
            observed.append(active)
            active = None
    if active or [x[:2] for x in observed] != targets:
        raise ValueError("incomplete case sequence")
    if any(x[2] for x in observed[:5]):
        raise ValueError("profiler collected a warmup launch")
    return observed, devices, all_names


def check_stages(observed, stages, args):
    setup, teardown = args.setup_count, args.teardown_count
    names = observed[5][2]
    if len(names) != setup + len(stages) + teardown:
        raise ValueError(f"unexpected measured launch count: {names}")
    if any(x[2] != names for x in observed[5:]):
        raise ValueError("sample kernel sequence changed across independent invocations")
    for expect, actual in zip(stages, names[setup:setup + len(stages)]):
        if expect is not None and not kernel_matches(expect, actual):
            raise ValueError(f"expected stage containing {expect!r}, got {actual!r}")
    for expect, actual in zip(args.setup_stage, names[:setup]):
        if not kernel_matches(expect, actual):
            raise ValueError(f"unexpected setup kernel {actual!r}, expected {expect!r}")
    for expect, actual in zip(args.teardown_stage, names[setup + len(stages):]):
        if not kernel_matches(expect, actual):
            raise ValueError(f"unexpected post-compute kernel {actual!r}, expected {expect!r}")


def read_records(raw, all_names, devices):
    records = defaultdict(dict)
    launches = set(all_names)
    for file in raw.rglob("OpBasicInfo*.csv"):
        with file.open(encoding="utf-8-sig", newline="") as stream:
            rows = list(csv.DictReader(stream))
        if len(rows) != 1:
            raise ValueError(f"ambiguous BasicInfo layout: {file}")
        row = rows[0]
        raw_name = row["Op Name"]
        name = file.parent.parent.name
        if (name not in launches or not file.parent.name.isdecimal() or
                devices != {row["Device Id"]}):
            raise ValueError(f"missing per-kernel launch index: {file}")
        if raw_name != name:
            if not re.fullmatch(r"[A-Za-z_]\w*", raw_name or ""):
                raise ValueError(f"unrecognized BasicInfo kernel name {raw_name!r} in {file}")
            candidates = {s for s in launches if kernel_matches(raw_name, s)}
            if candidates != {name}:
                raise ValueError(f"ambiguous or inconsistent BasicInfo alias {raw_name!r}: {candidates} in {file}")
        index = int(file.parent.name)
        duration = float(row["Task Duration(us)"])
        if index in records[name] or not math.isfinite(duration) or duration <= 0:
            raise ValueError(f"unexpected index/duration: {file}")
        records[name][index] = {"kernel": name, "raw_kernel": raw_name, "launch_index": index, "us": duration,
                                "device": row["Device Id"], "source": str(file.relative_to(raw.parent))}
    count = Counter(all_names)
    if set(records) != set(count) or any(sorted(records[k]) != list(range(v)) for k, v in count.items()):
        raise ValueError("CSV name/launch index cardinality does not match the actual profiler launch log")
    return records


def validate(log, raw, args, stages):
    observed, devices, all_names = read_cases(log, args.variant, args.elements)
    check_stages(observed, stages, args)
    records = read_records(raw, all_names, devices)
    setup = args.setup_count
    used = Counter()
    samples = []
    for _, _, sequence in observed[5:]:
        result = {"setup": [], "stages": [], "teardown": []}
        for pos, name in enumerate(sequence):
            entry = records[name][used[name]]
            used[name] += 1
            kind = "setup" if pos < setup else "stages" if pos < setup + len(stages) else "teardown"
            result[kind].append(entry)
        result["us"] = sum(entry["us"] for entry in result["stages"])
        samples.append(result)
    return samples


def parse_args():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("app", type=Path)
    parser.add_argument("variant")
    parser.add_argument("elements", type=int)
    parser.add_argument("output", type=Path)
    stage_args = parser.add_mutually_exclusive_group(required=True)
    stage_args.add_argument("--stage", action="append", help="ordered kernel identifier or full symbol")
    stage_args.add_argument("--stages", type=int, help="number of computational stages per case")
    parser.add_argument("--setup-count", default=0, type=int)
    parser.add_argument("--teardown-count", default=0, type=int)
    parser.add_argument("--setup-stage", action="append", default=[],
                        help="ordered setup kernel identifier or full symbol")
    parser.add_argument("--teardown-stage", action="append", default=[],
                        help="ordered validation/teardown kernel identifier or full symbol")
    args = parser.parse_args()
    if args.stages is not None and args.stages < 1:
        parser.error("each call must contain at least one computational stage")
    stages = args.stage or [None] * args.stages
    if args.setup_stage:
        if args.setup_count not in (0, len(args.setup_stage)):
            parser.error("--setup-count disagrees with the number of --setup-stage entries")
        args.setup_count = len(args.setup_stage)
    if args.teardown_stage:
        if args.teardown_count not in (0, len(args.teardown_stage)):
            parser.error("--teardown-count disagrees with the number of --teardown-stage entries")
        args.teardown_count = len(args.teardown_stage)
    count = 5 * (args.setup_count + len(stages) + args.teardown_count)
    if min(args.setup_count, args.teardown_count) < 0 or not (0 < count <= 1000):
        parser.error("unsupported stage counts")
    return args, stages, count


def main():
    args, stages, count = parse_args()
    app = args.app.resolve(strict=True)
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=False)
    raw = out / "raw"
    raw.mkdir()
    cmd = ["msprof", "op", "--aic-metrics=BasicInfo", "--warm-up=0", f"--launch-count={count}",
           f"--launch-skip-before-match={count}", f"--output={raw}", str(app), args.variant, str(args.elements)]
    manifest = {"app": app.name, "binary_sha256": hashlib.sha256(app.read_bytes()).hexdigest(), "backend": "asc",
                "variant": args.variant, "elements": args.elements, "command": cmd,
                "application_warmups": 5, "profiler_warmups": 0, "independent_samples": 5,
                "stages_expected": stages, "setup_count": args.setup_count, "teardown_count": args.teardown_count,
                "setup_expected": args.setup_stage, "teardown_expected": args.teardown_stage,
                "timing_scope": ("sum of serial compute-kernel device durations, "
                                 "excluding host, setup, teardown and gaps")}
    build_manifest = app.parent / "build-manifest.json"
    if build_manifest.is_file():
        provenance = json.loads(build_manifest.read_text())
        if provenance["binary_sha256"] != manifest["binary_sha256"]:
            raise ValueError("repeat driver's build receipt does not match its binary")
        (out / "build-manifest.json").write_bytes(build_manifest.read_bytes())
    (out / "manifest.json").write_text(json.dumps(manifest, indent=2))
    logpath = out / "run.log"
    with logpath.open("w") as stream:
        proc = subprocess.run(cmd, stdout=stream, stderr=subprocess.STDOUT, cwd=out)
    try:
        if proc.returncode:
            raise ValueError(f"msprof exit {proc.returncode}")
        samples = validate(logpath.read_text(errors="replace"), raw, args, stages)
    except (KeyError, OSError, ValueError) as exc:
        (out / "failure.json").write_text(json.dumps({"error": str(exc)}, indent=2))
        logging.basicConfig(format="%(message)s")
        logging.error("Rejected capture: %s", exc)
        return 1
    if hashlib.sha256(app.read_bytes()).hexdigest() != manifest["binary_sha256"]:
        raise RuntimeError("benchmark executable changed during measurement")
    result = {**manifest, "samples": samples, "median_us": statistics.median(x["us"] for x in samples)}
    (out / "result.json").write_text(json.dumps(result, indent=2))
    logging.basicConfig(level=logging.INFO, format="%(message)s", stream=sys.stdout)
    logging.info("PASS %s %d / 5 fresh samples / median %s us", args.variant, args.elements, result["median_us"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
