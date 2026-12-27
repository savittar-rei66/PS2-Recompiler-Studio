#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

BUILD="${BUILD:-$HOME/ps2-test-build}"

mkdir -p "$BUILD"

CXX="${CXX:-clang++}"

FLAGS=(-std=c++17 -Wall -Wextra -I.)

SUITES=0

for source in tests/*_tests.cpp; do
    name=$(basename "$source" .cpp)

    echo
    echo "===== $name ====="

    "$CXX" "${FLAGS[@]}" \
        "$source" -o "$BUILD/$name"

    "$BUILD/$name"

    SUITES=$((SUITES + 1))

    echo "[PASSOU] $name"
done

if [ "$(uname -m)" != "aarch64" ]; then
    echo "Native tests require ARM64."
    exit 1
fi

run_native() {
    local generator="$1"
    local test="$2"
    local name="$3"

    echo
    echo "===== $name ====="

    "$CXX" "${FLAGS[@]}" \
        "$generator" -o "$BUILD/generate_$name"

    "$BUILD/generate_$name" "$BUILD/$name.S"

    "$CXX" -c "$BUILD/$name.S" \
        -o "$BUILD/$name.o"

    "$CXX" "${FLAGS[@]}" \
        "$test" "$BUILD/$name.o" \
        -o "$BUILD/$name"

    "$BUILD/$name"

    SUITES=$((SUITES + 1))

    echo "[PASSOU] $name"
}

run_native \
    tools/generate_native_block.cpp \
    tests/native/native_block_test.cpp \
    native_block

run_native \
    tools/generate_native_suite.cpp \
    tests/native/native_suite_test.cpp \
    native_suite

run_native \
    tools/generate_native_program.cpp \
    tests/native/native_program_test.cpp \
    native_program

echo
run_native \
    tools/generate_native_call.cpp \
    tests/native/native_call_test.cpp \
    native_call

echo

echo "===== native_memory_aot ====="

"$CXX" "${FLAGS[@]}" \
    tools/generate_native_memory.cpp \
    -o "$BUILD/generate_native_memory"

"$BUILD/generate_native_memory" \
    "$BUILD/native_memory_aot.S"

"$CXX" -c \
    "$BUILD/native_memory_aot.S" \
    -o "$BUILD/native_memory_aot.o"

"$CXX" "${FLAGS[@]}" \
    tests/native/native_memory_aot_test.cpp \
    core/recompilation/native_memory_helper.cpp \
    "$BUILD/native_memory_aot.o" \
    -o "$BUILD/native_memory_aot_test"

"$BUILD/native_memory_aot_test"

SUITES=$((SUITES + 1))

echo "[PASSOU] native_memory_aot"
echo


echo "===== native_mixed ====="

"$CXX" "${FLAGS[@]}" \
    tools/generate_native_mixed.cpp \
    -o "$BUILD/generate_native_mixed"

"$BUILD/generate_native_mixed" \
    "$BUILD/native_mixed.S" \
    "$BUILD/native_mixed_metadata.h"

"$CXX" -c \
    "$BUILD/native_mixed.S" \
    -o "$BUILD/native_mixed.o"

"$CXX" "${FLAGS[@]}" \
    -I"$BUILD" \
    tests/native/native_mixed_test.cpp \
    core/recompilation/native_memory_helper.cpp \
    "$BUILD/native_mixed.o" \
    -o "$BUILD/native_mixed_test"

"$BUILD/native_mixed_test"

SUITES=$((SUITES + 1))

echo "[PASSOU] native_mixed"
echo


echo "===== native_branch ====="

"$CXX" "${FLAGS[@]}" \
    tools/generate_native_branch.cpp \
    -o "$BUILD/generate_native_branch"

"$BUILD/generate_native_branch" \
    "$BUILD/native_branch.S" \
    "$BUILD/native_branch_metadata.h"

"$CXX" -c \
    "$BUILD/native_branch.S" \
    -o "$BUILD/native_branch.o"

"$CXX" "${FLAGS[@]}" \
    -I"$BUILD" \
    tests/native/native_branch_test.cpp \
    "$BUILD/native_branch.o" \
    -o "$BUILD/native_branch_test"

"$BUILD/native_branch_test"

SUITES=$((SUITES + 1))

echo "[PASSOU] native_branch"
echo


echo "===== native_control_flow ====="

"$CXX" "${FLAGS[@]}" \
    tools/generate_native_control_flow.cpp \
    -o "$BUILD/generate_native_control_flow"

"$BUILD/generate_native_control_flow" \
    "$BUILD/native_control_flow.S" \
    "$BUILD/native_control_flow_metadata.h"

"$CXX" -c \
    "$BUILD/native_control_flow.S" \
    -o "$BUILD/native_control_flow.o"

"$CXX" "${FLAGS[@]}" \
    -I"$BUILD" \
    tests/native/native_control_flow_test.cpp \
    core/recompilation/native_memory_helper.cpp \
    "$BUILD/native_control_flow.o" \
    -o "$BUILD/native_control_flow_test"

"$BUILD/native_control_flow_test"

SUITES=$((SUITES + 1))

echo "[PASSOU] native_control_flow"
echo

echo "===== native_chain ====="

"$CXX" "${FLAGS[@]}" \
    tools/generate_native_chain.cpp \
    -o "$BUILD/generate_native_chain"

"$BUILD/generate_native_chain" \
    "$BUILD/native_chain.S" \
    "$BUILD/native_chain_metadata.h"

"$CXX" -c "$BUILD/native_chain.S" \
    -o "$BUILD/native_chain.o"

"$CXX" "${FLAGS[@]}" -I"$BUILD" \
    tests/native/native_chain_test.cpp \
    "$BUILD/native_chain.o" \
    -o "$BUILD/native_chain_test"

"$BUILD/native_chain_test"

SUITES=$((SUITES + 1))

echo "[PASSOU] native_chain"

echo
echo "================================"
echo "Total suites passed: $SUITES"
echo "ALL TESTS PASSED"
echo "================================"
