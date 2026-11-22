# CAD - build the exercises and run the tests
# make        -> compile every exercise into build/
# make test   -> run tests/run_tests.sh
# make clean  -> remove build/

CC     ?= gcc
CFLAGS ?= -O2 -Wall -pthread

.PHONY: all test clean

# folder names have spaces, so the loop is done in the shell
all:
	@mkdir -p build
	@find exercises -path '*/given' -prune -o -name '*.c' -print | while read -r f; do \
		out="build/$$(echo "$${f%.c}" | sed 's|^exercises/||; s|[ /]|_|g')"; \
		echo "CC $$f"; \
		$(CC) $(CFLAGS) -w -o "$$out" "$$f" -lm || echo "   (skipped, does not compile)"; \
	done

test:
	@bash tests/run_tests.sh

clean:
	rm -rf build
