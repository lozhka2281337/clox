#include "interpreter.h"

static Expr_literal visit_literal(Expr_literal expr);
static Expr_literal visit_grouping(Environment *env, Expr_grouping expr);
static Expr_literal visit_unary(Environment *env, Expr_unary expr);
static Expr_literal visit_binary(Environment *env, Expr_binary expr);
static Expr_literal visit_var_expr(Environment *env, Expr_variable expr);
static Expr_literal visit_assign_expr(Environment *env, Expr_assign expr);
static Expr_literal visit_logical_expr(Environment *env, Expr_logical expr);

static void visit_expression_stmt(Environment *env, Stmt_expr stmt);
static void visit_print_stmt(Environment *env, Stmt_print stmt);
static void visit_var_stmt(Environment *env, Stmt_var stmt);
static void visit_block_stmt(Environment *env, Stmt_block stmt);
static void visit_if_stmt(Environment *env, Stmt_if stmt);
static void visit_while_stmt(Environment *env, Stmt_while stmt);

static void execute(Environment *env, Stmt stmt);
static void execute_block(Environment *new_env, Stmt_block stmt);

static Expr_literal evaluate(Environment *env, Expr expr);
static Expr_literal accept_expr(Environment *env, Expr expr);
static Expr_literal binary_plus(Expr_literal left, Expr_literal right);
static int is_truthy(Expr_literal expr);
static int is_equal(Expr_literal left, Expr_literal right);

void interpret(Environment *env, Stmt *statements, int len) {
	for (int i = 0; i < len; i++) {
		execute(env, statements[i]);
	}
}

static void execute(Environment *env, Stmt stmt) {
	switch (stmt.type) {
		case STMT_EXPR:
			visit_expression_stmt(env, stmt.as.s_expr);
			break;
		case STMT_PRINT:
			visit_print_stmt(env, stmt.as.s_print);
			break;
		case STMT_VAR:
			visit_var_stmt(env, stmt.as.s_var);
			break;
		case STMT_BLOCK:
			  visit_block_stmt(env, stmt.as.s_block);
			  break;
		case STMT_IF:
			  visit_if_stmt(env, stmt.as.s_if);
			  break;
		case STMT_WHILE:
			  visit_while_stmt(env, stmt.as.s_while);
			  break;
	}
}


static void visit_if_stmt(Environment *env, Stmt_if stmt) {
	Expr_literal expr = evaluate(env, *stmt.condition);
	if (is_truthy(expr) == 1) {
		execute(env, *stmt.then_branch);
	} else {
		execute(env, *stmt.else_branch);
	}
}

static void visit_while_stmt(Environment *env, Stmt_while stmt) {
	while (is_truthy(evaluate(env, *stmt.condition))) {
		execute(env, *stmt.body);
	}
}

static void visit_expression_stmt(Environment *env, Stmt_expr stmt) {
	evaluate(env, *stmt.expr);
	// run without return
}

static void visit_print_stmt(Environment *env, Stmt_print stmt) {
	Expr_literal value;
	char *out;

	if  (stmt.value == NULL) {
		return;
	}

	value = evaluate(env, *stmt.value);
	out = literal_to_str(value);

	printf("%s\n", out);
}

static void visit_var_stmt(Environment *env, Stmt_var stmt) {
	Expr_literal value;
	// TODO handle error
	if (stmt.init != NULL) {
		value = evaluate(env, *stmt.init);
	} else {
		value.type = LIT_NIL;
	}

	env_define(env, stmt.name.lexeme, value);
}

static void visit_block_stmt(Environment *env, Stmt_block stmt) {
	Environment new_env;
	init_environment(&new_env, env);

	execute_block(&new_env, stmt);
}

static void execute_block(Environment *new_env, Stmt_block stmt) {
	for (int i = 0; i < (int)stmt.count; i++) {
		execute(new_env, stmt.statements[i]);
	}
}

static Expr_literal visit_var_expr(Environment *env, Expr_variable expr) {
	Expr_literal value;
	env_get(env, expr.name.lexeme, &value);

	return value;
}

static Expr_literal visit_assign_expr(Environment *env, Expr_assign expr) {
	Expr_literal value = evaluate(env, *expr.value);
	env_assign(env, expr.name.lexeme, value);

	return value;
}

static Expr_literal visit_logical_expr(Environment *env, Expr_logical expr) {
	Expr_literal left = evaluate(env, *expr.left);

	if (expr.op.type == OR) {
		if (is_truthy(left)) {
			return left;
		}
	} else {
		if (is_truthy(left) == 0) {
			return left;
		}
	}

	return evaluate(env, *expr.right);
}

static Expr_literal accept_expr(Environment *env, Expr expr) {
	Expr_literal null_expr;
	null_expr.type = LIT_NIL;

	switch (expr.type) {
		case BINARY:
			return visit_binary(env, *expr.as.binary);
		case GROUPING:
			return visit_grouping(env, *expr.as.grouping);
		case LITERAL:
			return visit_literal(*expr.as.literal);
		case UNARY:
			return visit_unary(env, *expr.as.unary);
		case VARIABLE:
			return visit_var_expr(env, *expr.as.variable);
		case ASSIGN:
			return visit_assign_expr(env, *expr.as.assign);
		case LOGICAL:
			return visit_logical_expr(env, *expr.as.logical);
	}

	return null_expr;
}

static Expr_literal visit_literal(Expr_literal expr) {
	return expr;
}

static Expr_literal visit_grouping(Environment *env, Expr_grouping expr) {
	return evaluate(env, *expr.expr);
}

static Expr_literal evaluate(Environment *env, Expr expr) {
	return accept_expr(env, expr);
}

static Expr_literal visit_unary(Environment *env, Expr_unary expr) {
	Expr_literal right = evaluate(env, *expr.right);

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

static Expr_literal visit_binary(Environment *env, Expr_binary expr) {
	Expr_literal left = evaluate(env, *expr.left);
	Expr_literal right = evaluate(env, *expr.right);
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
