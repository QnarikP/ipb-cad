#!/bin/bash
# Builds and runs the small tests for the class exercises.
# Usage: tests/run_tests.sh   (or just: make test)

cd "$(dirname "$0")/.." || exit 1

CC=${CC:-gcc}
CFLAGS="-O2 -w -pthread"
OUT=build/tests
EX="exercises/2 - pthreads/exercises"
mkdir -p "$OUT"

pass=0
fail=0

ok()  { echo "  PASS  $1"; pass=$((pass + 1)); }
bad() { echo "  FAIL  $1"; fail=$((fail + 1)); }

# C tests that include the exercise code directly
for t in tests/test_*.c; do
    name=$(basename "$t" .c)
    if $CC $CFLAGS -o "$OUT/$name" "$t" -lm; then
        if timeout 60 "$OUT/$name"; then ok "$name"; else bad "$name"; fi
    else
        bad "$name (does not compile)"
    fi
done

# programs that read from stdin: check the output
$CC $CFLAGS -o "$OUT/pt6" "$EX/pt6/solution.c"
echo 10 | "$OUT/pt6" > "$OUT/pt6.txt"
if [ $? -eq 55 ] && grep -q "is 55" "$OUT/pt6.txt"; then ok "pt6 triangular(10) = 55"; else bad "pt6 triangular"; fi

$CC $CFLAGS -o "$OUT/collatz" "$EX/pt5_collatz/collatz.c"
seq_6=$(echo 6 | "$OUT/collatz" | tr -d '\r' | sed 's/Enter a number: //' | tr '\n' ' ')
if [ "$seq_6" = "3 10 5 16 8 4 2 1 " ]; then ok "collatz 6"; else bad "collatz 6 (got: $seq_6)"; fi

# all workers have to report before main finishes
$CC $CFLAGS -o "$OUT/pt20_cond" "$EX/pt_20/solution_cond_var.c"
timeout 10 "$OUT/pt20_cond" > "$OUT/pt20.txt"
if [ $? -eq 0 ] && [ "$(grep -c "I'm the worker" "$OUT/pt20.txt")" -eq 10 ] \
   && tail -n 1 "$OUT/pt20.txt" | grep -q "Thread is done"; then
    ok "pt20 condition variable"
else
    bad "pt20 condition variable"
fi

# MPI only if it is installed (not on every machine)
if command -v mpicc > /dev/null && ls exercises/3\ -\ mpi/*.c > /dev/null 2>&1; then
    for f in exercises/3\ -\ mpi/*.c; do
        n=$(basename "$f" .c)
        if mpicc -o "$OUT/mpi_$n" "$f" && timeout 30 mpirun -np 2 "$OUT/mpi_$n" > /dev/null; then
            ok "mpi $n"
        else
            bad "mpi $n"
        fi
    done
else
    echo "  SKIP  mpi (no mpicc or no mpi sources)"
fi

echo
echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
