#ifndef HASH_H
# define HASH_H

# define HASHSIZE 101
# define TMP_VAR (HASHSIZE)
# define EXITSTAT_VAR (HASHSIZE + 1)
# define AST_VAR (HASHSIZE + 2)

# include "libft.h"

typedef t_list	*t_hashtable[HASHSIZE + 3];

#endif