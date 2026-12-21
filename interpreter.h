#ifndef LOX_INTERPRETER_H
#define LOX_INTERPRETER_H

#include <string.h>
#include <stdlib.h>

#include "expr.h"
#include "stmt.h"
#include "ast_printer.h"
#include "environment.h"

void interpret(Environment *env, Stmt *statements, int len);

#endif
