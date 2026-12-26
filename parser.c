#include "parser.h"

// TODO handle error ((Expr *)malloc)

static Expr *expression(Parser *parser);
static Expr *assignment(Parser *parser);
static Expr *or(Parser *parser);
static Expr *and(Parser *parser);
static Expr *equality(Parser *parser);
static Expr *comparison(Parser *parser);
static Expr *term(Parser *parser);
static Expr *factor(Parser *parser);
static Expr *unary(Parser *parser);
static Expr *primary(Parser *parser);

static int add_stmt(Parser *parser);
static Stmt statement(Parser *parser);
static Stmt print_statement(Parser *parser);
static Stmt expression_statement(Parser *parser);
static Stmt if_statement(Parser *parser);
static Stmt while_statement(Parser *parser);
static Stmt declaration(Parser *parser);
static Stmt var_declaration(Parser *parser);

static Stmt for_statement(Parser *parser);
static Stmt for_statement_increment(Stmt body, Expr *increment);
static Expr *for_statement_true_condition();
static Stmt for_statement_initializer(Stmt body, Stmt initializer);
static Stmt for_statement_body(Expr *condition, Stmt body);

static int block(Parser *parser, Stmt **statements, size_t *capacity, size_t *count);
static int match(Parser *parser, Token_type type);
static int check(Parser parser, Token_type type);
static int is_at_end(Parser parser);
static Token advance(Parser *parser);
static Token consume(Parser *parser, Token_type type, char *mes);
static Token peek(Parser parser);
static Token previous(Parser parser);

void parse(Parser *parser) {
	while (is_at_end(*parser) == 0) {
		add_stmt(parser);
	}
}

void init_parser(Parser *parser, Token *tokens) {
	parser->tokens = tokens;
	parser->current = 0;

	parser->stmt_size = START_STMT_ARR_SIZE;
	parser->stmt_len = 0;
	parser->statements = malloc(sizeof(Stmt) * parser->stmt_size);
	// TODO handle error
}

/* --- Stmt --- */

static int add_stmt(Parser *parser) {
	Stmt *temp, stmt;

	if (parser->stmt_len == parser->stmt_size) {
		temp = realloc(parser->statements, parser->stmt_size * 2);
		// TODO handle error
		if (temp == NULL) {
			return 1;
		}

		parser->statements = temp;
		parser->stmt_size *= 2;
	}

	stmt = declaration(parser);
	parser->statements[parser->stmt_len] = stmt;
	parser->stmt_len++;

	return 0;
}

static Stmt declaration(Parser *parser) {
	if (match(parser, VAR)) {
		return var_declaration(parser);
	}

	// TODO syncronize(); 8 char

	return statement(parser);
}

static Stmt var_declaration(Parser *parser) {
	Token name = consume(parser, IDENTIFIER, "Expect variable name.");
	Expr *initializer;
	Stmt stmt;

	if (match(parser, EQUAL)) {
		initializer = expression(parser);
	}

	consume(parser, SEMICOLON, "Expect ';' after variable declaration.");
	stmt.type = STMT_VAR;
	stmt.as.s_var.name = name;
	stmt.as.s_var.init = initializer;

	return stmt;
}

static Stmt statement(Parser *parser) {
	Stmt stmt, *statements;
	size_t count = 0, capacity = 0;

	if (match(parser, FOR)) {
		stmt = for_statement(parser);
		return stmt;
	} else if (match(parser, IF)) {
		stmt = if_statement(parser);
		return stmt;
	} else if (match(parser, PRINT)) {
		stmt = print_statement(parser);
		return stmt;
	} else if (match(parser, WHILE)) {
		stmt = while_statement(parser);
		return stmt;
	} else if (match(parser, LEFT_BRACE)) {
		block(parser, &statements, &capacity, &count);
		stmt.type = STMT_BLOCK;
		stmt.as.s_block.statements = statements;
		stmt.as.s_block.capacity = capacity;
		stmt.as.s_block.count = count;

		return stmt;
	}

	return expression_statement(parser);
}

static Stmt for_statement_increment(Stmt body, Expr *increment) {
	Stmt block;

	block.type = STMT_BLOCK;
	block.as.s_block.statements = malloc(sizeof(Stmt) * 2);
	// TODO handle error
	block.as.s_block.capacity = 2;
	block.as.s_block.count = 2;

	block.as.s_block.statements[0] = body;
	block.as.s_block.statements[1].type = STMT_EXPR;
	block.as.s_block.statements[1].as.s_expr.expr = increment;

	return block;
}

static Expr *for_statement_true_condition() {
	Expr *condition;

	condition = malloc(sizeof(Expr));
	// TODO handle error
	condition->type = LITERAL;
	condition->as.literal = malloc(sizeof(Expr_literal));
	// TODO handle error
	condition->as.literal->as.flag = 1;
	condition->as.literal->type = LIT_BOOL;

	return condition;
}

static Stmt for_statement_initializer(Stmt body, Stmt initializer) {
	Stmt outer_block = {0};

	outer_block.type = STMT_BLOCK;
	outer_block.as.s_block.statements = malloc(sizeof(Stmt) * 2);
	// TODO handle error
	outer_block.as.s_block.capacity = 2;
	outer_block.as.s_block.count = 2;

	outer_block.as.s_block.statements[0] = initializer;
	outer_block.as.s_block.statements[1] = body;

	return outer_block;
}

static Stmt for_statement_body(Expr *condition, Stmt body) {
	Stmt while_stmt;

	while_stmt.type = STMT_WHILE;
	while_stmt.as.s_while.condition = condition;
	while_stmt.as.s_while.body = malloc(sizeof(Stmt));
	// TODO handle error
	*while_stmt.as.s_while.body = body;

	return while_stmt;
}

static Stmt for_statement(Parser *parser) {
	Expr *condition = NULL, *increment = NULL;
	Stmt initializer = {0}, body = {0};
	int has_initializer = 0;

	consume(parser, LEFT_PAREN, "Expect '(' after 'for'.");

	if (match(parser, SEMICOLON)) {
		has_initializer = 0;
	} else if (match(parser, VAR)) {
		initializer = var_declaration(parser);
		has_initializer = 1;
	} else {
		initializer = expression_statement(parser);
		has_initializer = 1;
	}

	if (check(*parser, SEMICOLON) == 0) {
		condition = expression(parser);
	}
	consume(parser, SEMICOLON, "Expect ';' after loop condition.");

	if (check(*parser, RIGHT_PAREN) == 0) {
		increment = expression(parser);
	}
	consume(parser, RIGHT_PAREN, "Expect ')' after for clauses.");

	body = statement(parser);
	if (increment != NULL) {
		body = for_statement_increment(body, increment);
	}
	if (condition == NULL) {
		condition = for_statement_true_condition();
	}
	body = for_statement_body(condition, body);
	if (has_initializer) {
		body = for_statement_initializer(body, initializer);
	}

	return body;
}

static Stmt if_statement(Parser *parser) {
	Expr *condition;
	Stmt stmt, then_branch, else_branch = {0};

	consume(parser, LEFT_PAREN, "Expect '(' after 'if'.");
	condition = expression(parser);
	consume(parser, RIGHT_PAREN, "Expect ')' after 'if'.");
	then_branch = statement(parser);

	if (match(parser, ELSE)) {
		else_branch = statement(parser);
		stmt.as.s_if.else_branch = (Stmt* )malloc(sizeof(Stmt));
		*stmt.as.s_if.else_branch = else_branch;
	}

	stmt.as.s_if.then_branch = (Stmt* )malloc(sizeof(Stmt));
	// TODO handle error

	stmt.type = STMT_IF;
	stmt.as.s_if.condition = condition;
	*stmt.as.s_if.then_branch = then_branch;

	return stmt;
}

static Stmt print_statement(Parser *parser) {
	Stmt stmt;
	Expr *value = expression(parser);

	consume(parser, SEMICOLON, "Expect ';' after value.");

	stmt.type = STMT_PRINT;
	stmt.as.s_print.value = value;

	return stmt;
}

static Stmt while_statement(Parser *parser) {
	Expr *condition;
	Stmt body, stmt;

	consume (parser, LEFT_PAREN, "Expect '(' after 'while'.'");
	condition = expression(parser);
	consume(parser, RIGHT_PAREN, "Expect ')' after condition.");
	body = statement(parser);

	stmt.type = STMT_WHILE;
	stmt.as.s_while.condition = condition;
	stmt.as.s_while.body = (Stmt *)malloc(sizeof(Stmt));
	// TODO handle error
	*stmt.as.s_while.body = body;

	return stmt;
}

static Stmt expression_statement(Parser *parser) {
	Stmt stmt;
	Expr *expr = expression(parser);

	consume(parser, SEMICOLON, "Expect ';' after expression.");

	stmt.type = STMT_EXPR;
	stmt.as.s_expr.expr = expr;

	return stmt;
}

static int block(Parser *parser, Stmt **statements, size_t *capacity, size_t *count) {
	Stmt *temp;

	*capacity = START_STMT_BLOCK_SIZE;
	*count = 0;
	*statements = (Stmt *)malloc(sizeof(Stmt) * (*capacity));

	while (check(*parser, RIGHT_BRACE) == 0 && is_at_end(*parser) == 0) {
		Stmt stmt = declaration(parser);
		if (*count >= *capacity) {
			temp = realloc(*statements, sizeof(Stmt) * (*capacity) * 2);
			// TODO handle error
			if (temp == NULL) {
				return 1;
			}

			*statements = temp;
			(*capacity) *= 2;
		}

		(*statements)[*count] = stmt;
		(*count)++;
	}

	consume(parser, RIGHT_BRACE, "Expect '}' after block.");
	return 0;
}

/* --- Expr --- */

static Expr *expression(Parser *parser) {
	return assignment(parser);
}

static Expr *assignment(Parser *parser) {
	Token equals, name;
	Expr *expr, *value;

	expr = or(parser);

	if (match(parser, EQUAL)) {
		equals = previous(*parser);
		value = assignment(parser);

		if (expr->type == VARIABLE) {
			name = expr->as.variable->name;

			expr = (Expr *)malloc(sizeof(Expr));
			expr->as.assign = (Expr_assign *)malloc(sizeof(Expr_assign));
			// TODO handle error
			expr->type = ASSIGN;
			expr->as.assign->name = name;
			expr->as.assign->value = value;

			return expr;
		}

		// TODO error(equals, "Invalid assignment target.");
	}

	return expr;
}

static Expr *or(Parser *parser) {
	Token operator;
	Expr *expr, *right, *temp;

	expr = and(parser);

	while (match(parser, OR)) {
		operator = previous(*parser);
		right = and(parser);

		temp = (Expr *)malloc(sizeof(Expr));
		temp->as.logical = (Expr_logical *)malloc(sizeof(Expr_logical));
		// TODO handle error
		temp->type = LOGICAL;
		temp->as.logical->left = expr;
		temp->as.logical->op = operator;
		temp->as.logical->right = right;

		expr = temp;
	}

	return expr;
}

static Expr *and(Parser *parser) {
	Token operator;
	Expr *expr, *right, *temp;

	expr = equality(parser);
	while (match(parser, AND)) {
		operator = previous(*parser);
		right = equality(parser);

		temp = (Expr *)malloc(sizeof(Expr));
		temp->as.logical = (Expr_logical *)malloc(sizeof(Expr_logical));
		// TODO handle error
		temp->type = LOGICAL;
		temp->as.logical->left = expr;
		temp->as.logical->op = operator;
		temp->as.logical->right = right;

		expr = temp;
	}

	return expr;
}

static Expr *equality(Parser *parser) {
#ifdef DEBUG
	printf("equality\n");
#endif

	Token op;
	Expr *expr, *temp, *right;

	expr = comparison(parser);
	while (match(parser, BANG_EQUAL) || match(parser, EQUAL_EQUAL)) {
		op = previous(*parser);
		right = comparison(parser);

		// TODO hadnle error
		temp = (Expr *)malloc(sizeof(Expr));
		temp->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		temp->type = BINARY;
		temp->as.binary->left = expr;
		temp->as.binary->op = op;
		temp->as.binary->right = right;

		expr = temp;
	}

	return expr;
}

static Expr *comparison(Parser *parser) {
#ifdef DEBUG
	printf("comparison\n");
#endif

	Token op;
	Expr *expr, *temp, *right;

	expr = term(parser);
	while (match(parser, GREATER) || match(parser, GREATER_EQUAL) ||
		   match(parser, LESS) || match(parser, LESS_EQUAL)) {
		op = previous(*parser);
		right = term(parser);

		// TODO hadnle error
		temp = (Expr *)malloc(sizeof(*temp));
		temp->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		temp->type = BINARY;
		temp->as.binary->left = expr;
		temp->as.binary->op = op;
		temp->as.binary->right = right;

		expr = temp;
	}

	return expr;
}

static Expr *term(Parser *parser) {
#ifdef DEBUG
	printf("term\n");
#endif

	Token op;
	Expr *expr, *temp, *right;

	expr = factor(parser);
	while (match(parser, MINUS) || match(parser, PLUS)) {
		op = previous(*parser);
		right = factor(parser);

		// TODO hadnle error
		temp = (Expr *)malloc(sizeof(Expr));
		temp->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		temp->type = BINARY;
		temp->as.binary->left = expr;
		temp->as.binary->op = op;
		temp->as.binary->right = right;

		expr = temp;
	}

	return expr;
}

static Expr *factor(Parser *parser) {
#ifdef DEBUG
	printf("factor\n");
#endif

	Token op;
	Expr *expr, *temp, *right;

	expr = unary(parser);
	while (match(parser, SLASH) || match(parser, STAR)) {
		op = previous(*parser);
		right = unary(parser);

		// TODO hadnle error
		temp = (Expr *)malloc(sizeof(Expr));
		temp->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		temp->type = BINARY;
		temp->as.binary->left = expr;
		temp->as.binary->op = op;
		temp->as.binary->right = right;

		expr = temp;
	}

	return expr;
}

static Expr *unary(Parser *parser) {
#ifdef DEBUG
	printf("unary\n");
#endif

	Expr *expr, *right;
	Token op;

	if (match(parser, BANG) || match(parser, MINUS)) {
		op = previous(*parser);

		// TODO handle error
		expr = (Expr *)malloc(sizeof(expr));
		expr->as.unary = (Expr_unary *)malloc(sizeof(Expr_unary));

		right = unary(parser);
		expr->as.unary->op = op;
		expr->type = UNARY;
		expr->as.unary->right = right;

		return expr;
	}

	return primary(parser);
}

static Expr *primary(Parser *parser) {
#ifdef DEBUG
	printf("primary\n");
#endif

	Token token;
	Expr *expr;

	if (match(parser, LEFT_PAREN)) {
		expr = expression(parser);
		consume(parser, RIGHT_PAREN, "Exprect ')' after expression.");

		return expr;
	}

	expr = (Expr *)malloc(sizeof(Expr));

	if (match(parser, IDENTIFIER)) {
		token = previous(*parser);
		expr->type = VARIABLE;
		expr->as.variable = (Expr_variable *)malloc(sizeof(Expr_variable));
		expr->as.variable->name = token;

		return expr;
	}

	expr->as.literal = (Expr_literal *)malloc(sizeof(Expr_literal));
	expr->type = LITERAL;

	if (match(parser, NUMBER)) {
		token = previous(*parser);
		expr->as.literal->type = LIT_NUMBER;
		expr->as.literal->as.val = token.literal.as.val;

		return expr;
	} else if (match(parser, STRING)) {
		token = previous(*parser);
		expr->as.literal->type = LIT_STRING;
		expr->as.literal->as.str = token.literal.as.str;

		return expr;
	} else if (match(parser, FALSE)) {
		expr->as.literal->as.flag = 0;
		expr->as.literal->type = LIT_BOOL;

		return expr;
	} else if (match(parser, TRUE)) {
		expr->as.literal->as.flag = 1;
		expr->as.literal->type = LIT_BOOL;

		return expr;
	} else if (match(parser, NIL)) {
		expr->as.literal->type = LIT_NIL;

		return expr;
	}

	// TODO error: expect expression
	return expr;
}

/* --- tools --- */

static int match(Parser *parser, Token_type type) {
	if (check(*parser, type) == 1) {
		advance(parser);
		return 1;
	}
	return 0;
}

static Token consume(Parser *parser, Token_type type, char *mes) {
	Token token;
	if (check(*parser, type) == 1) {
		return advance(parser);
	}

	// TODO throw error
	printf("%s\n", mes);
	token.type = NIL;

	return token;
}

static int check(Parser parser, Token_type type) {
	Token token;
	if (is_at_end(parser) == 1) {
		return 0;
	}

	token = peek(parser);
	return token.type == type;
}

static Token advance(Parser *parser) {
	if (is_at_end(*parser) == 0) {
		parser->current++;
	}
	return previous(*parser);
}

static int is_at_end(Parser parser) {
	Token token = peek(parser);
	return token.type == ENDOF;
}

static Token peek(Parser parser) {
	return parser.tokens[parser.current];
}

static Token previous(Parser parser) {
	if (parser.current == 0) {
		return parser.tokens[parser.current];
	}
	return parser.tokens[parser.current - 1];
}
