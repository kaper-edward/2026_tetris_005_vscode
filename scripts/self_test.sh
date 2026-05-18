#!/usr/bin/env bash
# self_test.sh — run the same vpl_evaluate.cases regression as the VPL grader.
#
# Usage:
#   bash scripts/self_test.sh                    # assignment 005 case file
#   bash scripts/self_test.sh --target NAME      # single target (e.g., case_runner_005)
#   bash scripts/self_test.sh --preset PRESET    # build dir = build/<PRESET> (default: default)
#
# Behavior:
#   - Ensures build is up to date (cmake --build).
#   - For each assignment that has cases/vpl_evaluate.cases, runs case_runner_<NNN>
#     against each input/output pair.
#   - Outputs locale-deterministic (LC_ALL=C) and uses a temp dir.
#
# Skeleton-state expectation: unmodified student files will FAIL most cases.
# PASS appears only after a learner implements assignment 005.

set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PRESET="default"
SINGLE_TARGET=""

while [ $# -gt 0 ]; do
    case "$1" in
        --target) SINGLE_TARGET="$2"; shift 2 ;;
        --preset) PRESET="$2"; shift 2 ;;
        -h|--help) sed -n '2,18p' "$0"; exit 0 ;;
        *) echo "unknown arg: $1" >&2; exit 2 ;;
    esac
done

BUILD_DIR="$ROOT/build/$PRESET"
if [ ! -d "$BUILD_DIR" ]; then
    echo "build dir $BUILD_DIR not found — run: cmake --preset $PRESET" >&2
    exit 1
fi

cmake --build "$BUILD_DIR" --parallel >/dev/null

export LC_ALL=C LANG=C
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

run_one() {
    local runner="$1"   # absolute path
    local cases="$2"
    local label
    label="$(basename "$runner")"
    if [ ! -f "$cases" ]; then
        echo "  $label: (no cases file — skipped)"
        return 0
    fi

    python3 - "$runner" "$cases" "$TMP" <<'PY'
import os, re, subprocess, sys
runner, cases, tmp = sys.argv[1], sys.argv[2], sys.argv[3]
text = open(cases, "r", encoding="utf-8").read()
blocks = re.split(r'\n(?=case=)', text.strip())
total, passed = 0, 0
fails = []
for block in blocks:
    m = re.search(r'case="?([^"\n]+)"?\ninput=(.*?)\noutput=(.*)\Z', block, re.S)
    if not m:
        continue
    cid, stdin, expected = m.group(1), m.group(2), m.group(3)
    total += 1
    try:
        actual = subprocess.check_output(
            [runner], input=stdin + "\n", text=True, timeout=30, cwd=tmp,
            env={**os.environ, "LC_ALL": "C", "LANG": "C"},
        )
    except subprocess.CalledProcessError as e:
        fails.append((cid, "(non-zero exit)", expected[:200]))
        continue
    except subprocess.TimeoutExpired:
        fails.append((cid, "(timeout)", expected[:200]))
        continue
    if actual.rstrip("\n") == expected.rstrip("\n"):
        passed += 1
    else:
        fails.append((cid, actual.rstrip("\n")[:400], expected.rstrip("\n")[:400]))

label = os.path.basename(runner)
if passed == total:
    print(f"  {label}: PASS  ({passed}/{total})")
    sys.exit(0)
else:
    print(f"  {label}: FAIL  ({passed}/{total})")
    for cid, actual, expected in fails[:3]:
        print(f"    case={cid}")
        print(f"      actual:   {actual!r}")
        print(f"      expected: {expected!r}")
    if len(fails) > 3:
        print(f"    ... ({len(fails)-3} more failures)")
    sys.exit(1)
PY
}

echo "self_test (preset=$PRESET, build=$BUILD_DIR)"
overall_fail=0
for cases in "$ROOT"/assignments/*/cases/vpl_evaluate.cases; do
    asn_dir="$(dirname "$(dirname "$cases")")"
    asn_name="$(basename "$asn_dir")"
    asn_id="${asn_name%%_*}"
    runner="$BUILD_DIR/assignments/$asn_name/case_runner_$asn_id"

    if [ ! -x "$runner" ]; then
        echo "  case_runner_$asn_id: (binary missing in $BUILD_DIR — skipped)"
        continue
    fi
    if [ -n "$SINGLE_TARGET" ] && [ "$(basename "$runner")" != "$SINGLE_TARGET" ]; then
        continue
    fi
    if ! run_one "$runner" "$cases"; then
        overall_fail=1
    fi
done

if [ "$overall_fail" -eq 0 ]; then
    echo "all targets PASS"
else
    echo "one or more targets FAILED — see output above" >&2
    echo "(skeleton state failure is expected; replace student files with your implementation)" >&2
    exit 1
fi
