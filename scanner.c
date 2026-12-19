#include "scanner.h"

static void scan_token(Scanner *scanner);
static void identifier(Scanner *scanner);
static void number(Scanner *scanner);
static void string(Scanner *scanner);

static char peek(Scanner scanner);
static char peek_next(Scanner scanner);
static char advance(Scanner *scanner);

static int match(Scanner *scanner, char expected);
static int is_alpha(char c);
static int is_digit(char c);
static int is_alpha_numeric(char c);
static int is_at_end(Scanner scanner);

static void add_token(Scanner *scanner, Token_type token_type, Literal literal);

static const keyword keywords[] = {
	{"and",    AND},
    {"class",  CLASS},
    {"else",   ELSE},
    {"false",  FALSE},
    {"for",    FOR},
    {"fun",    FUN},
    {"if",     IF},
    {"nil",    NIL},
    {"or",     OR},
    {"print",  PRINT},
    {"return", RETURN},
    {"super",  SUPER},
    {"this",   THIS},
    {"true",   TRUE},
    {"var",    VAR},
    {"while",  WHILE},
};

int init_scanner(Scanner *scanner, char *source) {
	scanner->source = source;
	scanner->tokens = malloc(sizeof(Token) * START_TOKEN_SIZE);
	if (scanner->tokens == NULL) {
		perror("scanner token array");
		return 1;
	}

	scanner->arr_token_size = START_TOKEN_SIZE;
	scanner->scan_token = scan_token;

	return 0;
}

void deinit_scanner(Scanner *scanner) {
	for (int i = 0; i < scanner->arr_token_len; i++) {
		if (scanner->tokens[i].type == STRING) {
			free(scanner->tokens[i].lexeme);
			free(scanner->tokens[i].literal.as.str);
		}
	}

	scanner->arr_token_size = 0;
	scanner->arr_token_len = 0;
	free(scanner->tokens);
}

void scan_tokens(Scanner *scanner) {
	Literal literal;

	scanner->start = 0;
	scanner->current = 0;
	scanner->line = 1;
	scanner->arr_token_len = 0;

	while (is_at_end(*scanner) == 0) {
		scanner->start = scanner->current;
		scan_token(scanner);
	}

	add_token(scanner, ENDOF, literal);
}

void print_tokens(Scanner *scanner) {
	char str[TOKEN_STR_SIZE];

	printf("--- Tokens ---\n");
	for (int i = 0; i < scanner->arr_token_len; i++) {
		token_to_str(scanner->tokens[i], str, TOKEN_STR_SIZE);
		printf("%s\n", str);
	}
	printf("---\n\n");
}

static void scan_token(Scanner *scanner) {
	Literal literal;
	char c = advance(scanner);

	switch (c) {
		case '(': add_token(scanner, LEFT_PAREN, literal);  break;
		case ')': add_token(scanner, RIGHT_PAREN, literal); break;
		case '{': add_token(scanner, LEFT_BRACE, literal);  break;
		case '}': add_token(scanner, RIGHT_BRACE, literal); break;
		case ',': add_token(scanner, COMMA, literal);       break;
		case '.': add_token(scanner, DOT, literal);         break;
		case '-': add_token(scanner, MINUS, literal);       break;
		case '+': add_token(scanner, PLUS, literal);        break;
		case ';': add_token(scanner, SEMICOLON, literal);   break;
		case '*': add_token(scanner, STAR, literal);        break;

		case '!':
				  //add_token(scanner, match(scanner, '=') ? BANG_EQUAL: BANG, literal); break;
				  if (match(scanner, '=')) {
					  add_token(scanner, BANG_EQUAL, literal);
				  } else {
					  add_token(scanner, BANG, literal);
				  } break;
		case '=':
				  //add_token(scanner, match(scanner, '=') ? EQUAL_EQUAL: EQUAL, literal); break;
				  if (match(scanner, '=')) {
					  add_token(scanner, EQUAL_EQUAL, literal);
				  } else {
					  add_token(scanner, EQUAL, literal);
				  } break;
		case '<': //add_token(scanner, match(scanner, '=') ? LESS_EQUAL    : LESS, literal);
				  if (match(scanner, '=')) {
					  add_token(scanner, LESS_EQUAL, literal);
				  } else {
					  add_token(scanner, LESS, literal);
				  } break;
		case '>': //add_token(scanner, match(scanner, '=') ? GREATER_EQUAL : GREATER, literal);
				  if (match(scanner, '=')) {
					  add_token(scanner, GREATER_EQUAL, literal);
				  } else {
					  add_token(scanner, GREATER, literal);
				  } break;
		case '/':
			if (match(scanner, '/')) {
				while (peek(*scanner) != '\n' && !is_at_end(*scanner)) advance(scanner);
			} else {
				add_token(scanner, SLASH, literal);
			}
			break;

		case ' ':
		case '\r':
		case '\t':
			break;

		case '\n':
			scanner->line++;
			break;

		case '"':
			string(scanner);
			break;

		default:
			if (is_digit(c)) {
				number(scanner);
			} else if (is_alpha(c)) {
				identifier(scanner);
			} else {
				string(scanner);
			}
			break;
	}
}

static char *get_substr(Scanner scanner, int start, int len) {
	char *str;

	str = malloc(sizeof(char) * (len + 1));
	if (str == NULL) {
		perror("memory allocation for string");
		return NULL;
	}

	for (int i = 0; i < len; i++) {
		str[i] = scanner.source[start + i];
	}
	str[len] = '\0';

	return str;
}

static void identifier(Scanner *scanner) {
	Literal literal;
	int start = scanner->start;
	char *str, len;
	Token_type type;

	while (is_alpha_numeric(peek(*scanner))) {
		advance(scanner);
	}

	len = scanner->current - start;
	str = get_substr(*scanner, start, len);
	type = find_keyword(str);
	free(str);

	add_token(scanner, type, literal);
}

static void number(Scanner *scanner) {
	Literal literal;
	double n = 0;
	int start = scanner->start, len;
	char *str;

	while (is_digit(peek(*scanner))) {
		advance(scanner);
	}

	if (peek(*scanner) == '.' && is_digit(peek_next(*scanner)))  {
		advance(scanner);

		while (is_digit(peek(*scanner))) {
			advance(scanner);
		}
	}

	len = scanner->current - start;
	str = get_substr(*scanner, start, len);
	n = strtod(str, NULL);
	literal.as.val = n;
	free(str);

	add_token(scanner, NUMBER, literal);
}

static void string(Scanner *scanner) {
	Literal literal;
	int start, len;
	char *str;

	while (peek(*scanner) != '"' && !is_at_end(*scanner)) {
		if (peek(*scanner) == '\n') {
			scanner->line++;
		}

		advance(scanner);
	}

	if (is_at_end(*scanner)) {
		// TODO
		//error_at_line(scanner->line, "Unterminated string.");
		return;
	}

	advance(scanner);

	start = scanner->start;
	len = scanner->current - start - 2;
	str = get_substr(*scanner, start, len);
	literal.as.str = str;

	add_token(scanner, STRING, literal);
}

static int match(Scanner *scanner, char expected) {
	if (is_at_end(*scanner)) {
		return 0;
	} else if (scanner->source[scanner->current] != expected) {
		return 0;
	}

	scanner->current++;
	return 1;
}

static char peek(Scanner scanner) {
	if (is_at_end(scanner)) return '\0';
	return scanner.source[scanner.current];
}

static char peek_next(Scanner scanner) {
	if (scanner.current + 1 >= (int)strlen(scanner.source)) {
		return '\0';
	}
	return scanner.source[scanner.current + 1];
}

static int is_alpha(char c) {
	return (c >= 'a' && c <= 'z') ||
		   (c >= 'A' && c <= 'Z') ||
		   c == '_';
}

static int is_digit(char c) {
	return c >= '0' && c <= '9';
}

static int is_alpha_numeric(char c) {
	return is_alpha(c) || is_digit(c);
}

static int is_at_end(Scanner scanner) {
	return scanner.current >= (int)strlen(scanner.source);
}

static char advance(Scanner *scanner) {
	char c = scanner->source[scanner->current];
	scanner->current++;

	return c;
}

static void add_token(Scanner *scanner, Token_type token_type, Literal literal) {
	Token new_token, *temp;
	char *text;
	int len = 0;

	if (token_type != ENDOF) {
		len = scanner->current - scanner->start;
	}

	text = malloc(sizeof(char) * (len + 1));
	if (text == NULL) {
		perror("memory allocation for token");
		return;
	}

	for (int i = 0; i < len; i++) {
		text[i] = scanner->source[i + scanner->start];
	}
	text[len] = '\0';

	if (scanner->arr_token_len == scanner->arr_token_size) {
		temp = realloc(scanner->tokens, sizeof(Token) * scanner->arr_token_size * 2);
		if (temp == NULL) {
			perror("memory reallocation for tokens");
			return;
		}

		scanner->tokens = temp;
		scanner->arr_token_size *= 2;
	}

	new_token = (Token){text, literal, token_type, scanner->line};
	scanner->tokens[scanner->arr_token_len] = new_token;
	scanner->arr_token_len++;
}

Token_type find_keyword(char *key) {
	int keywords_count = sizeof(keywords) / sizeof(keywords[0]);

	for (int i = 0; i < keywords_count; i++) {
		if (strcmp(keywords[i].key, key) == 0) {
			return keywords[i].value;
		}
	}

	return IDENTIFIER;
}
