#include "lox.h"

static int read_line(char **buf,  int *buf_size, int *buf_len);
static int read_file(FILE *f, char *buf, long long *buf_size, long long *buf_len);
static int run(char *source);
static int run_file(const char *path);
static int run_promt();
static long long get_file_size(const char *filename);

static long long get_file_size(const char *filename) {
	struct stat st;
	if (stat(filename, &st) == 0) {
		return (long long)st.st_size;
	}

	return -1;
}

static int read_file(FILE *f, char *buf, long long *buf_size, long long *buf_len) {
	int c;

	if (buf == NULL || f == NULL) {
		return -2;
	}

	while ((c = fgetc(f)) != EOF) {
		if (*buf_len >= *buf_size - 1) {
			return -1;
		}

		buf[*buf_len] = c;
		(*buf_len)++;
	}

	buf[*buf_len] = '\0';

	return c;
}

static int run(char *source) {
	int error_code;
	Scanner scanner;
	Parser parser;
	Environment env;

	error_code = init_scanner(&scanner, source);
	if (error_code != 0) {
		return error_code;
	}

	error_code = scan_tokens(&scanner);
	if (error_code != 0) {
		return error_code;
	}
	init_parser(&parser, scanner.tokens);
	//print_tokens(&scanner);

	parse(&parser);

	init_environment(&env, NULL);
	interpret(&env, parser.statements, parser.stmt_len);

	deinit_scanner(&scanner);

	return 0;
}

static int run_file(const char *path) {
	char *buf;
	long long buf_size, buf_len = 0;
	FILE *f = fopen(path, "rb");
	if (f == NULL) {
		perror("could not open file");
		return 1;
	}

	buf_size = get_file_size(path) + 1;
	if (buf_size < 0) {
		perror("get size of file");
		fclose(f);
		return 2;
	}

	buf = malloc(sizeof(char) * buf_size);
	if (buf == NULL) {
		perror("buffer memory allocation");
		fclose(f);
		return 3;
	}

	read_file(f, buf, &buf_size, &buf_len);
	run(buf);
	free(buf);
	fclose(f);

	return 0;
}

static int read_line(char **buf,  int *buf_size, int *buf_len) {
	char *temp;
	int c;

	if (*buf == NULL) {
		return -2;
	}

	while ((c = getchar()) != EOF && c != '\n') {
		if (*buf_len >= *buf_size - 1) {
			temp = realloc(*buf, *buf_size * 2);
			if (temp == NULL) {
				perror("buffer memory reallocation");
				return -3;
			}

			*buf = temp;
			*buf_size *= 2;
		}

		(*buf)[*buf_len] = c;
		(*buf_len)++;
	}

	(*buf)[*buf_len] = '\0';

	return c;
}

static int run_promt() {
	char *buf;
	int c, buf_len = 0, buf_size = START_PROMT_BUF_SIZE;

	buf = malloc(sizeof(char) * buf_size);
	if (buf == NULL) {
		perror("buffer memory allocation");
		return 1;
	}

	for (;;) {
		printf("> ");

		c = read_line(&buf, &buf_size, &buf_len);
		if (c == EOF) {
			break;
		}

		run(buf);
		buf_len = 0;
		buf[0] = '\0';
	}

	free(buf);

	return 0;
}

int main(int argc, char **argv) {
	if (argc > 2) {
		printf("Usage: clox [script]\n");
		return 64;
	} else if (argc == 2) {
		return run_file(argv[1]);
	}

	return run_promt();
}
