#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include "../tokens.h"
#include "../ast.h"
#include "../libft/libft.h"
#include "../minishell.h"
#include "../envctl/envctl.h"

// White spaces
// ls    -l      /tmp
// echo  "  spaced words  "
// echo a    b   c

void white_spaces()
{
    char    *line_1 = "ls  -l      /tmp";
    char    *line_2 = "echo \"  spaced words    \"";
    char    *line_3 = "echo a    b     c";
    t_token **tokens;
  //  t_ast_node  *root;
    
    tokens = tokenize_line(line_1);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);

    tokens = tokenize_line(line_2);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);
    
    tokens = tokenize_line(line_3);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);
    
}

// Quotes
// echo "This is 'inside single quotes'"
// echo 'This is "inside double quotes"'
// echo "Mixing 'quotes' and more"
// echo 'Mixing "quotes" and more'

void quotes()
{
    char    *line_1 = "echo \"This is \'inside single quotes\'\"";
    char    *line_2 = "echo \'This is \"inside double quotes\"\'";
    char    *line_3 = "echo \"Mixing \'quotes\' and more\"";
    char    *line_4 = "echo \'Mixing \"quotes\" and more\'";
    t_token **tokens;

    tokens = tokenize_line(line_1);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);

    tokens = tokenize_line(line_2);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);
    
    tokens = tokenize_line(line_3);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);

    tokens = tokenize_line(line_4);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);
}

// Redirections
// cat < infile > outfile
// echo hello >> logfile
// 2> errors.log
// 123> prueba.txt

void redirecitions()
{
    char    *line_1 = "cat < infile > outfile";
    char    *line_2 = "echo hello >> logfile";
    char    *line_3 = "2> errors.log";
    char    *line_4 = "123>> prueba.txt";
    t_token **tokens;

    tokens = tokenize_line(line_1);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);

    tokens = tokenize_line(line_2);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);
    
    tokens = tokenize_line(line_3);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);

    tokens = tokenize_line(line_4);
    print_tokens(tokens);
    lexer_destroy_tokens(tokens);
}

// Pipes
// ls -l | grep txt
// ls | grep foo && echo found || echo not found
void compound_command()
{
    //char        *line= "ls -l | grep uu || echo no";//funcion
    // char        *line = "ls -l";
    //  char        *line ="ls -l | grep uu && echo line && echo found || echo no";// funciona
    // char        *line= "ls -l | grep tests && echo line && echo found";//funciona
//    char    *line = "echo hello";//funciona

//   char    *line = "echo hola > errors.log"; //falla se queda como esperando

    // char        *line = "ls -l | grep tests | wc -l";//falla se queda como esperando
   char    *line = "echo cmd1 && echo cmd2 | echo cmd3";// funciona

    t_token **tokens = NULL;
    t_ast_node  *root = NULL;
    // t_hashtable env;

    tokens = tokenize_line(line);
    print_tokens(tokens);
    root = make_ast(tokens);

    // init_env_with_environ(env);
  
    print_tree(root, 0);
    // tree_interpreter(root, env);
    destroy_ast(root);



    // tokens = tokenize_line(line_2);
    // print_tokens(tokens);
    // lexer_destroy_tokens(tokens);
    
    // tokens = tokenize_line(line_3);
    // print_tokens(tokens);
    // lexer_destroy_tokens(tokens);

    // tokens = tokenize_line(line_4);
    // print_tokens(tokens);
    // lexer_destroy_tokens(tokens);
}

// Subshell
// (echo one && echo two) | grep two
// (true && (false || echo "inside subshell"))
void    variables()
{
    //char    *line = "";
//    char    *line = "VAR=valor echo $SHELL && echo $HOME";
    char    *line = "echo hola >$SHELL";
    //char        *line = "echo hola$HHHH";
    t_token **tokens = NULL;
    t_ast_node  *root = NULL;
    // t_command   *cmd_rght;
    t_command *cmd_lft;
     t_hashtable env;

    tokens = tokenize_line(line);
    print_tokens(tokens);
    
    root = make_ast(tokens);
    
//    cmd_rght = (t_command *)root->right->data;
   cmd_lft = (t_command *)root->data;

     init_env_with_environ(env);
    expand_variable(cmd_lft, env);
    // expand_variable(cmd_rght, env);

//     print_tokens(tokens);
    print_tree(root, 0);
//    tree_interpreter(root, env);

    destroy_ast(root);   
}

int	main(void)
{
    // white_spaces();
    // quotes();
    // redirecitions();
    compound_command();
    //variables();
}