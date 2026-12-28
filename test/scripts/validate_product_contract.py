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

import logging
import re
import sys
from pathlib import Path


LOGGER = logging.getLogger(__name__)


FORBIDDEN = (
    "_" + "ACCL_",
    "__" + "accl",
    "_" + "CCCL_",
    "__" + "cccl",
    "cu" + "da::",
    "cu" + "da/std",
    "NVI" + "DIA",
    "lib" + "ascendcxx",
)


# Standard C/C++ spellings, a mock SDK header and a retired-input test
# deliberately retain their original identifiers.
STANDARD_MACROS = frozenset("""
    CLOCKS_PER_SEC EDOM EILSEQ ERANGE FP_ILOGB0 FP_ILOGBNAN FP_INFINITE FP_NAN FP_NORMAL FP_SUBNORMAL FP_ZERO
    INFINITY NAN NULL PRIdMAX PRIuMAX TIME_UTC WCHAR_MAX WCHAR_MIN WEOF __alignas_is_defined
    __bool_true_false_are_defined assert offsetof
""".split())
TEST_INPUTS = {
    "test/fixtures/runtime_sdk/acl/acl_rt.h": "INC_EXTERNAL_ACL_ACL_RT_H_",
    "test/cases/asc/std/version/legacy_feature_macros.pass.cpp": "CANN_ASC_STL_ENABLE_LEGACY_STD_FEATURE_MACROS",
    "test/cases/asc/std/cassert/device_checks.h": "NDEBUG",
}
MACRO_NAME = re.compile(r"asc_stl_lib_[a-z0-9]+(?:_[a-z0-9]+)*")
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", re.MULTILINE)


def check_macros(relative, text, violations):
    for match in DEFINE.finditer(text):
        name = match.group(1)
        if MACRO_NAME.fullmatch(name) or TEST_INPUTS.get(relative) == name:
            continue
        if relative.startswith("include/asc/std/") and name in STANDARD_MACROS:
            continue
        line = text.count("\n", 0, match.start()) + 1
        violations.append(f"{relative}:{line}: invalid project macro {name}")


def main() -> int:
    logging.basicConfig(level=logging.INFO, format="%(message)s")
    product_root = Path(sys.argv[1])
    include_root = product_root / "include"
    violations: list[str] = []
    guards: dict[str, str] = {}
    for path in sorted(item for item in include_root.rglob("*") if item.is_file() and not item.name.startswith(".")):
        text = path.read_text(encoding="utf-8")
        relative = path.relative_to(include_root).as_posix()
        for token in FORBIDDEN:
            if token in text:
                violations.append(f"{relative}: forbidden token {token}")
        first_guard = next((line.split(maxsplit=1)[1] for line in text.splitlines() if line.startswith("#ifndef ")), "")
        if not re.fullmatch(r"asc_stl_lib_guard_[a-z0-9]+(?:_[a-z0-9]+)*", first_guard):
            violations.append(f"{relative}: invalid include guard {first_guard!r}")
        if first_guard in guards:
            violations.append(f"{relative}: duplicate include guard also used by {guards[first_guard]}")
        guards[first_guard] = relative

    execution_coordinate = re.compile(r"\bW\d{2}[-_]B\d{3}\b", re.IGNORECASE)
    for path in sorted(item for item in product_root.rglob("*") if item.is_file()):
        relative = path.relative_to(product_root).as_posix()
        if relative.startswith("build/") or relative.startswith(".git"):
            continue
        if execution_coordinate.search(relative):
            violations.append(f"{relative}: implementation execution coordinate leaked into product path")
            continue
        text = path.read_text(encoding="utf-8", errors="ignore")
        if relative.startswith(("include/asc/", "experimental/include/asc/")) or path.suffix in (
                ".h", ".hpp", ".asc", ".cpp", ".cc", ".cxx", ".def"):
            check_macros(relative, text, violations)
        if execution_coordinate.search(text):
            violations.append(f"{relative}: implementation execution coordinate leaked into product content")
        if "lib" + "ascendcxx" in relative or "lib" + "ascendcxx" in text:
            violations.append(f"{relative}: retired intermediate product identity")
    if violations:
        raise ValueError("\n".join(violations))
    LOGGER.info("PASS: %d product Headers use ASC-STL identity and unique guards", len(guards))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
