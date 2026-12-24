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


CASES = ("out-of-bounds", "extent", "latch", "add", "stride", "comparator",
         "gcd", "magnitude", "zero-stride", "too-long", "pair", "index",
         "negative-stride", "wrapped-range", "reversed-pair", "big-endpoint",
         "direct-index", "fixed-negative-index", "very-wide-index")


def verify_diagnostics(exe, cases, flags):
    for case in cases:
        result = subprocess.run([exe, case], capture_output=True, cwd=exe.parent, timeout=10)
        if result.returncode == 0 or b"ASC-STL precondition failed:" not in result.stderr:
            raise RuntimeError(f"missing {case} diagnostic for {flags}")


def main():
    compiler, include, standard = sys.argv[1:]
    source = Path(__file__).with_name("precondition.cpp")
    with tempfile.TemporaryDirectory() as directory:
        exe = Path(directory) / "check"
        for flags, enabled in [
            ([], False),
            (["-Dasc_stl_lib_enable_device_assertions"], False),
            (["-Dasc_stl_lib_enable_host_assertions", "-DNDEBUG"], True),
            (["-Dasc_stl_lib_enable_assertions"], True),
            (["-DDEBUG"], True),
            (["-D_DEBUG"], True),
        ]:
            for order in ([], ["-Dasc_stl_lib_test_span_first"]):
                subprocess.run([compiler, f"-std=c++{standard}", "-O2", f"-I{include}",
                                f"-Dasc_stl_lib_test_expect_check={int(enabled)}", *order, *flags,
                                source, "-o", exe], check=True)
                subprocess.run([exe], check=True)
                verify_diagnostics(exe, CASES if enabled else (), [*flags, *order])


def verify_cases(filename, cases):
    compiler, include, standard = sys.argv[1:]
    source = Path(__file__).with_name(filename)
    with tempfile.TemporaryDirectory() as directory:
        exe = Path(directory) / "check"
        for flags in ([], ["-Dasc_stl_lib_enable_host_assertions", "-DNDEBUG"]):
            subprocess.run([compiler, f"-std=c++{standard}", "-O2", f"-I{include}",
                            *flags, source, "-o", exe], check=True)
            subprocess.run([exe], check=True, timeout=10)
            if flags:
                verify_diagnostics(exe, cases, flags)


if __name__ == "__main__":
    main()
    verify_cases("sync_preconditions.cpp",
                 ("latch-negative", "latch-overflow", "barrier-init", "barrier-zero",
                  "barrier-overflow", "barrier-drop", "stale-token", "permits-negative",
                  "permits-init", "release-negative", "release-overflow"))
    verify_cases("access_preconditions.cpp",
                 ("optional-deref", "optional-ref", "expected-no-value", "expected-no-error",
                  "bit-write", "bit-read", "view-null", "view-index", "view-front", "view-back",
                  "view-prefix", "view-suffix"))
