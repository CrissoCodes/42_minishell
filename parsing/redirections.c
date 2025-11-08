#include "ast.h"
#include "tokens.h"
#include <stdlib.h>
#include "libft/libft.h"

bool is_redir(t_token_type type)
{
	return (type == TOKEN_REDIR_IN ||
			type == TOKEN_REDIR_OUT ||
			type == TOKEN_APPEND ||
			type == TOKEN_HERE_DOC);
}

void	add_redir(t_list **redirs, t_token **tokens, bool *status, int *indx)
{
	t_redir	*new_reddir;
	t_list	*new_node;

	if(tokens[*indx] == NULL)
		return ;
	new_reddir = malloc(sizeof(t_redir));
	if (new_reddir != NULL)
	{
		new_reddir->type = tokens[*indx]->type;
		new_reddir->fd = tokens[*indx]->fd;
		++*indx;
		if (tokens[*indx] != NULL && tokens[*indx]->type == TOKEN_WORD)
		{
			new_reddir->file = ft_strdup(tokens[*indx]->value);
			++*indx;
		}
		else//probablemante deberia regresar un error
			new_reddir->file = NULL;
	}
	new_node = ft_lstnew(new_reddir);
	ft_lstadd_back(redirs, new_node);
	// Werror silencers
	status = status;
	status = NULL;
}
