#ifndef LOX_AST_PRINTER
#define LOX_AST_PRINTER

#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#include "expr.h"

#define STR_DOUBLE_SIZE 64
#define EXPR_STACK_SIZE 16

char *ast_print(Expr *expr);
char *literal_to_str(Expr_literal expr);

#endif
