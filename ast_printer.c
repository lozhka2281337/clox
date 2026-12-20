#include "ast_printer.h"

static char *parenthesize(char *name, ...);
static char *visit_binary(Expr *expr);
static char *visit_grouping(Expr *expr);
static char *visit_literal(Expr *expr);
static char *visit_unary(Expr *expr);

static char *str_from_str(char *str);
static char *str_from_double(double n);
static char *accept(Expr *expr);

char *ast_print(Expr *expr) {
	return accept(expr);
}

char *literal_to_str(Expr_literal expr) {
	Literal_type lit_type = expr.type;

	if (lit_type == LIT_NIL) {
		return str_from_str("nil");
	} else if (lit_type == LIT_NUMBER) {
		return str_from_double(expr.as.val);
	} else if (lit_type == LIT_STRING) {
		return expr.as.str;
	} else if (lit_type == LIT_BOOL) {
		if (expr.as.flag == 1) {
			return str_from_str("true");
		}
		return str_from_str("false");
	}

	return str_from_str("?");
}

static char *accept(Expr *expr) {
	switch (expr->type) {
		case BINARY:
			return visit_binary(expr);
		case GROUPING:
			return visit_grouping(expr);
		case LITERAL:
			return visit_literal(expr);
		case UNARY:
			return visit_unary(expr);
		default:
			return NULL;
	}
}

static char *visit_binary(Expr *expr) {
	return parenthesize(expr->as.binary->op.lexeme,
			expr->as.binary->left,
			expr->as.binary->right, NULL);
}

static char *visit_grouping(Expr *expr) {
	return parenthesize("group", expr->as.grouping->expr, NULL);
}

static char *visit_literal(Expr *expr) {
	return literal_to_str(*expr->as.literal);
}

static char *visit_unary(Expr *expr) {
	return parenthesize(expr->as.unary->op.lexeme, expr->as.unary->right, NULL);
}

static char *parenthesize(char *name, ...) {
	va_list vl;
	Expr *expr;
	char *out, *temp, *str_stack[EXPR_STACK_SIZE];
	int name_len = strlen(name);
	int out_len = 0, st_len = 0, out_ind = 0;

	va_start(vl, name);

	while ((expr = va_arg(vl, Expr *)) != NULL) {
		temp = accept(expr);
		str_stack[st_len] = temp;

		out_len += strlen(temp) + 1;	// + 1 for space
		st_len++;
	}

	out_len += 3 + name_len;
	// left/right parents + \0 + name len

	out = malloc(sizeof(char) * out_len);
	// TODO handle error

	out[out_ind] = '(';
	out_ind++;
	for (int i = 0; i < name_len; i++) {
		out[out_ind] = name[i];	
		out_ind++;
	}

	for (int i = 0; i < st_len; i++) {
		temp = str_stack[i];

		out[out_ind] = ' ';
		out_ind++;
		for (int i = 0; i < (int)strlen(temp); i++) {
			out[out_ind] = temp[i];
			out_ind++;
		}
		//free(temp);
	}
	out[out_ind] = ')';
	out_ind++;
	out[out_ind] = '\0';

	va_end(vl);

	return out;
}

static char *str_from_str(char *str) {
	int len = strlen(str);
	char *str_ptr = malloc(sizeof(char) * (len + 1));
	// TODO handle error

	for (int i = 0; i < len; i++) {
		str_ptr[i] = str[i];
	}
	str_ptr[len] = '\0';

	return str_ptr;
}

static char *str_from_double(double n) {
	int len;
	char temp[STR_DOUBLE_SIZE], *str;

	len = snprintf(temp, STR_DOUBLE_SIZE, "%g", n);
	if (len < 0) {
		// TODO error
	}

	str = malloc(sizeof(char) * (len + 1));
	if (str == NULL) {
		// TODO error
	}

	for (int i = 0; i < len; i++) {
		str[i] = temp[i];
	}
	str[len] = '\0';

	return str;
}
