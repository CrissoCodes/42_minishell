#include "ast.h"
#include "tokens.h"
#include <stdlib.h>

int	count_args(t_token **tokens)
{
	int	num;
	int index;

	num = 0;
	index = 0;
	while (tokens[index] != NULL )
	{
		if (tokens[index]->type == TOKEN_WORD && is_assignment(tokens[index]->value) == false)
		{
			++num;
			++index;
		}
		else if(tokens[index]->type == TOKEN_WORD && is_assignment(tokens[index]->value) == true)
			++index;
		else if (is_redir(tokens[index]->type))
			++index;
		else
			return(num);
	}
	return (num);
}

t_command	*make_command(t_token ***tokens, int n, bool *status)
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
	while(tokens[0][0] != NULL)
	{
		if (tokens[0][0]->type == TOKEN_WORD && is_assignment(tokens[0][0]->value) == false)
		{
			cmd->arguments[i] = tokens[0][0]->value;
			++i;
			++(*tokens);
		}
		else if (tokens[0][0]->type == TOKEN_WORD && is_assignment(tokens[0][0]->value) == true && i == 0)
			add_assignment(&cmd->assignments, tokens, status);
		else if (is_redir(tokens[0][0]->type))
			add_redir(&cmd->redirs, tokens, status);
		else
			break;
	}
	return(cmd);
}

t_ast_node	*make_astnode( t_node_type type, t_token ***tokens, bool *status)
{
	t_ast_node	*new;

	new = malloc(sizeof(t_ast_node));
	new->type = type;
	if (new->type != AST_SIMPLE_CMD && new->type != AST_ASSIGNMENT)
		++(*tokens);
	new->data = NULL;
	new->left = NULL;
	new->right = NULL;
	new->root = NULL;
	new->tokens = NULL;
	status = false; // REMOVE: Warning silencer
	return(new);
}

t_ast_node *parse_simple_cmd(t_token ***tokens, bool *status)
{
	t_ast_node	*node;
	t_command	*cmd;
	t_list 		*assignments;
	int			n;

	assignments = NULL;
	if (tokens[0][0] == NULL )
		return(NULL);
	n = count_args(*tokens);
	if (n != 0 || is_redir(tokens[0][0]->type))
	{
		cmd = make_command(tokens, n, status);
		node = make_astnode(AST_SIMPLE_CMD, tokens, status);
		node->data = cmd;
	}
	else
	{
		while(tokens[0][0] != NULL && tokens[0][0]->type == TOKEN_WORD)
		{
 			if (is_assignment(tokens[0][0]->value) == true)
				add_assignment(&assignments, tokens, status);
			else
				break;
		}
		node = make_astnode(AST_ASSIGNMENT, tokens, status);
		node->data = assignments;
	}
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
		node->left->root = node;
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
		root->left->root = root;
		root->right->root = root;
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
		root->left->root = root;
		root->right->root = root;
	}
	return (root);
}

t_ast_node	*make_ast(t_token **tokens)
{
	t_ast_node *root;
	bool		status;
	t_token		**start;

	start = tokens;
	status = SUCCESS;
	root = parse_compoud_cmd(&start, &status);
	root->tokens = tokens;
	return (root);
}
