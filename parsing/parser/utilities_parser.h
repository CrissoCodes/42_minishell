#ifndef UTILITIES_PARSER_H
# define UTILITIES_PARSER_H

#include "ast.h"

void del_assingment(void *ptr);
void del_reddir(void *ptr);
void del_args(char  **args);
void destroy_node(t_ast_node *node);
int	count_args(t_token **tokens, int indx);
bool	search_heredoc(t_ast_node *root, bool status, t_hashtable env);

#endif