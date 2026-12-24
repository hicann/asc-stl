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
import re
import subprocess
import sys
import tempfile
from pathlib import Path


def verify_diagnostics(exe, cases, flags):
    for case in cases:
        result = subprocess.run([exe, case], capture_output=True, cwd=exe.parent, timeout=10)
        if result.returncode == 0 or b"ASC-STL precondition failed:" not in result.stderr:
            raise RuntimeError(f"missing {case} diagnostic for {flags}")


def verify_configuration(command, source, exe, cases, configuration):
    flags, enabled = configuration
    subprocess.run([*command, f"-Dasc_stl_lib_test_expect_check={int(enabled)}", *flags, source, "-o", exe], check=True)
    subprocess.run([exe], check=True, timeout=10)
    if source.name == "contract_checks.cpp":
        # operator[] must still terminate on storage exhaustion with checks disabled.
        failed = subprocess.run([exe, "--exhausted"], capture_output=True, cwd=exe.parent, timeout=10)
        if failed.returncode != 83:
            raise RuntimeError(f"unordered_map::operator[] did not terminate for {flags}")
    if enabled:
        verify_diagnostics(exe, cases, flags)


def main():
    filename, compiler, include, standard = sys.argv[1:]
    source = Path(filename).resolve()
    pattern = r"^\s+asc_stl_lib_test_check_invalid\((.+)\);$"
    cases = re.findall(pattern, source.read_text(encoding="utf-8"), re.MULTILINE)
    if not cases or len(set(cases)) != len(cases):
        raise RuntimeError(f"missing or duplicate cases in {source}")
    configurations = [
        ([], False),
        (["-Dasc_stl_lib_enable_device_assertions"], False),
        (["-Dasc_stl_lib_enable_host_assertions", "-DNDEBUG"], True),
        (["-Dasc_stl_lib_enable_assertions"], True),
    ]
    if source.name != "contract_checks.cpp":
        configurations.extend([(["-DDEBUG"], True), (["-D_DEBUG"], True)])
    command = [compiler, f"-std=c++{standard}", "-O2", f"-I{include}"]
    with tempfile.TemporaryDirectory() as directory:
        exe = Path(directory) / "contracts"
        for configuration in configurations:
            verify_configuration(command, source, exe, cases, configuration)


if __name__ == "__main__":
    main()
