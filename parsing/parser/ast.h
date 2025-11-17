#ifndef	AST_H
# define AST_H

# include <stdbool.h>
# include "libft.h"
# include "tokens.h"
# include "hash.h"
// # define SUCCESS true
// # define FAILED false

typedef enum	e_node_type
{
	AST_SIMPLE_CMD,
	AST_PIPE,
	AST_AND,
	AST_OR,
	AST_PARENTHESES,
	AST_ASSIGNMENT
}	t_node_type;

typedef enum e_ast_exit_status
{
	SUCCESS,
	ERR_ALLOC,
	MISSING_PARENTHESES,
	MISSING_FILE,
	INCOMPLETE_PIPE,
	INCOMPLETE_AND,
	INCOMPLETE_OR,
}	t_ast_exit_status;

// typedef enum	e_redir_type
// {
// 	REDIR_IN,
// 	REDIR_OUT,
// 	APPEND,
// }	t_redir_type;


// Despues de algunas conversasiones con Chatgpt, me dijo que es mejor que todas las redirecciones esten pegadas al comando
// en una lista para luego solo recorrer la lista y aplicar las redirecciones antes de hacer excve al comando
typedef struct	s_command
{
	t_list	*assignments;
	char	**arguments;
	int		n_args;
	t_list	*redirs; // lista de t_redir or t_heredoc
}	t_command;

typedef struct	s_heredoc
{
	char	*delimiter;
	bool	expand_vars;
	int		fd;
	char	*file_name;
	bool	status;
}	t_heredoc;

typedef struct s_redir
{
	t_token_type	type;
	int				fd;// fd para casos como 2> out
	char			*file;
	int				fd_here_doc;// fd del archivo temporal para el here_doc se usa en lugar de file
}	t_redir;

typedef struct s_assignment
{
	char	*name;
	char	*value;
	bool	export_env;
}	t_assignment;

// Como, PIPE, OR y AND, solo necesitan tener a los hijos, no requieren mas datos (data = NULL)
// En el caso de PARENTHESES solo tendria un nodo hijo (right = NULL, data = NULL)
//que seria la raiz de un subarbol que representa la lista

typedef struct s_ast_node
{
	t_node_type			type;
	void				*data;
	struct s_ast_node	*left;
	struct s_ast_node	*right;
	struct s_ast_node	*root;
}	t_ast_node;

typedef struct s_parser
{
	t_token				**tokens;
	t_ast_exit_status	status;
	bool				here_doc;
	int					indx;
}	t_parser;

// A recursive descent parser is a top-down parser that processes input based on a set of recursive functions,
// where each function corresponds to a grammar rule. It parses the input from left to right, constructing a parse tree
// by matching the grammar's production rules.

void	make_ast(t_token **tokens, t_hashtable env);
//t_ast_node	*make_ast(t_token **tokens, env);
//void	parse_handle_error(t_ast_node **ast);
//void	destroy_ast(t_ast_node **ast);
// t_ast_node *parse_simple_cmd( t_parser parser);
// t_ast_node *parse_cmd( t_parser parser);
t_ast_node *parse_compoud_cmd( t_parser *parser);
t_command	*make_command(int n, t_parser *parser);
//t_ast_node *parse_pipeline( t_parser parser);
//t_ast_node *parse_subshell(t_token **tokens, bool *status);
t_ast_node *make_astnode(t_node_type type,  t_parser *parser);
bool is_redir(t_token_type type);
void		add_redir(t_list **redirs,  t_parser *parser);
bool	is_assignment(char	*str);
void	add_assignment(t_list **assignment,  t_parser *parser, bool export);
void		print_tree(t_ast_node *root, int level);
void	destroy_ast(t_ast_node	*root);
bool	search_heredoc(t_ast_node *root, bool status, t_hashtable env);
bool		is_valid_name(char **str);

#endif
