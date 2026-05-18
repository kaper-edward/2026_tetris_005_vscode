#!/usr/bin/env bash
# verify_manifest.sh — check sha256 integrity of all non-student files in manifest.json.
# Student files are excluded (learners modify those).
# Exit 0 = OK, Exit 1 = mismatch.

set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"

if [ ! -f "$ROOT/manifest.json" ]; then
    echo "ERROR: manifest.json not found at $ROOT" >&2
    exit 1
fi

python3 - "$ROOT" <<'PY'
import hashlib
import json
import os
import sys

root = sys.argv[1]
m = json.load(open(os.path.join(root, "manifest.json"), "r", encoding="utf-8"))

failures = []
checked = 0
skipped = 0
for entry in m["files"]:
    if entry["role"] == "student":
        skipped += 1
        continue
    fp = os.path.join(root, entry["path"])
    if not os.path.exists(fp):
        failures.append(f"MISSING: {entry['path']}")
        continue
    h = hashlib.sha256()
    with open(fp, "rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    actual = h.hexdigest()
    if actual != entry["sha256"]:
        failures.append(f"DIRTY: {entry['path']}\n         expected {entry['sha256']}\n         got      {actual}")
        continue
    checked += 1

if failures:
    print("manifest verification FAILED:", file=sys.stderr)
    for line in failures:
        print(f"  - {line}", file=sys.stderr)
    print(f"\n{len(failures)} mismatched, {checked} clean, {skipped} student (skipped)", file=sys.stderr)
    sys.exit(1)
print(f"OK: {checked} files clean, {skipped} student files skipped")
PY
