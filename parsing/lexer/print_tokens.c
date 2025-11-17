#include "tokens.h"
#include "libft.h"
#include <stdio.h>

void	print_tokens(t_token	**tokens)
{
	int		i;

	i = 0;
	static const char *token_type_str[] = {
		"WORD",
		"PIPE",
		"AND_IF",
		"OR_IF",
		"REDIR_IN",
		"REDIR_OUT",
		"APPEND",
		"HERE_DOC",
		"DELIMITER",
		"L_PARENTHESES",
		"R_PARENTHESES",
		"UNKOWN",
		"DOLLAR",
		"TOK_EOF"
	};
	if (tokens == NULL)
		return;
	while ( tokens[i] != NULL)
	{
		if (tokens[i]->fd != -1)
			printf("type = %s\t value = %s\t fd = %d\n", token_type_str[tokens[i]->type], tokens[i]->value, tokens[i]->fd);
		else
			printf("type = %s\t value = %s\n", token_type_str[tokens[i]->type], tokens[i]->value);
		++i;
	}
}