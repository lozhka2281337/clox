#ifndef LOX_EXPR_H
#define LOX_EXPR_H

#include "token.h"

typedef struct Expr Expr;

typedef enum {
	BINARY, GROUPING, LITERAL, UNARY, VARIABLE, ASSIGN, LOGICAL
} Expr_type;

typedef enum {
	LIT_NUMBER, LIT_STRING, LIT_BOOL, LIT_NIL
} Literal_type;

typedef struct {
	Expr *left;
	Token op;
	Expr *right;
} Expr_binary;

typedef struct {
	Expr *expr;
} Expr_grouping;

typedef struct {
	Literal_type type;
	union {
		char *str;
		double val;
		int flag;	// bool
	} as;
} Expr_literal;

typedef struct {
	Token op;
	Expr *right;
} Expr_unary;

typedef struct {
	Token name;
} Expr_variable;

typedef struct {
	Token name;
	Expr *value;
} Expr_assign;

typedef struct {
	Expr *left;
	Token op;
	Expr *right;
} Expr_logical;

struct Expr {
	Expr_type type;
	union {
		Expr_binary *binary;
		Expr_grouping *grouping;
		Expr_literal *literal;
		Expr_unary *unary;
		Expr_variable *variable;
		Expr_assign *assign;
		Expr_logical *logical;
	} as;
};

#endif
