#!/usr/bin/env bash
set -euo pipefail

SHEC="${1:-./build/shec}"
JOBS="${SHE_TEST_JOBS:-$(sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || echo 4)}"
RES_DIR="$(mktemp -d /tmp/she_test_res.XXXXXX)"
trap 'rm -rf "$RES_DIR"' EXIT

run_pos() {
    local correct="$1"
    local src="${correct%.correct}"
    local name="$(basename "$src")"
    local stem="${name%.she}"
    local out="/tmp/she_test_${stem}_$$"
    local out_txt="/tmp/she_test_${stem}_$$.out"
    local blog="/tmp/she_test_build_${stem}_$$.log"
    if "$SHEC" build "$src" -o "$out" -O0 > "$blog" 2>&1; then
        "$out" > "$out_txt"
        if [ "$(cat "$out_txt")" = "$(cat "$correct")" ]; then
            echo "P" > "$RES_DIR/pos_${stem}.res"
            printf "."
        else
            {
                printf "\nFAIL (output mismatch): %s\n" "$name"
                diff -u "$correct" "$out_txt" || true
            } > "$RES_DIR/pos_${stem}.err"
            echo "F" > "$RES_DIR/pos_${stem}.res"
        fi
    else
        {
            printf "\nFAIL (compile error): %s\n" "$name"
            cat "$blog"
        } > "$RES_DIR/pos_${stem}.err"
        echo "F" > "$RES_DIR/pos_${stem}.res"
    fi
    rm -f "$out" "$out_txt" "$blog"
}

run_neg() {
    local errf="$1"
    local src="${errf%.error}"
    local name="$(basename "$src")"
    local stem="${name%.she}"
    local out="/tmp/she_test_err_${stem}_$$"
    local elog="/tmp/she_test_err_${stem}_$$.log"
    if "$SHEC" build "$src" -o "$out" -O0 > "$elog" 2>&1; then
        if "$out" >> "$elog" 2>&1; then
            printf "\nFAIL (expected error): %s\n" "$name" > "$RES_DIR/neg_${stem}.err"
            echo "F" > "$RES_DIR/neg_${stem}.res"
        else
            echo "P" > "$RES_DIR/neg_${stem}.res"
            printf "."
        fi
    else
        echo "P" > "$RES_DIR/neg_${stem}.res"
        printf "."
    fi
    rm -f "$out" "$elog"
}

active=0
for correct in test/*.she.correct; do
    run_pos "$correct" &
    active=$((active + 1))
    if [ "$active" -ge "$JOBS" ]; then
        wait
        active=0
    fi
done

for errf in test/err_*.she.error; do
    run_neg "$errf" &
    active=$((active + 1))
    if [ "$active" -ge "$JOBS" ]; then
        wait
        active=0
    fi
done
wait

for ef in "$RES_DIR"/*.err; do
    [ -e "$ef" ] && cat "$ef"
done

PASS=$( (grep -l "^P$" "$RES_DIR"/*.res 2>/dev/null || true) | wc -l | tr -d ' ')
FAIL=$( (grep -l "^F$" "$RES_DIR"/*.res 2>/dev/null || true) | wc -l | tr -d ' ')

printf "\nPassed: %d, Failed: %d\n" "$PASS" "$FAIL"
if [ "$FAIL" -ne 0 ]; then
    exit 1
fi
