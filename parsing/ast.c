#include "ast.h"
#include "tokens.h"
#include <stdlib.h>

int	count_args(t_token **tokens, int indx)
{
	int	num;

	num = 0;
	while (tokens[indx] != NULL )
	{
		if (tokens[indx]->type == TOKEN_WORD && (is_assignment(tokens[indx]->value) == false || num > 0))
		{
			++num;
			++indx;
		}
		else if(tokens[indx]->type == TOKEN_WORD && is_assignment(tokens[indx]->value) == true && num == 0)
			++indx;
		else if (is_redir(tokens[indx]->type))
			indx = indx +2;
		else
			return(num);
	}
	return (num);
}

t_command	*make_command(t_token **tokens, int n, bool *status, int *indx)
{
	t_command	*cmd;
	int			i;

	i = 0;
	cmd = malloc(sizeof(t_command));
	cmd->n_args = n;
	if (n == 0)
		cmd->arguments = NULL;
	else
	{
		cmd->arguments = malloc(sizeof(char*) * (cmd->n_args + 1));
		cmd->arguments[n] = NULL;
	}
	cmd->redirs = NULL;
	cmd->assignments = NULL;
	while(tokens[*indx] != NULL)
	{
		if (tokens[*indx]->type == TOKEN_WORD && (is_assignment(tokens[*indx]->value) == false || i > 0))
		{
			cmd->arguments[i] = ft_strdup(tokens[*indx]->value);
			++i;
			++*indx;
		}
		else if (tokens[*indx]->type == TOKEN_WORD && is_assignment(tokens[*indx]->value) == true && i == 0)
			add_assignment(&cmd->assignments, tokens, status, indx);
		else if (is_redir(tokens[*indx]->type))
			add_redir(&cmd->redirs, tokens, status, indx);
		else
			break;
	}
	return(cmd);
}

t_ast_node	*make_astnode( t_node_type type, t_token **tokens, bool *status, int *indx)
{
	t_ast_node	*new;

	new = malloc(sizeof(t_ast_node));
	new->type = type;
	if (new->type != AST_SIMPLE_CMD && new->type != AST_ASSIGNMENT)
		++(*indx);
	new->data = NULL;
	new->left = NULL;
	new->right = NULL;
	new->root = NULL;
	return(new);
	// Werror silencers
	status = status;
	status = NULL;
	tokens = tokens;
	tokens = NULL;
}

t_ast_node *parse_simple_cmd(t_token **tokens, bool *status, int *indx)
{
	t_ast_node	*node;
	t_command	*cmd;
	t_list 		*assignments;
	int			n;

	assignments = NULL;
	if (tokens[*indx] == NULL )
		return(NULL);
	n = count_args(tokens, *indx);
	if (n != 0 || is_redir(tokens[*indx]->type))
	{
		cmd = make_command(tokens, n, status, indx);
		node = make_astnode(AST_SIMPLE_CMD, tokens, status, indx);
		node->data = cmd;
	}
	else
	{
		while(tokens[*indx] != NULL && tokens[*indx]->type == TOKEN_WORD)
		{
 			if (is_assignment(tokens[*indx]->value) == true)
				add_assignment(&assignments, tokens, status, indx);
			else
				break;
		}
		node = make_astnode(AST_ASSIGNMENT, tokens, status, indx);
		node->data = assignments;
	}
	return(node);
}

t_ast_node *parse_cmd(t_token **tokens, bool *status, int *indx)
{
	t_ast_node *node;

	if (tokens[*indx] == NULL)
		return (NULL);
	if (tokens[*indx]->type == TOKEN_L_PAREN)
	{
		node = make_astnode(AST_PARENTHESES, tokens, status, indx);
		node->left = parse_compoud_cmd(tokens, status, indx);
		if (tokens[*indx]->type == TOKEN_R_PAREN)
			++*indx;
		node->left->root = node;
	}
	else
		node = parse_simple_cmd(tokens, status, indx);
	return (node);
}

t_ast_node	*parse_pipeline(t_token **tokens, bool *status, int *indx)
{
	t_ast_node	*left_node;
	t_ast_node	*root;

	if (tokens[*indx] == NULL)
		return (NULL);
	root = parse_cmd(tokens, status, indx);
	while (tokens[*indx] != NULL && tokens[*indx]->type == TOKEN_PIPE)
	{
		left_node = root;
		root = make_astnode(AST_PIPE, tokens, status, indx);
		root->left =left_node;
		root->right = parse_cmd(tokens, status, indx);
		root->left->root = root;
		root->right->root = root;
	}
	return(root);
}

t_ast_node *parse_compoud_cmd(t_token **tokens, bool *status, int *indx)
{
	t_ast_node *left_node;
	t_ast_node *root;

	if (tokens[*indx] == NULL)
		return (NULL);
	root = parse_pipeline(tokens, status, indx);
	while(tokens[*indx] != NULL && (tokens[*indx]->type == TOKEN_AND_IF || tokens[*indx]->type == TOKEN_OR_IF))
	{
		left_node = root;
		if ( tokens[*indx]->type == TOKEN_AND_IF )
			root = make_astnode(AST_AND, tokens, status, indx);
		else if (tokens[*indx]->type == TOKEN_OR_IF)
			root = make_astnode(AST_OR, tokens, status, indx);
		root->left = left_node;
		root->right = parse_pipeline(tokens, status, indx);
		root->left->root = root;
		root->right->root = root;
	}
	return (root);
}

t_ast_node	*make_ast(t_token **tokens)
{
	t_ast_node *root;
	bool		status;
	int			indx;

	status = SUCCESS;
	indx = 0;
	root = parse_compoud_cmd(tokens, &status, &indx);
	lexer_destroy_tokens(tokens);
	return (root);
}
