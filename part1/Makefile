SRC := src
BIN := bin
TRACE := traces

SRCS := $(wildcard $(SRC)/*.c)
EXES := $(patsubst $(SRC)/%.c, $(BIN)/%, $(SRCS))
TRACES := $(patsubst $(SRC)/%.c, $(TRACE)/%.trace, $(SRCS))

CC := gcc
CFLAGS := -Wall -Wextra -g

# Default: build everything and trace them
all: $(TRACES)

# Run strace on each binary to make .trace file
$(TRACE)/%.trace: $(BIN)/%
	mkdir -p $(TRACE)
	strace -o $@ $<

# Build each .c as its own executable
$(BIN)/%: $(SRC)/%.c
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

# Clean generated files
clean:
	rm -f $(BIN) $(TRACES) $@

.PHONY: all clean
