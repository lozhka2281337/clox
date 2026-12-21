#ifndef LOX_PARSER_H
#define LOX_PARSER_H

#include "token.h"
#include "token_type.h"
#include "expr.h"
#include "stmt.h"

#include <stdlib.h>

#define START_STMT_ARR_SIZE 512

typedef struct {
	Token *tokens;
	int current;

	Stmt *statements;
	size_t stmt_size;
	size_t stmt_len;
} Parser;

void parse(Parser *parser);
void init_parser(Parser *parser, Token *tokens);

#endif
