#ifndef HERE_DOC_H
# define HERE_DOC_H

# include "hash.h"
# include <stdbool.h>

# define  VALID_NAME "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"

typedef struct	s_heredoc
{
	char	*delimiter;
	bool	expand_vars;
	int		fd;
	char	*file_name;
	bool	status;
}	t_heredoc;

bool	substitute_var_here_doc(char	**line, t_hashtable env);


#endif