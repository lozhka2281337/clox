#include "lox_error.h"

void report(int *error_code, int line, const char *mes) {
	fprintf(stderr, "[line %d] Error: %s\n", line, mes);
	*error_code = 1;
}
