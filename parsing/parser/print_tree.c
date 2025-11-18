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
      if (((t_command *)root->data)->arguments != NULL)
      {
        while (((t_command *)root->data)->arguments[i] != NULL)
        {

          ft_printf("%s ", ((t_command *)root->data)->arguments[i]);
          ++i;
        }
        ft_printf("\n\n\n");
        // ft_printf("file %s",((t_redir *)((t_list *)root->data)->content)->file);

      }
      ft_printf("\n");
    }
    print_tree( root->left, level + 1 );
  }
}



