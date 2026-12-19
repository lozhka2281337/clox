#include "token.h"

char *token_to_str(Token token, char *out, int out_size){
	const char *token_type_str = token_type_to_str(token.type);
	Token_type type = token.type;

	snprintf(out, out_size, "%s %s ", token_type_str, token.lexeme);
/*TODO
	if (type == NIL) {
		snprintf(out, out_size, "null");
	} else if (type == NUMBER) {
		//snprintf(out, out_size, "%f", (double)(*token.literal));
	} else if (type == STRING) {
		snprintf(out, out_size, "%s", (char *)token.literal);
	} else {
		snprintf(out, out_size, "?");
	}
*/
	return out;
}
