#include "interpreter.h"

static Expr_literal visit_literal(Expr_literal expr);
static Expr_literal visit_grouping(Expr_grouping expr);
static Expr_literal visit_unary(Expr_unary expr);
static Expr_literal visit_binary(Expr_binary expr);

static void visit_expression_stmt(Stmt_expr stmt);
static void visit_print_stmt(Stmt_print stmt);
static void execute(Stmt stmt);

static Expr_literal evaluate(Expr expr);
static Expr_literal accept_expr(Expr expr);
static Expr_literal binary_plus(Expr_literal left, Expr_literal right);
static int is_truthy(Expr_literal expr);
static int is_equal(Expr_literal left, Expr_literal right);

void interpret(Stmt *statements, int len) {
	for (int i = 0; i < len; i++) {
		execute(statements[i]);
	}
}

static void execute(Stmt stmt) {
	switch (stmt.type) {
		case STMT_EXPR:
			visit_expression_stmt(stmt.as.s_expr);
			break;
		case STMT_PRINT:
			visit_print_stmt(stmt.as.s_print);
			break;
	}
}

static void visit_expression_stmt(Stmt_expr stmt) {
	evaluate(*stmt.expr);
	// run without return
}

static void visit_print_stmt(Stmt_print stmt) {
	Expr_literal value = evaluate(*stmt.value);
	char *out = literal_to_str(value);

	printf("%s\n", out);
//	free(out);
}

static Expr_literal accept_expr(Expr expr) {
	Expr_literal null_expr;
	null_expr.type = LIT_NIL;

	switch (expr.type) {
		case BINARY:
			return visit_binary(*expr.as.binary);
		case GROUPING:
			return visit_grouping(*expr.as.grouping);
		case LITERAL:
			return visit_literal(*expr.as.literal);
		case UNARY:
			return visit_unary(*expr.as.unary);
		default:
			return null_expr;
	}
}

static Expr_literal visit_literal(Expr_literal expr) {
	return expr;
}

static Expr_literal visit_grouping(Expr_grouping expr) {
	return evaluate(*expr.expr);
}

static Expr_literal evaluate(Expr expr) {
	return accept_expr(expr);
}

static Expr_literal visit_unary(Expr_unary expr) {
	Expr_literal right = evaluate(*expr.right);

	switch (expr.op.type) {
		case BANG:
			right.type = LIT_BOOL;
			right.as.flag = !is_truthy(right);
			return right;
		case MINUS:
			right.as.val = -right.as.val;
			return right;
		// TODO error
		default:
			return right;
	}

	right.type = LIT_NIL;
	return right;
}

static int is_truthy(Expr_literal expr) {
	if (expr.type == LIT_NIL) {
		return 0;
	} else if (expr.type == LIT_BOOL) {
		return expr.as.flag;
	}
	return 1;
}


static Expr_literal visit_binary(Expr_binary expr) {
	Expr_literal left = evaluate(*expr.left);
	Expr_literal right = evaluate(*expr.right);
	Expr_literal res;

	// equal
	res.type = LIT_BOOL;
	switch (expr.op.type) {
		case GREATER:
			res.as.flag = left.as.val > right.as.val;
			return res;
		case GREATER_EQUAL:
			res.as.flag = left.as.val >= right.as.val;
			return res;
		case LESS:
			res.as.flag = left.as.val < right.as.val;
			return res;
		case LESS_EQUAL:
			res.as.flag = left.as.val <= right.as.val;
			return res;
		case BANG_EQUAL:
			res.as.flag = !is_equal(left, right);
			return res;
		case EQUAL_EQUAL:
			res.as.flag = is_equal(left, right);
			return res;
		default: break;
	}

	// arithmetic
	res.type = LIT_NUMBER;
	switch (expr.op.type) {
		case MINUS:
			res.as.val = left.as.val - right.as.val;
			return res;
		case PLUS:
			res = binary_plus(left, right);
			return res;
		case SLASH:
			res.as.val = left.as.val / right.as.val;
			return res;
		case STAR:
			res.as.val = left.as.val * right.as.val;
			return res;
		default: break;
	}

	// TODO error
	return res;
}

static Expr_literal binary_plus(Expr_literal left, Expr_literal right) {
	Expr_literal res;
	int len1, len2, ind = 0;

	if (left.type == LIT_NUMBER && right.type == LIT_NUMBER) {
		res.type = LIT_NUMBER;
		res.as.val = left.as.val + right.as.val;
	} else if (left.type == LIT_STRING && right.type == LIT_STRING) {
		res.type = LIT_STRING;
		len1 = strlen(left.as.str);
		len2 = strlen(right.as.str);

		res.as.str = malloc(sizeof(char) * (len1 + len2 + 1));
		// TODO handle error
		for (int i = 0; i < len1; i++, ind++) {
			res.as.str[ind] = left.as.str[i];
		}
		for (int i = 0; i < len1; i++, ind++) {
			res.as.str[ind] = right.as.str[i];
		}

		res.as.str[ind] = '\0';
	}

	return res;
}

static int is_equal(Expr_literal left, Expr_literal right) {
	if (left.type != right.type) {
		return 0;
	}

	switch (left.type) {
		case LIT_NUMBER:
			return left.as.val == right.as.val;
		case LIT_BOOL:
			return left.as.flag == right.as.flag;
		case LIT_STRING:
			return strcmp(left.as.str, right.as.str) == 0;
		case LIT_NIL:
			return 1;
	}

	// nah
	return 0;
}
