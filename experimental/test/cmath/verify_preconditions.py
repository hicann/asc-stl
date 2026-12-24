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


def verify_failures(exe):
    for case in ("division", "round-up", "power", "alias", "log10", "ceil-log10",
                 "round-down", "sqrt", "null"):
        result = subprocess.run([exe, case], capture_output=True, cwd=exe.parent)
        if result.returncode == 0 or b"ASC-STL precondition failed:" not in result.stderr:
            raise RuntimeError(f"missing precondition diagnostic for {case}")


def main():
    compiler, root, standard = sys.argv[1:]
    root = Path(root)
    source = Path(__file__).with_name("preconditions.cpp")
    with tempfile.TemporaryDirectory() as directory:
        exe = Path(directory) / "check"
        for expr in ("integer_log10(0)", "ceil_integer_log10(-1)", "round_down(1, 0)"):
            text = f"#include <asc/cmath>\nconstexpr auto invalid = asc::{expr};\n"
            cmd = [compiler, f"-std=c++{standard}", f"-I{root / 'experimental/include'}",
                   f"-I{root / 'include'}", "-x", "c++", "-fsyntax-only", "-"]
            result = subprocess.run(cmd, input=text, capture_output=True, text=True)
            if result.returncode == 0:
                raise RuntimeError(f"invalid constant expression accepted: {expr}")
        for options in ([], ["-Dasc_stl_lib_enable_host_assertions", "-DNDEBUG"]):
            subprocess.run([compiler, f"-std=c++{standard}", "-O2", f"-I{root / 'experimental/include'}",
                            f"-I{root / 'include'}",
                            *options, source, "-o", exe], check=True)
            subprocess.run([exe, "valid"], check=True)
            if options:
                verify_failures(exe)


if __name__ == "__main__":
    main()
