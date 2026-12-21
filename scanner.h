#ifndef LOX_SCANNER_H
#define LOX_SCANNER_H

#include "token_type.h"
#include "token.h"
//#include "error_handler.h"

#include <stdlib.h>
#include <string.h>
#include <math.h>

#define START_TOKEN_SIZE 512
#define TOKEN_STR_SIZE 256

typedef struct {
	char *source;
	// token array
	Token *tokens;
	size_t arr_token_size;
	size_t arr_token_len;

	int start;
	int current;
	int line;

	void (*scan_token)();
} Scanner;

typedef struct {
	char *key;
	Token_type value;
} keyword;

int init_scanner(Scanner *scanner, char *source);
void deinit_scanner(Scanner *scanner);
void scan_tokens(Scanner *scanner);
void print_tokens(Scanner *scanner);

Token_type find_keyword(char *key);

#endif
