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
"""Run ASC-STL benchmarks on an Ascend device and save correctness or profiler results."""
import argparse
import json
import logging
from pathlib import Path
import subprocess
import sys

from support.repeat_build import ensure_driver


ROOT = Path(__file__).resolve().parent


def verify(executable, variant, elements, output):
    output.mkdir(parents=True)
    log = output / "run.log"
    with log.open("w") as stream:
        result = subprocess.run([executable, variant, str(elements)], stdout=stream,
                                stderr=subprocess.STDOUT, timeout=240)
    if result.returncode or f"PASS {variant} {elements}" not in log.read_text().splitlines():
        raise RuntimeError(f"correctness check failed; see {log}")


def profile(build, case, variant, elements, output):
    driver = ensure_driver(build, case["target"], build / "repeat-drivers")
    kernels = case.get("variant_expected_kernels", {}).get(variant, case["expected_kernels"])
    if case["target"] == "bench_sort_basic":
        tiles = (elements + 31) // 32
        kernels = ["sort_tiles"] + ["merge_tiles"] * (tiles - 1).bit_length()
    command = [sys.executable, ROOT / "support/profile_repeated.py", driver,
               variant, str(elements), output]
    for kernel in case.get("setup_kernels", []):
        command.extend(["--setup-stage", kernel])
    for kernel in kernels:
        command.extend(["--stage", kernel])
    for kernel in case.get("validation_kernels", []):
        command.extend(["--teardown-stage", kernel])
    subprocess.run(command, check=True)


def main():
    logging.basicConfig(level=logging.INFO, format="%(message)s", stream=sys.stdout)
    cases = json.loads((ROOT / "cases.json").read_text())
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path, help="CMake build directory")
    parser.add_argument("output", type=Path, help="directory for new results")
    parser.add_argument("--case", choices=sorted(cases), help="default: all benchmarks")
    parser.add_argument("--all-variants", action="store_true", help="default: representative variant")
    parser.add_argument("--elements", type=int, help="override the number of input elements")
    parser.add_argument("--verify-only", action="store_true", help="check outputs without profiling")
    args = parser.parse_args()
    if args.elements is not None and args.elements < 1:
        parser.error("--elements must be positive")
    build = args.build.resolve(strict=True)
    names = [args.case] if args.case else cases
    for name in names:
        case = cases[name]
        variants = case["variants"] if args.all_variants else [case["profile_variant"]]
        elements = case["elements"] if args.elements is None else args.elements
        for variant in variants:
            mode = "verify" if args.verify_only else "profile"
            output = args.output.resolve() / name / f"{variant}-{elements}" / mode
            if output.exists():
                parser.error(f"result already exists: {output}")
            if args.verify_only:
                verify(build / case["target"], variant, elements, output)
            else:
                profile(build, case, variant, elements, output)
            logging.info("PASS %s %s %s", name, variant, elements)


if __name__ == "__main__":
    main()
