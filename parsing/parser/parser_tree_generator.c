#include "utilities_parser.h"
#include <stdlib.h>

t_ast_node	*make_astnode( t_node_type type, t_parser *parser)
{
	t_ast_node	*new;

	new = malloc(sizeof(t_ast_node));
	if (new == NULL)
		return (parser->status = ERR_ALLOC, NULL);
	new->type = type;
	if (new->type != AST_SIMPLE_CMD && new->type != AST_ASSIGNMENT)
		++parser->indx;
	new->data = NULL;
	new->left = NULL;
	new->right = NULL;
	new->root = NULL;
	return(new);
}

t_ast_node *parse_simple_cmd(t_parser *parser)
{
	t_ast_node	*node;
	t_command	*cmd;
	t_list 		*assignments;
	int			n;

	if (parser->status != SUCCESS || parser->tokens[parser->indx] == NULL)
		return (NULL);
	assignments = NULL;
	n = count_args(parser->tokens, parser->indx);
	if (n != 0 || is_redir(parser->tokens[parser->indx]->type))
	{
		cmd = make_command(n, parser);
		if (cmd == NULL)
			return (NULL);
		node = make_astnode(AST_SIMPLE_CMD, parser);
		if (node != NULL)
			node->data = cmd;
	}
	else if (n == 0 && parser->tokens[parser->indx] != NULL && parser->tokens[parser->indx]->type == TOKEN_WORD)
	{
		while(parser->tokens[parser->indx] != NULL &&
		parser->tokens[parser->indx]->type == TOKEN_WORD && parser->status == SUCCESS)
		{
 			if (is_assignment(parser->tokens[parser->indx]->value) == true)
				add_assignment(&assignments, parser, false);
			else
				break;
		}
		if (parser->status == ERR_ALLOC)
		{
			ft_lstclear(&assignments, del_assingment);
			return(NULL);
		}
		node = make_astnode(AST_ASSIGNMENT, parser);
		if (node != NULL)
			node->data = assignments;
	}
	else
		return(NULL);
	return(node);
}

t_ast_node *parse_cmd(t_parser *parser)
{
	t_ast_node *node;

	if (parser->status != SUCCESS || parser->tokens[parser->indx] == NULL)
		return (NULL);
	if (parser->tokens[parser->indx]->type == TOKEN_L_PAREN)
	{
		node = make_astnode(AST_PARENTHESES, parser);
		if (parser->status == ERR_ALLOC)
			return(NULL);
		node->left = parse_compoud_cmd(parser);
		if (parser->status == ERR_ALLOC)
			return (node);
		else if (node->left == NULL )
			return (parser->status = MISSING_PARENTHESES,node);
		if (parser->tokens[parser->indx]->type == TOKEN_R_PAREN)
			++parser->indx;
		else
			return (parser->status = MISSING_PARENTHESES, node);
		node->left->root = node;
	}
	else
		node = parse_simple_cmd(parser);
	return (node);
}

t_ast_node	*parse_pipeline(t_parser *parser)
{
	t_ast_node	*left_node;
	t_ast_node	*root;

	if (parser->status != SUCCESS || parser->tokens[parser->indx] == NULL)
		return (NULL);
	root = parse_cmd(parser);
	while (parser->tokens[parser->indx] != NULL &&
	parser->tokens[parser->indx]->type == TOKEN_PIPE && parser->status == SUCCESS)
	{
		left_node = root;
		root = make_astnode(AST_PIPE, parser);
		if (parser->status == ERR_ALLOC)
			return(left_node);
		root->left =left_node;
		root->right = parse_cmd(parser);
		if (root->right == NULL || root->left == NULL)
		{
			if (parser->status == SUCCESS)
				parser->status = INCOMPLETE_PIPE;
			
		}
		if (left_node != NULL)
			root->left->root = root;
		if (root->right != NULL)
			root->right->root = root;
	}
	return(root);
}

t_ast_node *parse_compoud_cmd(t_parser *parser)
{
	t_ast_node *left_node;
	t_ast_node *root;

	if (parser->status != SUCCESS || parser->tokens[parser->indx] == NULL)
		return (NULL);
	root = parse_pipeline(parser);
	while(parser->tokens[parser->indx] != NULL && (parser->tokens[parser->indx]->type == TOKEN_AND_IF 
	|| parser->tokens[parser->indx]->type == TOKEN_OR_IF) && parser->status == SUCCESS)
	{
		left_node = root;
		if ( parser->tokens[parser->indx]->type == TOKEN_AND_IF )
			root = make_astnode(AST_AND, parser);
		else if (parser->tokens[parser->indx]->type == TOKEN_OR_IF)
			root = make_astnode(AST_OR, parser);
		if (parser->status == ERR_ALLOC)
			return(NULL);
		root->left = left_node;
		root->right = parse_pipeline(parser);
		if (parser->status == ERR_ALLOC)
			return (root);
		if (root->left == NULL || root->right == NULL)
		{
			if (parser->status == SUCCESS && root->type == AST_AND)
				parser->status = INCOMPLETE_AND;
			else if (parser->status == SUCCESS && root->type == AST_OR)
				parser->status = INCOMPLETE_OR;
		}
		if (left_node != NULL)
				root->left->root = root;
		if (root->right != NULL)
				root->right->root = root;
	}
	return (root);
}
