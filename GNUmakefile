TARGET_NAME = web

# Compiler and flags
# CFLAGS ?= -Wall -Wextra -pedantic -DMG_TLS=MG_TLS_OPENSSL 
# LDFLAGS ?= -lssl -lcrypto
CFLAGS ?= -Wall -Wextra -pedantic 
LDFLAGS ?= 

# Directories
SRC_DIR = src
INCLUDE_DIR = $(SRC_DIR)/include
OBJ_DIR = obj
BIN_DIR = bin

# Files
SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(wildcard $(INCLUDE_DIR)/*.h)

# Executable name
EXEC = $(BIN_DIR)/$(TARGET_NAME)

# Default target
all: $(EXEC)

termux: CFLAGS += -O2 -march=armv8-a -mtune=cortex-a53 -DMG_ARCH=MG_ARCH_UNIX
termux: LDFLAGS += 
# termux: TARGET_NAME = web-aarch64
# termux: OBJ_DIR = obj-aarch64
termux: $(EXEC)

# Rule for creating object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(DEPS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Rule for creating the executable
$(EXEC): $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Clean target
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

run: $(EXEC)
	./$(EXEC)

test: $(EXEC)
	./test.sh

# Phony targets
.PHONY: all termux clean run test
