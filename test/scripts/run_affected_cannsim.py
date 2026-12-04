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

"""Select cannsim cases from the compiler inputs of a fresh PR build."""

from __future__ import annotations

import argparse
import json
import logging
import os
import re
import shlex
import subprocess
from pathlib import Path

from ci_pr_changes import SOURCE_SUFFIXES, UNAVAILABLE_PLAN, changed_paths, is_document


LOGGER = logging.getLogger(__name__)
MAKE_WORD = re.compile(r"(?:\\.|[^\s\\])+")
DEPENDENCY_RULE = re.compile(r"((?:\\.|[^:\\])+):\s+(.*)")
DEPEND_INFO = re.compile(r"^set\(CMAKE_DEPENDS_DEPENDENCY_FILES\n(.*?)^[ \t]*\)$", re.MULTILINE | re.DOTALL)
IMPLICIT_DEPS = re.compile(r"^set\(CMAKE_DEPENDS_LANGUAGES\n(.*?)^[ \t]*\)$", re.MULTILINE | re.DOTALL)
INCOMPLETE_INPUT = (OSError, ValueError, KeyError, TypeError)




def is_compile_input(path: Path) -> bool:
    return (path.is_relative_to("include/asc") and path.name != "__config") or (
        path.is_relative_to("test/cases") and path.suffix in SOURCE_SUFFIXES
    )


def pr_inputs(source: Path, merge: str) -> tuple[str, set[Path]]:
    base, changes = changed_paths(source, merge)
    inputs = set()
    for path, flag in changes.items():
        if flag in {"A", "M"} and is_document(path):
            continue
        # Experimental sources and tests have a separate build entry point.
        # Keep them as inputs so an observed simulator dependency is selected.
        if flag in {"A", "M"} and (
            path.is_relative_to("experimental/include/asc") or path.is_relative_to("experimental/test")
        ):
            inputs.add(source / path)
            continue
        # Removing a file can alter code guarded by __has_include even when that
        # file no longer appears in the candidate's dependency data.
        if flag != "M" or not is_compile_input(path):
            raise ValueError(f"change {flag} {str(path)!r} requires the full matrix")
        inputs.add(source / path)
    return base, inputs


def absolute(directory: Path, name: str) -> Path:
    return Path(os.path.abspath(directory / name))


def make_word(token: str) -> str:
    return re.sub(r"\\(.)", r"\1", token).replace("$$", "$")


def unit_inputs(project: Path, source: str, obj: str, depfile_name: str) -> set[Path]:
    depfile = absolute(project, depfile_name)
    if not depfile.is_relative_to(project):
        raise ValueError("a compiler dependency file is outside its build project")
    rule = depfile.read_text(encoding="utf-8").replace("\\\n", " ").partition("\n")[0]
    match = DEPENDENCY_RULE.fullmatch(rule)
    if not match or absolute(project, make_word(match[1])) != absolute(project, obj):
        raise ValueError(f"unexpected dependency rule in {depfile.name}")
    names = [make_word(value) for value in MAKE_WORD.findall(match[2])]
    paths = {absolute(project, name) for name in names}
    if absolute(project, source) not in paths:
        raise ValueError(f"the dependency rule in {depfile.name} omits its source file")
    return paths


def target_inputs(project: Path, info: Path) -> set[Path]:
    text = info.read_text(encoding="utf-8")
    implicit = IMPLICIT_DEPS.search(text)
    rows = DEPEND_INFO.search(text)
    if not rows or not implicit or implicit[1].strip():
        raise ValueError("CMake did not list all compiler dependency files")
    fields = shlex.split(rows[1])
    if len(fields) % 4:
        raise ValueError("unrecognized CMake compiler dependency rows")
    paths = set()
    for source, obj, format_name, depfile in zip(fields[::4], fields[1::4], fields[2::4], fields[3::4]):
        if format_name != "gcc":
            raise ValueError(f"unrecognized compiler dependency format {format_name!r}")
        paths.update(unit_inputs(project, source, obj, depfile))
    return paths


def project_inputs(build: Path, source: Path) -> set[Path]:
    # CMake's Makefile dependency inventory includes ASC kernel objects and
    # nested AscendC projects. compile_commands.json can omit the ASC units.
    projects = {cache.parent for cache in build.rglob("CMakeCache.txt")}
    if build not in projects:
        raise ValueError("no CMake project for the runtime executable")
    inputs = set()
    recorded = set()
    for info in sorted(build.rglob("DependInfo.cmake")):
        project = next(path for path in info.parents if path in projects)
        recorded.add(project)
        inputs.update(target_inputs(project, info))
    if recorded != projects or not any(path.is_relative_to(source / "include") for path in inputs):
        raise ValueError("incomplete CMake dependency inventory for the runtime project")
    return inputs


def runtime_project(case: dict, source: Path, build: Path) -> Path:
    runner = str(source / "test/scripts/run_cannsim_test.sh")
    command = case["command"]
    if not isinstance(command, list):
        raise ValueError("no executable command in the CTest inventory")
    _, executable, _, _, libraries, _ = command[command.index(runner) + 1:]
    project = Path(executable).parent
    library_dir = Path(libraries)
    if not project.is_relative_to(build / "test") or not Path(executable).is_file():
        raise ValueError("runtime executable is outside the known build projects or missing")
    if library_dir.is_relative_to(build) and not library_dir.is_relative_to(project):
        raise ValueError("runtime libraries come from a different build project")
    return project


def selected_cases(cases: list[dict], source: Path, build: Path, changed: set[Path]) -> dict[str, str]:
    smoke = {
        case["name"]
        for case in cases
        if any(prop["name"] == "LABELS" and "cannsim-smoke" in prop["value"] for prop in case["properties"])
    }
    if not smoke:
        raise ValueError("the CTest inventory is missing its smoke test")
    selected = dict.fromkeys(sorted(smoke), "smoke")
    project_reasons: dict[Path, str] = {}
    for case in cases:
        name = case["name"]
        if name in smoke:
            continue
        try:
            project = runtime_project(case, source, build)
        except INCOMPLETE_INPUT as error:
            selected[name] = f"unclassified runtime command ({error})"
            continue
        if project not in project_reasons:
            try:
                hits = sorted(changed & project_inputs(project, source))
                project_reasons[project] = ", ".join(str(path.relative_to(source)) for path in hits)
            except INCOMPLETE_INPUT as error:
                project_reasons[project] = f"incomplete compiler dependencies ({error})"
        if project_reasons[project]:
            selected[name] = project_reasons[project]
    return selected


def include_test_dependencies(cases: list[dict], selected: dict[str, str]) -> None:
    dependencies = {
        case["name"]: next((prop["value"] for prop in case["properties"] if prop["name"] == "DEPENDS"), [])
        for case in cases
    }
    pending = list(selected)
    while pending:
        name = pending.pop()
        for dependency in dependencies[name]:
            if dependency not in dependencies:
                raise ValueError(f"CTest dependency {dependency!r} is outside the cannsim inventory")
            if dependency not in selected:
                selected[dependency] = f"required by {name}"
                pending.append(dependency)


def ctest_inventory(command: list[str]) -> list[dict]:
    cases = json.loads(subprocess.check_output([*command, "--show-only=json-v1"]))["tests"]
    names = [case["name"] for case in cases]
    if not names or len(names) != len(set(names)):
        raise ValueError("CTest inventory is empty or contains duplicate tests")
    return cases


def pr_filter(command: list[str], source: Path, build: Path, merge: str) -> list[str]:
    base, changed = pr_inputs(source, merge)
    cases = ctest_inventory(command)
    selection = selected_cases(cases, source, build, changed)
    include_test_dependencies(cases, selection)
    filters = []
    if len(selection) < len(cases):
        expression = "^(" + "|".join(re.escape(name) for name in selection) + ")$"
        filters = ["-R", expression]
        # CTest also expands fixtures. Verify the filter before starting any case.
        actual_names = {case["name"] for case in ctest_inventory([*command, *filters])}
        if not selection.keys() <= actual_names:
            raise ValueError("CTest did not resolve all selected runtime cases")
        for name in sorted(actual_names - selection.keys()):
            selection[name] = "CTest fixture"
    LOGGER.info("Cannsim PR %s vs %s selects %d/%d tests", merge, base, len(selection), len(cases))
    for name, reason in selection.items():
        LOGGER.info("  %s (%s)", name, reason)
    return filters


def main() -> int:
    logging.basicConfig(level=logging.INFO, format="%(message)s")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("build", type=Path)
    parser.add_argument("merge")
    args = parser.parse_args()
    build = args.build.resolve()
    command = ["ctest", "--test-dir", str(build), "-L", "cannsim-smoke|cannsim-runtime", "--no-tests=error"]
    try:
        filters = pr_filter(command, args.source.resolve(), build, args.merge)
    except UNAVAILABLE_PLAN as error:
        LOGGER.warning("Cannsim will run the full matrix (%s)", error)
        filters = []
    return subprocess.call([*command, *filters, "--output-on-failure"])


if __name__ == "__main__":
    raise SystemExit(main())
