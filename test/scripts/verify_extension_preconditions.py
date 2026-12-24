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
import subprocess
import sys
import tempfile
from pathlib import Path

CASES = {
    "cmath": ("division", "round", "power", "sincos"),
    "memory": ("alignment", "negative", "gm", "ub", "bytes", "dimension", "coordinate",
               "wide_coordinate", "offset", "stride", "extent", "shift", "queue",
               "claim", "iterator", "distance", "bounds"),
}


def verify_invalid(exe, cases):
    for case in cases:
        result = subprocess.run([exe, case], capture_output=True, cwd=exe.parent, timeout=10)
        if result.returncode == 0 or b"ASC-STL precondition failed:" not in result.stderr:
            raise RuntimeError(f"missing precondition diagnostic for {case}")


def main():
    group, compiler, include, standard = sys.argv[1:]
    cases = CASES[group]
    test_root = Path(__file__).resolve().parents[1]
    source = test_root / "cases" / "asc" / group / "host.pass.cpp"
    with tempfile.TemporaryDirectory() as directory:
        exe = Path(directory) / "check"
        for options in ([], ["-Dasc_stl_lib_enable_host_assertions", "-DNDEBUG"]):
            subprocess.run([compiler, f"-std=c++{standard}", "-O2", f"-I{include}", f"-I{test_root}",
                            *options, source, "-o", exe], check=True)
            subprocess.run([exe, "valid"], check=True, timeout=10)
            if options:
                verify_invalid(exe, cases)


if __name__ == "__main__":
    main()
