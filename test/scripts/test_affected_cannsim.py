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

"""Cover merge inputs and conservative cannsim selection without the SDK."""

from __future__ import annotations

import os
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from ci_pr_changes import discover_pr_merge, git
from run_affected_cannsim import include_test_dependencies, pr_inputs, selected_cases
from std_runtime_groups import runtime_groups


def write(path: Path, content: str = "") -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")


class MergeInputsTest(unittest.TestCase):
    def setUp(self) -> None:
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.source = Path(temporary.name).resolve()
        self.run_git("init", "-q", "-b", "target")
        write(self.source / "include/asc/detail.h", "base\n")
        write(self.source / "include/asc/other.h", "base\n")
        write(self.source / "include/asc/__config", "base\n")
        self.commit("base")
        self.run_git("switch", "-q", "-c", "feature")

    def run_git(self, *command: str) -> str:
        return git(
            self.source, "-c", "user.name=Cannsim test", "-c", "user.email=cannsim@example.invalid",
            "-c", "commit.gpgSign=false", "-c", "core.hooksPath=/dev/null", *command,
        ).decode().strip()

    def commit(self, title: str) -> None:
        self.run_git("add", "--all")
        self.run_git("commit", "-qm", title)

    def merge(self) -> tuple[str, str]:
        self.commit("feature")
        self.run_git("switch", "-q", "target")
        write(self.source / "include/asc/other.h", "changed on target\n")
        self.commit("target")
        base = self.run_git("rev-parse", "HEAD")
        self.run_git("merge", "-q", "--no-ff", "-m", "merge", "feature")
        return base, self.run_git("rev-parse", "HEAD")

    def test_diff_uses_target_parent_for_a_mixed_code_pr(self) -> None:
        changed = self.source / "include/asc/detail.h"
        write(changed, "changed on feature\n")
        write(self.source / "docs/updated page.md", "changed alongside the header\n")
        base, merge = self.merge()
        self.assertEqual(pr_inputs(self.source, merge), (base, {changed}))

    def test_pr_merge_with_shallow_checkout(self) -> None:
        changed = Path("include/asc/detail.h")
        write(self.source / changed, "changed on feature\n")
        base, merge = self.merge()
        with tempfile.TemporaryDirectory() as repository:
            clone = Path(repository).resolve() / "checkout"
            git(self.source, "clone", "-q", "--depth=1", self.source.as_uri(), str(clone))
            with self.assertRaisesRegex(ValueError, "target parent is missing"):
                pr_inputs(clone, merge)
            git(clone, "fetch", "--depth=2", "origin", "target")
            self.assertEqual(pr_inputs(clone, merge), (base, {clone / changed}))

    def test_existing_gitcode_job_fetches_its_pinned_target_parent(self) -> None:
        changed = Path("include/asc/detail.h")
        write(self.source / changed, "changed on feature\n")
        base, merge = self.merge()
        with tempfile.TemporaryDirectory() as repository:
            clone = Path(repository).resolve() / "checkout"
            git(self.source, "clone", "-q", "--depth=1", self.source.as_uri(), str(clone))
            write(clone / "pr_filelist.txt", "docs/unrelated.md\n")
            write(clone / "pr_filelist_mod.txt", "docs/unrelated.md\n")
            # Advance the target after checkout. Selection must use the parent
            # of the checked-out merge and the diff from Git.
            write(self.source / "include/asc/other.h", "target moved again\n")
            self.commit("advance target")
            with patch.dict(os.environ, {"WORKSPACE": str(clone), "TARGET_BRANCH": "target",
                                         "CODEARTS_BUILD_META": "", "COMMIT_ID": ""}):
                self.assertEqual(discover_pr_merge(clone), merge)
                self.assertEqual(pr_inputs(clone, merge), (base, {clone / changed}))
            self.assertEqual(git(clone, "rev-parse", "HEAD").decode().strip(), merge)

    def test_existing_codearts_job_matches_the_source_parent(self) -> None:
        changed = self.source / "include/asc/detail.h"
        write(changed, "changed on feature\n")
        base, merge = self.merge()
        pr_head = self.run_git("rev-parse", "HEAD^2")
        write(self.source / "pr_filelist.txt", "include/asc/detail.h\n")
        write(self.source / "pr_filelist_mod.txt", "include/asc/detail.h\n")
        with patch.dict(os.environ, {"CODEARTS_BUILD_META": "ci-meta", "COMMIT_ID": pr_head}):
            self.assertEqual(discover_pr_merge(self.source), merge)
            self.assertEqual(pr_inputs(self.source, merge), (base, {changed}))
        with patch.dict(os.environ, {"CODEARTS_BUILD_META": "ci-meta", "COMMIT_ID": base}):
            with self.assertRaisesRegex(ValueError, "CodeArts PR source does not match"):
                discover_pr_merge(self.source)

    def test_shared_configuration_requires_full_run(self) -> None:
        write(self.source / "include/asc/__config", "changed on feature\n")
        _, merge = self.merge()
        with self.assertRaisesRegex(ValueError, "requires the full matrix"):
            pr_inputs(self.source, merge)

    def test_header_deletion_requires_full_run(self) -> None:
        (self.source / "include/asc/detail.h").unlink()
        _, merge = self.merge()
        with self.assertRaisesRegex(ValueError, "requires the full matrix"):
            pr_inputs(self.source, merge)

    def test_experimental_additions_are_checked_against_runtime_dependencies(self) -> None:
        header = self.source / "experimental/include/asc/functional"
        build = self.source / "experimental/test/functional/CMakeLists.txt"
        write(header, "fixture\n")
        write(build, "fixture\n")
        base, merge = self.merge()
        self.assertEqual(pr_inputs(self.source, merge), (base, {header, build}))

    def test_new_standard_header_still_requires_full_run(self) -> None:
        write(self.source / "include/asc/new_header", "fixture\n")
        _, merge = self.merge()
        with self.assertRaisesRegex(ValueError, "requires the full matrix"):
            pr_inputs(self.source, merge)

    def test_untracked_test_inputs_require_full_run(self) -> None:
        write(self.source / "include/asc/detail.h", "changed on feature\n")
        _, merge = self.merge()
        write(self.source / "test/cases/extra.h")
        with self.assertRaisesRegex(ValueError, "contains untracked"):
            pr_inputs(self.source, merge)


class StdRuntimeGroupsTest(unittest.TestCase):
    def test_algorithm_and_bitset_use_separate_kernels(self) -> None:
        headers = ["algorithm", "array", "atomic", "barrier", "bit", "bitset", "cassert", "ccomplex", "cctype"]
        self.assertEqual(list(runtime_groups(headers)), [headers[:4], headers[4:8], headers[8:]])
        self.assertEqual(list(runtime_groups(["algorithm", "bitset"])), [["algorithm"], ["bitset"]])

    def test_separation_preserves_coverage_when_header_positions_change(self) -> None:
        headers = ["a", "algorithm", "bitset", "c", "d", "e", "f", "g", "h"]
        groups = list(runtime_groups(headers))
        self.assertEqual([header for group in groups for header in group], headers)
        self.assertFalse(any("algorithm" in group and "bitset" in group for group in groups))
        self.assertEqual(list(runtime_groups(headers[2:])), [headers[2:]])


class RuntimeSelectionTest(unittest.TestCase):
    def setUp(self) -> None:
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        root = Path(temporary.name).resolve()
        self.source = root / "source"
        self.build = root / "build"
        self.changed = self.source / "include/asc/private/detail header.h"
        write(self.changed)
        write(self.source / "include/asc/wrapper", '#include "private/detail header.h"\n')
        write(self.source / "include/asc/unrelated")
        self.add_project("affected", "wrapper")
        self.add_project("unrelated", "unrelated")
        self.cases = [
            {"name": "cannsim.smoke", "properties": [{"name": "LABELS", "value": ["cannsim-smoke"]}]},
            self.case("affected"),
            self.case("unrelated"),
        ]

    def add_project(self, name: str, header: str) -> None:
        project = self.build / "test" / name
        src = self.source / "test/cases" / name / "kernel.asc"
        write(src, f"#include <asc/{header}>\n")
        write(project / "CMakeCache.txt")
        write(project / "program")
        # CANN does not list this ASC object in the compile-command database.
        write(
            project / "CMakeFiles/program.dir/DependInfo.cmake",
            'set(CMAKE_DEPENDS_LANGUAGES\n  )\nset(CMAKE_DEPENDS_DEPENDENCY_FILES\n'
            f'  "{src}" "kernel.o" "gcc" "kernel.o.d"\n  )\n',
        )
        inputs = [src, self.source / "include/asc" / header]
        if header == "wrapper":
            inputs.append(self.changed)
        dependencies = " \\\n  ".join(str(path).replace(" ", "\\ ") for path in inputs)
        write(project / "kernel.o.d", f"kernel.o: {dependencies}\n")

    def case(self, name: str) -> dict:
        project = self.build / "test" / name
        return {
            "name": f"runtime.cannsim.{name}",
            "command": ["bash", str(self.source / "test/scripts/run_cannsim_test.sh"), "/cannsim",
                        str(project / "program"), "Ascend950", "/results", str(project), "PASS"],
            "properties": [],
        }

    def test_device_includes_select_transitive_users(self) -> None:
        selected = selected_cases(self.cases, self.source, self.build, {self.changed})
        self.assertEqual(set(selected), {"cannsim.smoke", "runtime.cannsim.affected"})
        self.assertEqual(selected["runtime.cannsim.affected"], "include/asc/private/detail header.h")

    def test_missing_or_empty_dependency_file_keeps_runtime_cases(self) -> None:
        depfile = self.build / "test/unrelated/kernel.o.d"
        for contents in (None, ""):
            with self.subTest(contents=contents):
                if contents is None:
                    depfile.unlink()
                else:
                    write(depfile, contents)
                selected = selected_cases(self.cases, self.source, self.build, {self.changed})
                self.assertIn("incomplete compiler dependencies", selected["runtime.cannsim.unrelated"])

    def test_selected_case_keeps_its_prerequisite(self) -> None:
        self.cases[1]["properties"] = [{"name": "DEPENDS", "value": ["runtime.cannsim.unrelated"]}]
        selected = selected_cases(self.cases, self.source, self.build, {self.changed})
        include_test_dependencies(self.cases, selected)
        self.assertEqual(selected["runtime.cannsim.unrelated"], "required by runtime.cannsim.affected")


if __name__ == "__main__":
    unittest.main()
