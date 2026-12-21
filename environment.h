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
void env_define(Environment *env, char *name, Expr_literal value);
Expr_literal env_get(Environment *env, Token name);

#endif
