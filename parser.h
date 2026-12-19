#ifndef LOX_PARSER_H
#define LOX_PARSER_H

#include "token.h"
#include "token_type.h"
#include "expr.h"

#include <stdlib.h>

typedef struct {
	Token *tokens;
	int current;
} Parser;

Expr *parse(Parser *parser);
void init_parser(Parser *parser, Token *tokens);

#endif
