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


def main():
    compiler, package = sys.argv[1:]
    source = Path(__file__).with_name("precondition_codegen.asc")
    root = source.parents[3]
    sys.path.insert(0, str(root / "test/cases/asc/std/exception"))
    from verify_device_codegen import verify_simd_trap
    objcopy = Path(package) / "tools/bisheng_compiler/bin/llvm-objcopy"
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory)
        sections = {}
        for language in ("17", "20"):
            subprocess.run([compiler, "--asc-aicore-lang", "--npu-arch=dav-3510", f"-std=c++{language}",
                            "-O2", "-Dasc_stl_lib_test_mixed", f"-I{root}/experimental/include", f"-I{root}/include",
                            "-c", source, "-o", path / f"mixed{language}.o"], check=True)
        for name in ("REFERENCE", "EMPTY", "LENGTH", "ALIGNMENT", "SECOND_OUTPUT",
                     "SAME_OUTPUT", "PARTIAL_OVERLAP"):
            kind = {"REFERENCE": "reference", "EMPTY": "disabled"}.get(name, "product")
            obj = path / f"{kind}.o"
            binary = path / f"{name}.bin"
            subprocess.run([compiler, "--asc-aicore-lang", "--cce-aicore-only", "--npu-arch=dav-3510",
                            "-std=c++17", "-O3", f"-Dasc_stl_lib_test_{name.lower()}", f"-I{root}/experimental/include",
                            f"-I{root}/include", "-c", source, "-o", obj], check=True)
            subprocess.run([objcopy, "--dump-section", f".text={binary}", obj], check=True)
            # The compiler also emits SIMT VF symbols. Inspect only the AIV entry.
            sections[kind] = binary.read_bytes()
            if kind == "product":
                verify_simd_trap(objcopy.with_name("llvm-objdump"), path, sections, "check_math_precondition")


if __name__ == "__main__":
    main()
