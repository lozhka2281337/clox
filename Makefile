CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wformat=2
LDFLAGS = 
DEBUG_FLAGS = -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer

SRCS = scanner.c parser.c token_type.c token.c ast_printer.c interpreter.c lox.c map.c environment.c lox_error.c

OBJ_DIR = obj/release
OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))
TARGET = lox

DEBUG_OBJ_DIR = obj/debug
DEBUG_OBJS = $(addprefix $(DEBUG_OBJ_DIR)/, $(SRCS:.c=.o))
DEBUG_TARGET = temp/debug_lox


# --- main version ---

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $(TARGET)

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)


# --- debug version ---

debug: $(DEBUG_TARGET)

$(DEBUG_TARGET): $(DEBUG_OBJS) | $(dir $(DEBUG_TARGET))
	$(CC) $(LDFLAGS) $(DEBUG_FLAGS) $(DEBUG_OBJS) -o $@

$(DEBUG_OBJ_DIR)/%.o: %.c | $(DEBUG_OBJ_DIR)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c $< -o $@

$(DEBUG_OBJ_DIR) $(dir $(DEBUG_TARGET)):
	mkdir -p $@


clean:
	rm -rf obj $(TARGET) $(DEBUG_TARGET)

.PHONY: clean debug
