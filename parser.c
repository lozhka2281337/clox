#include "parser.h"

// TODO handle error ((Expr *)malloc)

static Expr *expression(Parser *parser);
static Expr *equality(Parser *parser);
static Expr *comparison(Parser *parser);
static Expr *term(Parser *parser);
static Expr *factor(Parser *parser);
static Expr *unary(Parser *parser);
static Expr *primary(Parser *parser);

static int match(Parser *parser, Token_type type);
static int check(Parser parser, Token_type type);
static int is_at_end(Parser parser);
static Token advance(Parser *parser);
static Token consume(Parser *parser, Token_type type, char *mes);
static Token peek(Parser parser);
static Token previous(Parser parser);

Expr *parse(Parser *parser) {
	// TODO handler error
	return expression(parser);
}

void init_parser(Parser *parser, Token *tokens) {
	parser->tokens = tokens;
	parser->current = 0;
}

static Expr *expression(Parser *parser) {
	return equality(parser);
}

static Expr *equality(Parser *parser) {
#ifdef DEBUG
	printf("equality\n");
#endif

	Token op;
	Expr *expr, *left, *right;

	left = comparison(parser);
	while (match(parser, BANG_EQUAL) || match(parser, EQUAL_EQUAL)) {
		op = previous(*parser);
		right = comparison(parser);

		// TODO hadnle error
		expr = (Expr *)malloc(sizeof(Expr));
		expr->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		expr->type = BINARY;
		expr->as.binary->left = left;
		expr->as.binary->op = op;
		expr->as.binary->right = right;

		return expr;
	}

	return left;
}

static Expr *comparison(Parser *parser) {
#ifdef DEBUG
	printf("comparison\n");
#endif

	Token op;
	Expr *expr, *left, *right;

	left = term(parser);
	while (match(parser, GREATER) || match(parser, GREATER_EQUAL) ||
		   match(parser, LESS) || match(parser, LESS_EQUAL)) {
		op = previous(*parser);
		right = term(parser);

		// TODO hadnle error
		expr = (Expr *)malloc(sizeof(Expr));
		expr->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		expr->type = BINARY;
		expr->as.binary->left = left;
		expr->as.binary->op = op;
		expr->as.binary->right = right;

		return expr;
	}

	return left;
}

static Expr *term(Parser *parser) {
#ifdef DEBUG
	printf("term\n");
#endif

	Token op;
	Expr *expr, *left, *right;

	left = factor(parser);
	while (match(parser, MINUS) || match(parser, PLUS)) {
		op = previous(*parser);
		right = factor(parser);

		// TODO hadnle error
		expr = (Expr *)malloc(sizeof(Expr));
		expr->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		expr->type = BINARY;
		expr->as.binary->left = left;
		expr->as.binary->op = op;
		expr->as.binary->right = right;

		return expr;
	}

	return left;
}

static Expr *factor(Parser *parser) {
#ifdef DEBUG
	printf("factor\n");
#endif

	Token op;
	Expr *expr, *left, *right;

	left = unary(parser);
	while (match(parser, SLASH) || match(parser, STAR)) {
		op = previous(*parser);
		right = unary(parser);

		// TODO hadnle error
		expr = (Expr *)malloc(sizeof(Expr));
		expr->as.binary = (Expr_binary *)malloc(sizeof(Expr_binary));

		expr->type = BINARY;
		expr->as.binary->left = left;
		expr->as.binary->op = op;
		expr->as.binary->right = right;

		return expr;
	}

	return left;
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
		expr->as.unary = (Expr_unary *)malloc(sizeof(Expr_unary *));

		right = unary(parser);
		expr->as.unary->op = op;
		expr->type = UNARY;
		expr->as.unary->right = right;

		return right;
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
		expr->type = LITERAL;
		expr->as.literal->as.flag = 0;
		expr->as.literal->type = LIT_BOOL;
		return expr;
	} else if (match(parser, TRUE)) {
		expr->type = LITERAL;
		expr->as.literal->as.flag = 1;
		expr->as.literal->type = LIT_BOOL;
		return expr;
	} else if (match(parser, NIL)) {
		expr->type = LITERAL;
		expr->as.literal->type = LIT_NIL;
		return expr;
	}

	// TODO error: expect expression
	return expr;
}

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
