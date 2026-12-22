#include "environment.h"

int init_environment(Environment *env) {
	int res = map_init(&env->values);
	return res;
}

int env_define(Environment *env, const char *name, Expr_literal value) {
	int res;
	Expr_literal *map_val, *existing;

	res = map_get(env->values, name, (void **)&existing);
	if (res == 0) {
		*existing = value;
		return 0;
	}

	map_val = (Expr_literal *)malloc(sizeof(*map_val));
	// TODO handle error

	*map_val = value;
	res = map_put(&env->values, name, map_val);

	return res;
}

int env_get(Environment *env, const char *name, Expr_literal *value) {
	Expr_literal *found = NULL;

	int res = map_get(env->values, name, (void **)&found);
	if (res == 0 && found != NULL) {
		*value = *found;
		return 0;
	}

	// TODO "Undefined variable '" + name+ "'/:");
	return 1;
}
