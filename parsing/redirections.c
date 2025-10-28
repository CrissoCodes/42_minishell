#include "parsing/ast.h"
#include "parsing/tokens.h"
#include <stdlib.h>
#include "libft/libft.h"


t_redir		*make_new_redir(t_token ***tokens)
{
	t_redir	*new;

	new = malloc(sizeof(t_redir));
	if (new != NULL)
	{
		new->type = tokens[0][0]->type;
		new->fd = tokens[0][0]->fd;
		++(tokens);
		if (tokens[0][0] == TOKEN_WORD)
		{
			new->file = tokens[0][0]->value;
			++(*tokens);
		}
		else
			new->file = NULL;
	}
	return (new);
}

void	add_redir(t_list **redirs, t_token ***tokens)
{
	t_redir	*element;
	t_list	*new;

	if(tokens[0][0] == NULL)
		return ;
	while (tokens[0][0]->type == TOKEN_REDIR_IN
	|| tokens[0][0]->type == TOKEN_REDIR_OUT
	|| tokens[0][0]->type == TOKEN_APPEND
	|| tokens[0][0]->type == TOKEN_HERE_DOC)
	{
		element = make_new_redir(tokens);
		new = ft_lstnew(element);
		ft_lstadd_back(redirs, new);
	}
}
