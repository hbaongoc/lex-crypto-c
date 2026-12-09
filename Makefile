
CC := gcc
CFLAGS := -std=c99 -Wall -Wextra -Werror -pedantic -Iinclude
LDLIBS := -lm

TARGET := lex_crypto
BUILD_DIR := build

SRC := $(wildcard src/*.c) \
       $(wildcard src/core/*.c) \
       $(wildcard src/aes/*.c) \
       $(wildcard src/lex/*.c)

HEADERS := $(wildcard include/*.h) \
           $(wildcard include/core/*.h) \
           $(wildcard include/aes/*.h) \
           $(wildcard include/lex/*.h)

CORE_SRC := $(filter-out src/main.c,$(SRC))
TEST_SRC := $(wildcard tests/test_*.c)

ifeq ($(OS),Windows_NT)
    EXE := .exe
    SHELL := cmd.exe
    MKDIR = if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
    CLEAN_DIR = if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
    CLEAN_EXE = if exist "$(TARGET)$(EXE)" del /q "$(TARGET)$(EXE)"
else
    EXE :=
    MKDIR = mkdir -p "$(BUILD_DIR)"
    CLEAN_DIR = rm -rf "$(BUILD_DIR)"
    CLEAN_EXE = rm -f "$(TARGET)$(EXE)"
endif

TEST_BIN := $(patsubst tests/%.c,$(BUILD_DIR)/%$(EXE),$(TEST_SRC))

.PHONY: all run test clean $(TEST_BIN)

all: $(TARGET)$(EXE)

$(TARGET)$(EXE): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $@ $(LDLIBS)

run: all
	./$(TARGET)$(EXE)

$(BUILD_DIR):
	$(MKDIR)

$(TEST_BIN): $(BUILD_DIR)/%$(EXE): tests/%.c $(CORE_SRC) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< $(CORE_SRC) -o $@ $(LDLIBS)
	./$@

test: $(TEST_BIN)
ifeq ($(strip $(TEST_SRC)),)
	@echo No unit tests available yet.
else
	@echo All unit tests passed.
endif

clean:
	$(CLEAN_DIR)
	$(CLEAN_EXE)
