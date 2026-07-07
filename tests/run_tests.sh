#!/bin/bash
# Corre todos los tests y verifica resultados.
# Uso: ./tests/run_tests.sh  (desde riscv-sim/)

SIM=./riscv-sim
PASS=0; FAIL=0

run_test() {
    local name=$1; local bin=$2; local check_reg=$3; local expected=$4
    local result steps
    result=$(timeout 10 bash -c "printf 'load %s\nrun\nregs\nquit\n' '$bin' | $SIM" 2>/dev/null \
             | grep -oP "x${check_reg}\s+\(\s*\w+\)\s*=\s*0x\K[0-9A-Fa-f]+")
    steps=$(timeout 10 bash -c "printf 'load %s\nrun\nquit\n' '$bin' | $SIM" 2>/dev/null \
            | grep -oP "Pasos: \K[0-9]+")
    local dec=$((16#${result:-FFFFFFFF}))
    if [ "$dec" -eq "$expected" ]; then
        printf "  [OK]   %-34s  x%d = %d  (%s pasos)\n" "$name" "$check_reg" "$dec" "$steps"
        ((PASS++))
    else
        printf "  [FAIL] %-34s  x%d = %d, esperado %d\n" "$name" "$check_reg" "$dec" "$expected"
        ((FAIL++))
    fi
}

echo "=== RISC-V Simulator — Test Suite ==="
echo ""
echo "── Tests generados por Python ──────────────────────────────────────"
run_test "riscvtest.bin  (Python)"    "tests/riscvtest.bin"     31  0
run_test "sum_loop.bin"               "tests/sum_loop.bin"      31  1
run_test "memtest.bin"                "tests/memtest.bin"       31  0
echo ""
echo "── Tests compilados con GCC RV32I ──────────────────────────────────"
run_test "riscvtest_asm.bin  (GAS)"   "tests/riscvtest_asm.bin" 31  0
run_test "quicksort.bin  (C)"         "tests/quicksort.bin"     31  0
run_test "symtree.bin  (C)"           "tests/symtree.bin"       31  0
echo ""
echo "Resultado: $PASS OK, $FAIL FAIL"
[ "$FAIL" -eq 0 ] && exit 0 || exit 1
