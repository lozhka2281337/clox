CC = gcc
CFLAGS = -Wall -Wextra
DEBUG_FLAGS = -DDEBUG
OBJ_DIR = obj
SRCS = scanner.c parser.c token_type.c token.c ast_printer.c interpreter.c lox.c
OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))
TARGET = lox

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: clean debug
