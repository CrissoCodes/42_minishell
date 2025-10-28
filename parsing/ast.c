#include "parsing/ast.h"
#include "tokens.h"
#include <stdlib.h>

int	count_args(t_token **tokens)
{
	int	num;

	num = 0;
	while (tokens[num] != NULL && tokens[num]->type == TOKEN_WORD)
		++num;
	return (num);
}

t_command	*make_command(t_token ***tokens, bool	*status)
{
	t_command	*cmd;
	int			num;
	int			i;

	num = count_args(*tokens);
	i = 0;
	cmd = malloc(sizeof(t_command));
	cmd->arguments = malloc(sizeof(char*) * (num + 1));
	while(i < num)
	{
		cmd->arguments[i] = tokens[0][0]->value;
		++i;
		++(*tokens);
	}
	cmd->arguments[i] = NULL;
	status = NULL; // REMOVE
	return(cmd);
}

t_ast_node	*make_astnode(t_node_type type, t_token ***tokens, bool *status)
{
	t_ast_node	*new;

	new = malloc(sizeof(t_ast_node));
	new->type = type;
	if (new->type != AST_SIMPLE_CMD)
		++(*tokens);
	new->data = NULL;
	new->left = NULL;
	new->right = NULL;
	status = NULL; // REMOVE
	return(new);
}

t_ast_node *parse_simple_cmd(t_token ***tokens, bool *status)
{
	t_ast_node	*node;
	t_command	*cmd;
	t_list		*redirs;

	redirs = NULL;
	node = NULL;
	add_redir(&redirs, tokens);
	if (tokens[0][0] != NULL && tokens[0][0]->type == TOKEN_WORD)
	{
		cmd = make_command(tokens, status);
		node = make_astnode(AST_SIMPLE_CMD, tokens, status);
		node->data = cmd;
	}
	add_redir(&redirs, tokens);
	return(node);
}

t_ast_node *parse_cmd(t_token ***tokens, bool *status)
{
	t_ast_node *node;

	if (tokens[0][0] == NULL)
		return (NULL);
	if (tokens[0][0]->type == TOKEN_L_PAREN)
	{
		node = make_astnode(AST_PARENTHESES, tokens, status);
		node->left = parse_compoud_cmd(tokens, status);
		if (tokens[0][0]->type == TOKEN_R_PAREN)
			++(*tokens);
	}
	else
		node = parse_simple_cmd(tokens, status);
	return (node);
}

t_ast_node	*parse_pipeline(t_token ***tokens, bool *status)
{
	t_ast_node	*left_node;
	t_ast_node	*root;

	if (tokens[0][0] == NULL)
		return (NULL);
	root = parse_cmd(tokens, status);
	while (tokens[0][0] != NULL && tokens[0][0]->type == TOKEN_PIPE)
	{
		left_node = root;
		root = make_astnode(AST_PIPE, tokens, status);
		root->left =left_node;
		root->right = parse_cmd(tokens, status);
	}
	return(root);
}

t_ast_node *parse_compoud_cmd(t_token ***tokens, bool *status)
{
	t_ast_node *left_node;
	t_ast_node *root;

	if (tokens[0][0] == NULL)
		return (NULL);
	root = parse_pipeline(tokens, status);
	while(tokens[0][0] != NULL && (tokens[0][0]->type == TOKEN_AND_IF || tokens[0][0]->type == TOKEN_OR_IF))
	{
		left_node = root;
		if ( tokens[0][0]->type == TOKEN_AND_IF )
			root = make_astnode(AST_AND, tokens, status);
		else if (tokens[0][0]->type == TOKEN_OR_IF)
			root = make_astnode(AST_OR, tokens, status);
		root->left = left_node;
		root->right = parse_cmd(tokens, status);
	}
	return (root);
}

t_ast_node	*make_ast(t_token **tokens)
{
	t_ast_node *root;
	bool		status;

	status = SUCCESS;
	root = parse_compoud_cmd(&tokens, &status);

	return (root);
}
