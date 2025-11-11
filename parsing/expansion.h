#ifndef EXPANSION_H
# define EXPANSION_H

# include "ast.h"
# include "envctl/envctl.h"

typedef struct s_expansion
{
	char	*name;
	char	*value;
	char	*line;
	char	*start_quotes;
	char	*end_quotes;
	bool	in_quotes;
	bool	expand_var;
}	t_expansion;


void	expand_cmd(t_command *cmd, t_hashtable env);
void	del_args(char **args);
void	remove_quotes(char *str, t_expansion *parameters);
void	expand_assignment(t_list *assign, t_hashtable env );
void	is_expandable(char *arg, t_expansion *parameters);

#endif
