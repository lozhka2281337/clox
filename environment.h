#ifndef LOX_ENVIRONMENT_H
#define LOX_ENVIRONMENT_H

#include <stdlib.h>

#include "expr.h"
#include "map.h"

typedef struct {
	// map<char *, Expr_literal>
	Map values;
} Environment;

int init_environment(Environment *env);
int env_define(Environment *env, const char *name, Expr_literal value);
int env_get(Environment *env, const char *name, Expr_literal *value);

#endif
