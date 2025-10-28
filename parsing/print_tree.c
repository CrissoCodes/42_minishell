#include "parsing/ast.h"
#include <unistd.h>
#include <stdio.h>

void padding ( char ch, int n )
{
  int i;

  for ( i = 0; i < n*2; i++ )
    putchar ( ch );
}

void print_tree( t_ast_node *root, int level )
{
  int   i = 0;
  static const char *node_type[] = {
		"CMD",
		"PIPE",
		"&&",
		"||",
		"(subshell)"
  };

  if ( root == NULL ) {
    padding ( '\t', level );
    puts ( "NULL" );
  }
  else {
    print_tree( root->right, level + 1 );
	if(level == 0)
  		puts("root");
	padding('\t', level);
    printf ( "%s\n", node_type[root->type]);
	if (root->type == AST_SIMPLE_CMD)
	{
     padding ( '\t', level );
    while (root->data->arguments[i] != NULL)
    {

		  printf("%s ", root->data->arguments[i]);
      ++i;
    }
    printf("\n");
  }
    print_tree( root->left, level + 1 );
  }
}

// void	destroy_ast(t_ast_node *node)
// {
// 	if (node == NULL)
// 		return;
// 	if (node->type == AST_SIMPLE_CMD)
// 	{
// 		if (node->data != NULL)
// 		{
// 			(t_command *)(node->data)->arguments
// 		}
// 	}
// 	if (node->right != NULL)
// 	{
// 		IF (nod)
// 	}
// }
