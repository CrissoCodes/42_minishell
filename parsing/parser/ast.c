#include "ast.h"
#include "tokens.h"
#include "execution.h"
#include "libft.h"
#include "utilities_parser.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

t_ast_node  *search_root(t_ast_node *node)
{
  while (node->root != NULL)
    node = node->root;
  return (node);
}

void destroy_ast(t_ast_node *node)
{
	if(node == NULL)
		return;
	if (node->root != NULL)
		node = search_root(node);
	destroy_node(node);
}

void	ast_handle_error(t_ast_node *node, t_parser *parser)
{
	if (node != NULL)
		node = search_root(node);
	destroy_ast(node);
	if (parser->status == ERR_ALLOC)
	 	perror ("Error allocating memory");
	if (parser->status == MISSING_FILE)//$?=2:command not found
		ft_putendl_fd ("minishell: syntax error near unexpected token redr", 2);
	else if (parser->status == INCOMPLETE_PIPE)
		ft_putendl_fd ("minishell: syntax error near unxpected token |", 2);
	else if (parser->status == INCOMPLETE_AND)
		ft_putendl_fd ("minishell: syntax error near unexpected token &&", 2);
	else if (parser->status == INCOMPLETE_OR)
		ft_putendl_fd ("minishell: syntax error near unxpected token ||'", 2);

}


void	make_ast(t_token **tokens, t_hashtable env)
{
	t_ast_node *root;
	t_parser	parser;

	parser = (t_parser){};
	parser.tokens = tokens;
	root = parse_compoud_cmd(&parser);
	lexer_destroy_tokens(tokens);
	if (parser.status != SUCCESS)
	{
		ast_handle_error(root, &parser);
		return;
	}
	else if (parser.here_doc == true)
	{
		if (search_heredoc(root, true, env) == false)
		{
			destroy_ast(root);
			return ;
		}
	}
	// store_ast(root, env);
	//print_tree(root,0);
	tree_interpreter(root, env);// que regresa tree_interpreter si falla y
								//ya destruyo el arbol
	destroy_ast(root);
	// store_ast(NULL, env);
}
