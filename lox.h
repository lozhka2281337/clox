#ifndef LOX_LOX_H
#define LOX_LOX_H

#include <sys/stat.h>

#include "scanner.h"
#include "parser.h"
#include "expr.h"
#include "ast_printer.h"
#include "interpreter.h"
#include "environment.h"

//#include "error_handler.h"

#define START_PROMT_BUF_SIZE 256

typedef struct {
	int had_error;

	void (*run)(char *);
	int (*run_file)(const char *);
	int (*run_promt)();
} Lox;

#endif
