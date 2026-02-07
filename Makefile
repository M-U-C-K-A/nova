# Nova Programming Language - Makefile

CC = cc
CFLAGS = -Wall -Wextra -O2 -I.
DEBUG_FLAGS = -g -DDEBUG

SRC_DIR = src
RUNTIME_DIR = runtime
BUILD_DIR = build

SRCS = main.c \
       $(SRC_DIR)/lexer.c \
       $(SRC_DIR)/ast.c \
       $(SRC_DIR)/parser.c \
       $(SRC_DIR)/codegen.c

RUNTIME_SRCS = $(RUNTIME_DIR)/nova_runtime.c

TARGET = nova

.PHONY: all clean debug install test test-all benchmark help

all: $(TARGET)

$(TARGET): $(SRCS) $(RUNTIME_SRCS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

clean:
	rm -f $(TARGET)
	rm -f *.c.tmp
	rm -f examples/*.c examples/*[^.nva]
	rm -f benchmarks/benchmark_c

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Test all examples
test-all: $(TARGET)
	@echo "=== Testing All Examples ==="
	@for f in examples/*.nva; do \
		echo "--- $$f ---"; \
		./$(TARGET) run "$$f" || exit 1; \
		echo ""; \
	done
	@echo "=== All tests passed! ==="

# Quick test
test: $(TARGET)
	@echo "=== Quick Test ==="
	./$(TARGET) run examples/01_hello_world.nva

# Run benchmark comparison
benchmark: $(TARGET)
	@bash benchmarks/run_benchmarks.sh

# Show lexer output
test-lexer: $(TARGET)
	./$(TARGET) tokens examples/01_hello_world.nva

# Show AST output
test-ast: $(TARGET)
	./$(TARGET) ast examples/01_hello_world.nva

# Help
help:
	@echo "Nova Language Build System"
	@echo ""
	@echo "Targets:"
	@echo "  all        - Build the Nova compiler"
	@echo "  debug      - Build with debug symbols"
	@echo "  clean      - Remove build artifacts"
	@echo "  install    - Install to /usr/local/bin"
	@echo "  test       - Quick test with hello_world"
	@echo "  test-all   - Run all example tests"
	@echo "  benchmark  - Run benchmark comparison"
	@echo "  help       - Show this help"
