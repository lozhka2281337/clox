#ifndef LOX_STMT_H
#define LOX_STMT_H

#include "expr.h"
#include "token.h"

typedef enum {
	STMT_PRINT, STMT_EXPR, STMT_VAR
} Stmt_type;

typedef struct {
	Expr *value;
} Stmt_print;

typedef struct {
	Expr *expr;
} Stmt_expr;

typedef struct {
	Token name;
	Expr *init;
} Stmt_var;

typedef struct {
	Stmt_type type;
	union {
		Stmt_print s_print;
		Stmt_expr s_expr;
		Stmt_var s_var;
	} as;
} Stmt;

#endif
