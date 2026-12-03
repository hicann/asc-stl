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

"""Find localized PR inputs and their dependent product headers and sources."""

from __future__ import annotations

import argparse
import logging
import os
import re
import shutil
import subprocess
from collections import deque
from dataclasses import dataclass
from pathlib import Path


SOURCE_SUFFIXES = {".asc", ".c", ".cc", ".cpp", ".cxx", ".h", ".hpp", ".inc", ".inl"}
DIRECTIVE_SPACE = r"(?:[ \t]|/\*[\s\S]*?\*/)*"
INCLUDE_DIRECTIVE = re.compile(rf"#{DIRECTIVE_SPACE}include(?:_next)?\b")
INCLUDE_NAME = re.compile(rf'{DIRECTIVE_SPACE}(?:"([^"]+)"|<([^>]+)>)')
UNAVAILABLE_PLAN = (OSError, ValueError, KeyError, TypeError, subprocess.SubprocessError)
LOGGER = logging.getLogger(__name__)


def git(source: Path, *args: str, timeout: int | None = None) -> bytes:
    git_executable = shutil.which("git")
    if git_executable is None:
        raise FileNotFoundError("Git executable is unavailable")
    git_executable = str(Path(git_executable).resolve())
    return subprocess.check_output(
        [git_executable, "-C", str(source), *args], stderr=subprocess.DEVNULL, timeout=timeout,
    )


def checkout_head(source: Path) -> str:
    return git(source, "rev-parse", "HEAD").decode("ascii").strip()


def merge_parents(source: Path, merge: str) -> tuple[str, str]:
    # The commit records both parent IDs even when the checkout is depth one.
    header = git(source, "cat-file", "commit", merge).partition(b"\n\n")[0]
    parents = [line[7:].decode("ascii") for line in header.splitlines() if line.startswith(b"parent ")]
    if len(parents) != 2:
        raise ValueError("the checked-out commit must have exactly two parents")
    return parents[0], parents[1]


def pr_ci_platform(source: Path) -> str | None:
    # Both existing PR pipelines deliver these files. They identify the PR
    # job here, while Git supplies the actual diff of the checkout.
    if not all((source / name).is_file() for name in ("pr_filelist.txt", "pr_filelist_mod.txt")):
        return None
    if os.environ.get("CODEARTS_BUILD_META") and os.environ.get("COMMIT_ID"):
        return "codearts"
    workspace = os.environ.get("WORKSPACE")
    if workspace and os.environ.get("TARGET_BRANCH") and Path(workspace).resolve() == source:
        return "gitcode"
    return None


def checked_pr_platform(source: Path, pr_head: str) -> str | None:
    platform = pr_ci_platform(source)
    if platform == "codearts" and os.environ["COMMIT_ID"] != pr_head:
        raise ValueError("the CodeArts PR source does not match the checked-out merge")
    return platform


def discover_pr_merge(source: Path) -> str:
    if pr_ci_platform(source) is None:
        return ""
    merge = checkout_head(source)
    _, pr_head = merge_parents(source, merge)
    checked_pr_platform(source, pr_head)
    return merge


def ensure_target_parent(source: Path, base: str, platform: str | None) -> None:
    try:
        git(source, "cat-file", "-e", f"{base}^{{commit}}")
    except subprocess.CalledProcessError as error:
        if platform is None:
            raise ValueError("the target parent is missing from the checkout") from error
        # Fetch the pinned parent, which can differ from the current target tip.
        git(source, "fetch", "--quiet", "--no-tags", "--no-recurse-submodules",
            "--depth=1", "origin", base, timeout=30)


def changed_paths(source: Path, merge: str) -> tuple[str, dict[Path, str]]:
    source = source.resolve()
    if checkout_head(source) != merge:
        raise ValueError("the PR merge does not match the checkout")
    base, pr_head = merge_parents(source, merge)
    platform = checked_pr_platform(source, pr_head)
    if git(source, "status", "--porcelain", "--untracked-files=no"):
        raise ValueError("the tracked checkout differs from the PR merge")
    if git(source, "ls-files", "--others", "--exclude-standard", "--", "include", "test", "docs", "examples"):
        raise ValueError("the checkout contains untracked product or test inputs")
    ensure_target_parent(source, base, platform)
    diff = git(source, "diff", "--no-renames", "--name-status", "-z", base, merge, "--")
    fields = diff.split(b"\0")
    if fields[-1] or len(fields) % 2 != 1:
        raise ValueError("the Git diff did not contain status/path pairs")
    return base, {Path(os.fsdecode(name)): os.fsdecode(flag) for flag, name in zip(fields[:-1:2], fields[1:-1:2])}


def is_document(path: Path) -> bool:
    return path in {Path("README.md"), Path("CONTRIBUTING.md")} or (
        path.is_relative_to("docs") and path.suffix == ".md"
    )


def affected_headers(rows: list[dict], changed: set[str]) -> set[str]:
    reverse: dict[str, set[str]] = {row["target"]: set() for row in rows}
    unknown = sorted(changed - reverse.keys())
    if unknown:
        raise ValueError(f"changed targets are absent from the candidate manifest: {unknown}")
    for row in rows:
        for dependency in row.get("dependencies", []):
            if dependency in reverse:
                reverse[dependency].add(row["target"])
    affected = set(changed)
    pending = deque(changed)
    while pending:
        for target in sorted(reverse[pending.popleft()] - affected):
            affected.add(target)
            pending.append(target)
    return affected


@dataclass(frozen=True)
class PrInputs:
    base: str
    paths: set[Path]
    header_changes: set[str]
    headers: set[str]


def localized_pr_inputs(source: Path, merge: str, rows: list[dict]) -> PrInputs:
    base, paths = changed_paths(source, merge)
    changed = set()
    for path, flag in paths.items():
        if flag in {"A", "M"} and is_document(path):
            continue
        if flag == "M" and path.is_relative_to("include/asc"):
            if path.name != "__config" and not path.is_relative_to("include/asc/__detail"):
                changed.add(path.relative_to("include").as_posix())
                continue
        if flag == "M" and path.is_relative_to("test/cases") and path.suffix in SOURCE_SUFFIXES:
            continue
        raise ValueError(f"change {flag} {str(path)!r} requires the full matrix")
    return PrInputs(base, set(paths), changed, affected_headers(rows, changed))


@dataclass(frozen=True)
class CompileInputs:
    root: Path
    changes: PrInputs

    def source_affected(self, path: Path, search: tuple[Path, ...], seen: set[Path]) -> bool:
        path = path.resolve()
        if path in seen or not path.is_relative_to(self.root):
            return False
        seen.add(path)
        relative = path.relative_to(self.root)
        if relative in self.changes.paths:
            return True
        if relative.is_relative_to("include"):
            return relative.relative_to("include").as_posix() in self.changes.headers
        if path.suffix not in SOURCE_SUFFIXES:
            return True
        source = path.read_text(encoding="utf-8")
        return self.code_affected(source, (path.parent, *search), seen, search)

    def code_affected(
        self, source: str, search: tuple[Path, ...], seen: set[Path], include_dirs: tuple[Path, ...],
    ) -> bool:
        source = source.replace("\\\n", "")
        for directive in INCLUDE_DIRECTIVE.finditer(source):
            header = INCLUDE_NAME.match(source, directive.end())
            if header is None:
                # Macro-selected includes cannot be mapped to literal inputs.
                return True
            name = header[1] or header[2]
            for directory in search:
                candidate = directory / name
                if candidate.is_file() and self.source_affected(candidate, include_dirs, seen):
                    return True
        return False


def main() -> int:
    parser = argparse.ArgumentParser(description="Identify the checked-out merge in an existing PR job.")
    parser.add_argument("source", type=Path)
    parser.add_argument("result", type=Path, help="File to receive the identified merge SHA.")
    args = parser.parse_args()
    try:
        merge = discover_pr_merge(args.source.resolve())
        if not merge:
            return 1
        args.result.parent.mkdir(parents=True, exist_ok=True)
        args.result.write_text(merge, encoding="ascii")
    except UNAVAILABLE_PLAN as error:
        LOGGER.warning("PR selection will use the full suite (%s)", error)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
