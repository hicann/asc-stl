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

"""Select registered Host API examples for a checked-out PR."""

from __future__ import annotations

import argparse
import json
import logging
import os
import sys
from pathlib import Path

from ci_pr_changes import CompileInputs, UNAVAILABLE_PLAN, localized_pr_inputs

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
from check_api_docs import example_registry, example_source


LOGGER = logging.getLogger(__name__)


def example_affected(inputs: CompileInputs, page: str, spec: dict) -> bool:
    path = Path(page)
    translation = Path("docs/en/api") / path.relative_to("docs/zh/api")
    if path in inputs.changes.paths or translation in inputs.changes.paths:
        return True
    if spec.get("include_flags") or spec.get("sdk"):
        return True
    root = inputs.root
    search = (root / "include", *(root / directory for directory in spec.get("include_dirs", [])))
    seen: set[Path] = set()
    if inputs.code_affected(example_source(root / path), search, seen, search):
        return True
    for header in spec.get("required_headers", []):
        for directory in search:
            candidate = directory / header
            if candidate.is_file() and inputs.source_affected(candidate, search, seen):
                return True
    return False


def plan_host_examples(root: Path, merge: str) -> tuple[str, list[str], int]:
    if os.environ.get("ASC_STL_DOC_EXTRA_INCLUDE_DIRS"):
        raise ValueError("extra example include directories require the full suite")
    manifest = json.loads((root / "test/metadata/headers.json").read_text(encoding="utf-8"))
    changes = localized_pr_inputs(root, merge, manifest["headers"])
    inputs = CompileInputs(root, changes)
    examples = {page: spec for page, spec in example_registry(root).items() if spec.get("mode") == "host"}
    selected = sorted(page for page, spec in examples.items() if example_affected(inputs, page, spec))
    return changes.base, selected, len(examples)


def main() -> int:
    logging.basicConfig(level=logging.INFO, format="%(message)s")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    parser.add_argument("merge")
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        base, pages, total = plan_host_examples(args.root.resolve(), args.merge)
        args.output.write_text("".join(f"{page}\n" for page in pages), encoding="utf-8")
    except UNAVAILABLE_PLAN as error:
        LOGGER.warning("Quick will run the full Host example suite (%s)", error)
        return 1
    LOGGER.info("Host examples for PR %s vs %s select %d/%d pages", args.merge, base, len(pages), total)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
