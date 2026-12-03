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

"""Verify CI impact selection before invoking compilers."""

from __future__ import annotations

import argparse
import json
import subprocess
import tempfile
import unittest
from pathlib import Path
from threading import Barrier
from unittest.mock import Mock, patch

from plan_host_examples import plan_host_examples
from check_api_docs import selected_example_pages
from run_device_compile import device_rows
from run_header_self_contained import run_header_checks


class DeviceSelection(unittest.TestCase):
    def setUp(self) -> None:
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name).resolve()
        self.args = argparse.Namespace(
            include_root=self.root / "include",
            test_root=self.root / "test",
            manifest=self.root / "test/metadata/headers.json",
            changed_targets_file=None,
            pr_merge_sha="merge",
        )
        self.rows = [
            {"target": "asc/detail.h", "applicability": {"device_compile": False}},
            {"target": "asc/public", "dependencies": ["asc/detail.h"], "applicability": {"device_compile": False}},
            {"target": "asc/other", "applicability": {"device_compile": True}, "device_case": "asc/case",
             "device_compile_cases": ["shared.compile.asc"]},
            {"target": "asc/case", "applicability": {"device_compile": False}},
            {"target": "asc/irrelevant", "applicability": {"device_compile": True}},
        ]
        self.write("include/asc/detail.h", "")
        self.write("include/asc/public", "#include <asc/detail.h>")
        self.write("test/cases/asc/case/shared.compile.asc", '#include "helper.h"')
        self.write("test/cases/asc/case/helper.h", "#include <asc/public>")
        self.write("test/cases/asc/irrelevant/device.compile.asc", "#include <stddef.h>")

    def write(self, path: str, content: str) -> None:
        target = self.root / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(content, encoding="utf-8")

    def selected(self, changes: dict[Path, str]) -> tuple[list[str], list[str], dict]:
        with patch("ci_pr_changes.changed_paths", return_value=("base", changes)):
            selected, headers, plan = device_rows(self.rows, self.args)
        return [row["target"] for row in selected], headers, plan

    def test_header_change_includes_independent_cases_using_the_header(self) -> None:
        selected, headers, plan = self.selected({Path("include/asc/detail.h"): "M"})
        self.assertEqual(selected, ["asc/detail.h", "asc/public", "asc/other"])
        self.assertEqual(headers, ["asc/detail.h"])
        self.assertEqual(plan["pr_base_sha"], "base")

    def test_test_fixture_selects_the_declared_owner(self) -> None:
        selected, headers, plan = self.selected({Path("test/cases/asc/case/helper.h"): "M"})
        self.assertEqual(selected, ["asc/other"])
        self.assertEqual(headers, [])
        self.assertEqual(plan["mode"], "affected")

    def test_only_documentation_has_no_device_matrix_tasks(self) -> None:
        selected, _, plan = self.selected({Path("docs/guide.md"): "M"})
        self.assertEqual(selected, [])
        self.assertEqual(plan["mode"], "affected")

    def test_shared_or_unmapped_input_uses_full_matrix(self) -> None:
        for path in ("include/asc/__config", "test/metadata/headers.json", "include/asc/unknown"):
            with self.subTest(path=path):
                selected, _, plan = self.selected({Path(path): "M"})
                self.assertEqual(len(selected), len(self.rows))
                self.assertEqual(plan["mode"], "full")

    def test_explicit_changed_targets_preserve_transitive_selection(self) -> None:
        changed = self.root / "changed.txt"
        changed.write_text("asc/detail.h\n", encoding="utf-8")
        self.args.changed_targets_file = changed
        self.args.pr_merge_sha = None
        selected, _, plan = device_rows(self.rows, self.args)
        self.assertEqual([row["target"] for row in selected], ["asc/detail.h", "asc/public"])
        self.assertEqual(plan["mode"], "affected")


class HostExampleSelection(unittest.TestCase):
    def setUp(self) -> None:
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name).resolve()
        self.using_header = "docs/zh/api/extension/detail.md"
        self.unrelated = "docs/zh/api/extension/unrelated.md"
        self.using_fixture = "docs/zh/api/extension/fixture.md"
        self.write_example(self.using_header, "#include <asc/public>")
        self.write_example(self.unrelated, "#include <stddef.h>")
        self.write_example(self.using_fixture, '#include "fixture.hpp"')
        spec = {"mode": "host", "standards": [17, 20]}
        registry = {
            self.using_header: spec, self.unrelated: spec,
            self.using_fixture: dict(spec, include_dirs=["test/cases/asc"]),
        }
        self.write("test/docs/examples.json", json.dumps(registry))
        rows = [{"target": "asc/detail.h"}, {"target": "asc/public", "dependencies": ["asc/detail.h"]}]
        self.write("test/metadata/headers.json", json.dumps({"headers": rows}))
        self.write("include/asc/detail.h", "")
        self.write("include/asc/public", "#include <asc/detail.h>")
        self.write("test/cases/asc/fixture.hpp", "")

    def write(self, name: str, text: str) -> None:
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def write_example(self, name: str, source: str) -> None:
        self.write(name, f"## 调用示例\n```cpp\n{source}\n```\n")

    def selection(self, *paths: str) -> list[str]:
        changes = {Path(path): "M" for path in paths}
        with patch("ci_pr_changes.changed_paths", return_value=("base", changes)):
            with patch.dict("os.environ", {"ASC_STL_DOC_EXTRA_INCLUDE_DIRS": ""}):
                _, pages, total = plan_host_examples(self.root, "merge")
        self.assertEqual(total, 3)
        return pages

    def test_public_examples_follow_private_header_changes(self) -> None:
        self.assertEqual(self.selection("include/asc/detail.h"), [self.using_header])

    def test_translation_and_included_fixture_select_their_examples(self) -> None:
        translation = self.unrelated.replace("docs/zh/", "docs/en/")
        self.assertEqual(
            self.selection(translation, "test/cases/asc/fixture.hpp"),
            sorted([self.unrelated, self.using_fixture]),
        )

    def test_metadata_changes_require_the_full_suite(self) -> None:
        with self.assertRaisesRegex(ValueError, "requires the full matrix"):
            self.selection("test/docs/examples.json")

    def test_empty_page_plan_selects_zero_and_unknown_pages_are_rejected(self) -> None:
        page_plan = self.root / "pages.txt"
        registry = {self.using_header: {}}
        page_plan.write_text("", encoding="utf-8")
        self.assertEqual(selected_example_pages(registry, page_plan), set())
        page_plan.write_text(self.unrelated + "\n", encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "lack an API example registration"):
            selected_example_pages(registry, page_plan)


class HostHeaderConcurrency(unittest.TestCase):
    def test_parallel_check_retains_both_standards_and_system_header_mode(self) -> None:
        overlap = Barrier(2, timeout=5)
        compiler = Mock()

        def compile_header(standard: str, source: Path, output: Path, definitions: list[str]) -> None:
            if source.stem in {"header_0", "header_1"} and standard == "c++17" and not definitions:
                overlap.wait()

        compiler.compile.side_effect = compile_header
        headers = [{"target": name} for name in ("asc/one", "asc/two", "asc/__detail/compiler.h")]
        with tempfile.TemporaryDirectory() as directory:
            with patch("run_header_self_contained.validate_system_header_contract") as static_check:
                run_header_checks(compiler, headers, ["c++17", "c++20"], Path(directory), 2)
        calls = [call.args for call in compiler.compile.call_args_list]
        self.assertEqual(len(calls), 10)
        self.assertEqual(len({row[2] for row in calls}), 10)
        for standard in ("c++17", "c++20"):
            self.assertEqual(sum(row[0] == standard for row in calls), 5)
            self.assertEqual(sum(bool(row[3]) for row in calls if row[0] == standard), 2)
        self.assertEqual(static_check.call_count, 3)

    def test_parallel_compiler_failure_reaches_the_caller(self) -> None:
        compiler = Mock()
        compiler.compile.side_effect = subprocess.CalledProcessError(1, "compiler")
        with tempfile.TemporaryDirectory() as directory:
            with patch("run_header_self_contained.validate_system_header_contract"):
                with self.assertRaises(subprocess.CalledProcessError):
                    run_header_checks(compiler, [{"target": "asc/one"}], ["c++17"], Path(directory), 2)


if __name__ == "__main__":
    unittest.main()
