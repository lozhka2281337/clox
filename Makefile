CC = gcc
CFLAGS = -Wall -Wextra
DEBUG_FLAGS = -DDEBUG
OBJS = scanner.o parser.o lox.o token_type.o token.o ast_printer.o
TARGET = lox

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: clean debug
