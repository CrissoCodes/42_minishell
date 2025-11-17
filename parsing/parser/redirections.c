#include "ast.h"
#include "utilities_parser.h"
#include "tokens.h"
#include <stdlib.h>
#include "libft.h"

bool is_redir(t_token_type type)
{
	return (type == TOKEN_REDIR_IN ||
			type == TOKEN_REDIR_OUT ||
			type == TOKEN_APPEND ||
			type == TOKEN_HERE_DOC);
}

void	add_redir(t_list **redirs, t_parser *parser)
{
	t_redir	*new_reddir;
	t_list	*new_node;

	new_reddir = malloc(sizeof(t_redir));
	if (new_reddir == NULL)
	{
		parser->status = ERR_ALLOC;
		return;
	}
	new_reddir->type = parser->tokens[parser->indx]->type;
	if (new_reddir->type == TOKEN_HERE_DOC)
		parser->here_doc = true;
	new_reddir->fd = parser->tokens[parser->indx]->fd;
	++parser->indx;
	if (parser->tokens[parser->indx] != NULL && parser->tokens[parser->indx]->type == TOKEN_WORD)
	{
		new_reddir->file = ft_strdup(parser->tokens[parser->indx]->value);
		if (new_reddir->file == NULL)
			parser->status = ERR_ALLOC;
		++parser->indx;
	}
	else//probablemante deberia regresar un error
		parser->status = MISSING_FILE;
	if (parser->status == SUCCESS)
	{
		new_node = ft_lstnew(new_reddir);
		ft_lstadd_back(redirs, new_node);
	}
	else
		free(new_reddir);
}


int	count_args(t_token **tokens, int indx)
{
	int	num;

	num = 0;
	while (tokens[indx] != NULL )
	{
		if (tokens[indx]->type == TOKEN_WORD &&
			 (is_assignment(tokens[indx]->value) == false || num > 0))
		{
			++num;
			++indx;
		}
		else if(tokens[indx]->type == TOKEN_WORD && 
			is_assignment(tokens[indx]->value) == true && num == 0)
			++indx;
		else if (is_redir(tokens[indx]->type))
			indx = indx + 2;
		else
			return(num);
	}
	return (num);
}
t_command *init_cmd(int	n, t_parser *parser)
{
	t_command	*cmd;

	cmd = malloc(sizeof(t_command));
	if (cmd == NULL)
	{
		parser->status = ERR_ALLOC;
		return (NULL);
	}
	cmd->n_args = n;
	if (n == 0)
		cmd->arguments = NULL;
	else
	{
		cmd->arguments = malloc(sizeof(char*) * (cmd->n_args + 1));
		if (cmd->arguments == NULL)
		{
			parser->status = ERR_ALLOC;
			return(NULL);
		}
		cmd->arguments[n] = NULL;
	}
	cmd->redirs = NULL;
	cmd->assignments = NULL;
	return(cmd);
}

t_command	*make_command(int n, t_parser *parser)
{
	t_command	*cmd;
	int			i;

	i = 0;
	cmd = init_cmd(n, parser);
	if (parser->status == ERR_ALLOC)
		return (NULL);
	while(parser->tokens[parser->indx] != NULL && parser->status == SUCCESS)
	{
		if (parser->tokens[parser->indx]->type == TOKEN_WORD &&
		 (is_assignment(parser->tokens[parser->indx]->value) == false || i > 0))
		{
			cmd->arguments[i] = ft_strdup(parser->tokens[parser->indx]->value);
			if (cmd->arguments[i] == NULL)
				parser->status = ERR_ALLOC;
			++i;
			++parser->indx;
		}
		else if (parser->tokens[parser->indx]->type == TOKEN_WORD && 
		is_assignment(parser->tokens[parser->indx]->value) == true && i == 0)
			add_assignment(&cmd->assignments, parser, true);
		else if (is_redir(parser->tokens[parser->indx]->type))
			add_redir(&cmd->redirs, parser);
		else
			break;
	}
	if (parser->status == ERR_ALLOC)
	{
		del_args(cmd->arguments);
      	ft_lstclear(&cmd->assignments, del_assingment);
		ft_lstclear(&cmd->redirs, del_reddir);
		free(cmd);
		return(NULL);
	}
	else
		return(cmd);
}
