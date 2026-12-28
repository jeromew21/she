#!/usr/bin/env bash
set -euo pipefail

if [ "${1:-}" = "--worker" ]; then
    SHEC="$2"
    RES_DIR="$3"
    shift 3
    for item in "$@"; do
        kind="${item%%:*}"
        file="${item#*:}"
        if [ "$kind" = "pos" ]; then
            src="${file%.correct}"
            name="$(basename "$src")"
            stem="${name%.she}"
            out="/tmp/she_test_${stem}_$$"
            out_txt="/tmp/she_test_${stem}_$$.out"
            blog="/tmp/she_test_build_${stem}_$$.log"
            if "$SHEC" build "$src" -o "$out" -O0 > "$blog" 2>&1; then
                if "$out" > "${out_txt}.raw" 2>&1; then
                    tr -d '\r' < "${out_txt}.raw" > "$out_txt"
                    if cmp -s "$out_txt" "$file" || [ "$(cat "$out_txt")" = "$(tr -d '\r' < "$file")" ]; then
                        echo "P" > "$RES_DIR/pos_${stem}.res"
                        printf "."
                    else
                        {
                            printf "\nFAIL (output mismatch): %s\n" "$name"
                            diff -u "$file" "$out_txt" || true
                        } > "$RES_DIR/pos_${stem}.err"
                        echo "F" > "$RES_DIR/pos_${stem}.res"
                    fi
                else
                    {
                        printf "\nFAIL (runtime error): %s\n" "$name"
                        cat "${out_txt}.raw"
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
            rm -f "$out" "$out_txt" "${out_txt}.raw" "$blog"
        else
            src="${file%.error}"
            name="$(basename "$src")"
            stem="${name%.she}"
            out="/tmp/she_test_err_${stem}_$$"
            elog="/tmp/she_test_err_${stem}_$$.log"
            if [ "$name" = "err_list_oob.she" ] || [ "$name" = "err_list_lvalue_oob.she" ]; then
                if "$SHEC" build "$src" -o "$out" -O0 > "$elog" 2>&1; then
                    if "$out" >> "$elog" 2>&1; then
                        printf "\nFAIL (expected runtime error): %s\n" "$name" > "$RES_DIR/neg_${stem}.err"
                        echo "F" > "$RES_DIR/neg_${stem}.res"
                    else
                        echo "P" > "$RES_DIR/neg_${stem}.res"
                        printf "."
                    fi
                else
                    printf "\nFAIL (unexpected compile error): %s\n" "$name" > "$RES_DIR/neg_${stem}.err"
                    echo "F" > "$RES_DIR/neg_${stem}.res"
                fi
            else
                if "$SHEC" build "$src" -o "$out" --emit-ll > "$elog" 2>&1; then
                    printf "\nFAIL (expected compile error): %s\n" "$name" > "$RES_DIR/neg_${stem}.err"
                    echo "F" > "$RES_DIR/neg_${stem}.res"
                elif grep -qE "^error:|^\[Error\]" "$elog"; then
                    echo "P" > "$RES_DIR/neg_${stem}.res"
                    printf "."
                else
                    {
                        printf "\nFAIL (compiler crashed without error message): %s\n" "$name"
                        cat "$elog"
                    } > "$RES_DIR/neg_${stem}.err"
                    echo "F" > "$RES_DIR/neg_${stem}.res"
                fi
            fi
            rm -f "$out" "${out}.ll" "$elog"
        fi
    done
    exit 0
fi

SHEC="${1:-./build/shec}"
JOBS="${SHE_TEST_JOBS:-$(sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || echo 4)}"
RES_DIR="$(mktemp -d /tmp/she_test_res.XXXXXX)"
trap 'rm -rf "$RES_DIR"' EXIT

XARGS_RC=0
{
    for correct in test/*.she.correct; do
        printf 'pos:%s\n' "$correct"
    done
    for errf in test/*.she.error; do
        printf 'neg:%s\n' "$errf"
    done
} | xargs -n 8 -P "$JOBS" bash "$0" --worker "$SHEC" "$RES_DIR" || XARGS_RC=$?

for ef in "$RES_DIR"/*.err; do
    [ -e "$ef" ] && cat "$ef"
done

PASS=$( (grep -l "^P$" "$RES_DIR"/*.res 2>/dev/null || true) | wc -l | tr -d ' ')
FAIL=$( (grep -l "^F$" "$RES_DIR"/*.res 2>/dev/null || true) | wc -l | tr -d ' ')

printf "\nPassed: %d, Failed: %d\n" "$PASS" "$FAIL"
if [ "$FAIL" -ne 0 ] || [ "$XARGS_RC" -ne 0 ]; then
    exit 1
fi
