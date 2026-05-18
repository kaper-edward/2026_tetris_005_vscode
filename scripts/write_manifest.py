#!/usr/bin/env python3
"""Write manifest.json for the 005 starter repo.

Student files are listed in tools/file_classification.yaml and are excluded from
integrity checking. Everything else is hashed so accidental edits to provided
code, build settings, docs, and tests are visible.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path

import yaml


EXCLUDED_DIR_NAMES = {".git", ".cache", ".pytest_cache", ".cmake", "reviews", "out"}
EXCLUDED_FILE_NAMES = {".DS_Store", "Thumbs.db"}
EXCLUDED_FILES = {"manifest.json", "review_prompt.md", "CMakeUserPresets.json"}


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def classify(path: str, student_files: set[str]) -> str:
    if path in student_files:
        return "student"
    if "/tests/" in path:
        return "test"
    if "/cases/" in path:
        return "case"
    if path.endswith("CMakeLists.txt") or path in {"CMakePresets.json", "cmake/SfmlSetup.cmake"}:
        return "build"
    if path.startswith(".vscode/") or path.startswith("scripts/") or path.startswith("tools/"):
        return "build"
    if path.startswith("docs/") or path.endswith(".md") or path in {
        "LICENSE",
        ".gitattributes",
        ".gitignore",
    }:
        return "meta"
    return "provided"


def iter_files(root: Path):
    for path in sorted(root.rglob("*")):
        if not path.is_file():
            continue
        rel = path.relative_to(root).as_posix()
        parts = rel.split("/")[:-1]
        if any(part in EXCLUDED_DIR_NAMES or part.startswith("build") for part in parts):
            continue
        if path.name in EXCLUDED_FILE_NAMES:
            continue
        if rel in EXCLUDED_FILES:
            continue
        yield rel, path


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--classification", required=True)
    parser.add_argument("--target", required=True)
    parser.add_argument("--output", required=True)
    args = parser.parse_args()

    root = Path(args.target).resolve()
    config = yaml.safe_load(Path(args.classification).read_text(encoding="utf-8"))
    student_files = set(config["student_files"])

    files = []
    for rel, path in iter_files(root):
        role = classify(rel, student_files)
        files.append({"path": rel, "role": role, "sha256": sha256_file(path)})

    present = {entry["path"] for entry in files}
    missing_students = sorted(student_files - present)
    if missing_students:
        raise SystemExit("missing student file(s): " + ", ".join(missing_students))

    summary: dict[str, int] = {}
    for entry in files:
        summary[entry["role"]] = summary.get(entry["role"], 0) + 1

    manifest = {
        "schema_version": "1.0",
        "project": "2026_tetris_005_vscode",
        "files": files,
        "summary": {"total": len(files), "by_role": summary},
    }

    Path(args.output).write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"wrote {args.output}: {len(files)} files")
    for role, count in sorted(summary.items()):
        print(f"  {role}: {count}")


if __name__ == "__main__":
    main()
