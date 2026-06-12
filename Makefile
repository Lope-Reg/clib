# clog 日志库 Makefile

CC       = gcc
CFLAGS   = -Wall -Wextra -O2 -I include
AR       = ar
ARFLAGS  = rcs

# 目录
SRC_DIR  = src
INC_DIR  = include
LIB_DIR  = lib
BUILD_DIR = build
EXAM_DIR = example

# 目标
LIB      = $(LIB_DIR)/libclog.a
EXAMPLE  = $(BUILD_DIR)/example

# 源文件
SRC      = $(SRC_DIR)/clog.c
OBJ      = $(BUILD_DIR)/clog.o
EXAM_SRC = $(EXAM_DIR)/example.c
EXAM_OBJ = $(BUILD_DIR)/example.o

.PHONY: all example clean

all: $(LIB)

$(LIB): $(OBJ)
	@mkdir -p $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

example: $(EXAMPLE)
	@echo "Run: ./$(EXAMPLE)"

$(EXAMPLE): $(EXAM_OBJ) $(LIB)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -lpthread -o $@

$(BUILD_DIR)/%.o: $(EXAM_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR) logs
