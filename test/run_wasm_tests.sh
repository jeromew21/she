#!/usr/bin/env bash
set -euo pipefail

SHEC="${1:-./build/shec}"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

WASI_TESTS=(
    examples/wasm_wasi/main.she
    test/lang_21_bitwise_flags.she
    test/lang_22_bitwise_popcount.she
    test/lang_23_bitwise_crc8.she
    test/lang_24_elseif_ladder.she
    test/lang_25_elseif_nested.she
    test/lang_26_match_wildcard_multi.she
    test/lang_27_match_wildcard_first.she
    test/lang_28_mut_capture_shared.she
    test/lang_29_mut_capture_loop.she
    test/lang_30_mut_capture_nested.she
    test/lang_31_closure_compose.she
    test/lang_32_closure_struct_field.she
    test/lang_33_opt_chain_deep.she
    test/lang_34_opt_call_chain.she
    test/lang_35_tuples_nested.she
    test/lang_36_struct_defaults.she
    test/lang_37_generic_pair.she
    test/struct_attr_default.she
    test/generics_slice_opt_fuzz.she
    test/n7_core_features_fuzz.she
    test/control_flow_path_fuzz.she
    test/unit_std_core.she
)

passed=0
failed=0

echo "=== WASI + wasmtime tests (${#WASI_TESTS[@]} files) ==="
for src in "${WASI_TESTS[@]}"; do
    base="$(basename "$src" .she)"
    wasm_out="$TMP_DIR/${base}.wasm"
    out_file="$TMP_DIR/${base}.out"
    err_file="$TMP_DIR/${base}.err"

    if ! "$SHEC" build "$src" --target=wasi -o "$wasm_out" >"$err_file" 2>&1; then
        echo "FAIL (compile): $src"
        cat "$err_file"
        failed=$((failed + 1))
        continue
    fi

    if ! wasmtime "$wasm_out" >"$out_file" 2>"$err_file"; then
        echo "FAIL (runtime): $src"
        cat "$err_file"
        failed=$((failed + 1))
        continue
    fi

    if [ -f "${src}.correct" ]; then
        if ! diff -u "${src}.correct" "$out_file" >"$err_file" 2>&1; then
            echo "FAIL (output mismatch): $src"
            cat "$err_file"
            failed=$((failed + 1))
            continue
        fi
    fi

    printf "."
    passed=$((passed + 1))
done
echo ""

if command -v emcc >/dev/null 2>&1; then
    echo "=== Emscripten tests ==="
    em_js="$TMP_DIR/em_wasi.js"
    em_html="$TMP_DIR/em_demo.html"
    em_out="$TMP_DIR/em.out"
    em_err="$TMP_DIR/em.err"

    if "$SHEC" build examples/wasm_wasi/main.she --target=emscripten -o "$em_js" >"$em_err" 2>&1 \
        && node "$em_js" >"$em_out" 2>"$em_err" \
        && grep -q "fib(20) =6765" "$em_out"; then
        printf "."
        passed=$((passed + 1))
    else
        echo "FAIL (emscripten node): examples/wasm_wasi/main.she"
        cat "$em_err"
        failed=$((failed + 1))
    fi

    if "$SHEC" build examples/wasm_emscripten/main.she --target=emscripten -o "$em_html" >"$em_err" 2>&1 \
        && [ -f "$em_html" ]; then
        printf "."
        passed=$((passed + 1))
    else
        echo "FAIL (emscripten html): examples/wasm_emscripten/main.she"
        cat "$em_err"
        failed=$((failed + 1))
    fi
    echo ""
fi

echo "Wasm tests: Passed: $passed, Failed: $failed"
if [ "$failed" -ne 0 ]; then
    exit 1
fi
