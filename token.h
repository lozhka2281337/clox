#ifndef LOX_TOKEN_H
#define LOX_TOKEN_H

#include "token_type.h"
#include <stdio.h>

// TODO union
typedef struct {
	union {
		char *str;
		double val;
	} as;
} Literal;

typedef struct {
	char *lexeme;
	Literal literal;
	Token_type type;
	int line;
} Token;

char *token_to_str(Token token, char *out, int out_size);
	
#endif
