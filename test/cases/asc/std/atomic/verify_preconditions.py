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
import itertools
import subprocess
import sys
import tempfile
from pathlib import Path


def verify_orders(exe, invalid, flags):
    for cases, orders, diagnostic in invalid:
        for case, order in itertools.product(cases, orders):
            result = subprocess.run([exe, case, order], capture_output=True, cwd=exe.parent)
            if (result.returncode == 0 or b"ASC-STL precondition failed:" not in result.stderr
                    or diagnostic not in result.stderr):
                raise RuntimeError(f"missing {case} diagnostic for order {order} and {flags}")


def main():
    compiler, include, standard = sys.argv[1:]
    source = Path(__file__).with_name("preconditions.cpp")
    consume, acquire, release, acq_rel = ("1", "2", "3", "4")
    invalid = [
        (("load", "ref-load", "flag-test", "free-load", "free-flag-test"), (release, acq_rel), b"load order"),
        (("store", "ref-store", "flag-clear", "free-store", "free-flag-clear"),
         (consume, acquire, acq_rel), b"store order"),
        (("strong", "weak", "narrow", "ref-strong", "ref-weak", "free-strong", "free-weak"),
         (release, acq_rel), b"compare-exchange failure order"),
    ]
    with tempfile.TemporaryDirectory() as directory:
        exe = Path(directory) / "check"
        for flags, enabled in [
            ([], False),
            (["-Dasc_stl_lib_enable_device_assertions"], False),
            (["-Dasc_stl_lib_enable_host_assertions", "-DNDEBUG"], True),
            (["-Dasc_stl_lib_enable_assertions"], True),
        ]:
            subprocess.run([compiler, f"-std=c++{standard}", "-Werror", "-O2", f"-I{include}",
                            *flags, source, "-o", exe], check=True)
            subprocess.run([exe], check=True)
            if enabled:
                verify_orders(exe, invalid, flags)


if __name__ == "__main__":
    main()
