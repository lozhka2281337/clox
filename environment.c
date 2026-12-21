#include "environment.h"

int init_environment(Environment *env) {
	int res = map_init(&env->values);
	return res;
}

void env_define(Environment *env, char *name, Expr_literal value) {
	Expr_literal *map_val = (Expr_literal *)malloc(sizeof(*map_val));
	// TODO handle error

	*map_val = value;
	map_put(&env->values, name, map_val);
}

Expr_literal env_get(Environment *env, Token name) {
	Expr_literal *value = NULL, nil_val;

	int res = map_get(env->values, name.lexeme, (void **)&value);
	if (res == 0 && value != NULL) {
		return *value;
	}

	// TODO "Undefined variable '" + name.lexeme + "'/:");
	nil_val.type = LIT_NIL;
	return nil_val;
}
