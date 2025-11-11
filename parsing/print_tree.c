#include "ast.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void padding ( char ch, int n )
{
  int i;

  for ( i = 0; i < n*2; i++ )
    ft_printf ("%c", ch );
}

void print_tree( t_ast_node *root, int level )
{
  int   i = 0;
  static const char *node_type[] = {
    "CMD",
    "PIPE",
    "&&",
    "||",
    "()",
    "ASSIGNMENT"
  };

  if ( root == NULL )
  {
    padding ( '\t', level );
    ft_printf ( "NULL\n" );
  }
  else
  {
    print_tree( root->right, level + 1 );
    if(level == 0)
      ft_printf("root\n");
    padding('\t', level);
    ft_printf ( "%s\n", node_type[root->type]);
    if (root->type == AST_ASSIGNMENT)
    {
      ft_printf("Name = %s Value = %s", ((t_assignment *)((t_list *)root->data)->content)->name, ((t_assignment *)((t_list *)root->data)->content)->value);
    }
    else if (root->type == AST_SIMPLE_CMD)
    {
      padding ( '\t', level );

      while (((t_command *)root->data)->arguments[i] != NULL)
      {

        ft_printf("%s ", ((t_command *)root->data)->arguments[i]);
        ++i;
      }
      ft_printf("\n");
    }
    print_tree( root->left, level + 1 );
  }
}
t_ast_node  *search_root(t_ast_node *node)
{
  while (node->root != NULL)
    node = node->root;
  return (node);
}

void del_reddir(void *ptr)
{
  t_redir *redir;

  redir = (t_redir *)ptr;
  free(redir->file);
  free(redir);
}

void del_assingment(void *ptr)
{
  t_assignment  *assignment;

  assignment = (t_assignment *)ptr;
  free(assignment->name);
  free(assignment->value);
  free(assignment);
}
void del_args(char  **args)
{
  int i;

  i = 0;
  while(args[i] != NULL)
  {
    free(args[i]);
    ++i;
  }
  free(args);
}

void	destroy_node(t_ast_node *node)
{
  if (node == NULL)
    return;
  if (node->left != NULL)
    destroy_node(node->left);
  if (node->right != NULL)
    destroy_node(node->right);
  if (node->type == AST_SIMPLE_CMD)
  {
    if (((t_command *)node->data)->assignments != NULL)
      ft_lstclear(&(((t_command *)node->data)->assignments), del_assingment);
    if(((t_command *)node->data)->arguments != NULL)
      del_args(((t_command *)node->data)->arguments);
    if (((t_command *)node->data)->redirs != NULL)
      ft_lstclear(&(((t_command *)node->data)->redirs), del_reddir);
    free(node->data);
  }
  if (node->type == AST_ASSIGNMENT)
  {
    if (((t_list *)node->data) != NULL)
      ft_lstclear((t_list **)&node->data, del_assingment);
  }
  free(node);
}

void destroy_ast(t_ast_node *node)
{
  if (!node)
    return ;
  if (node->root != NULL)
    node = search_root(node);
  destroy_node(node);
}
