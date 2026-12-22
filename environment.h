#ifndef LOX_ENVIRONMENT_H
#define LOX_ENVIRONMENT_H

#include <stdlib.h>

#include "expr.h"
#include "map.h"

typedef struct Environment {
	struct Environment *enclosing;
	Map values;
} Environment;

int init_environment(Environment *env, Environment *enclosing);
int env_define(Environment *env, const char *name, Expr_literal value);
int env_get(Environment *env, const char *name, Expr_literal *value);
int env_assign(Environment *env, const char *name, Expr_literal value);

#endif
