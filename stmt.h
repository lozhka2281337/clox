#ifndef LOX_STMT_H
#define LOX_STMT_H

#include "expr.h"
#include "token.h"

#define START_STMT_BLOCK_SIZE 1024

typedef struct Stmt Stmt;

typedef enum {
	STMT_PRINT, STMT_EXPR, STMT_VAR, STMT_BLOCK, STMT_IF, STMT_WHILE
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
	Stmt *statements;
	size_t capacity;
	size_t count;
} Stmt_block;

typedef struct {
	Expr *condition;
	Stmt *then_branch;
	Stmt *else_branch;
} Stmt_if;

typedef struct {
	Expr *condition;
	Stmt *body;
} Stmt_while;

struct Stmt {
	Stmt_type type;
	union {
		Stmt_print s_print;
		Stmt_expr s_expr;
		Stmt_var s_var;
		Stmt_block s_block;
		Stmt_if s_if;
		Stmt_while s_while;
	} as;
};

#endif
