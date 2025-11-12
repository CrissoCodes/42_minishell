/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envctl.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 14:23:13 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:23:59 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENVCTL_H
# define ENVCTL_H

# include <stdbool.h>
# include "libft.h"
# include "parsing/ast.h"

typedef struct s_enviroment_variable
{
	char	*name;
	char	*value;
	bool	export_env;
}	t_envvar;

# define HASHSIZE 101
# define EXITSTAT_VAR (HASHSIZE + 1)
# define AST_VAR (HASHSIZE + 2)

typedef t_list	*t_hashtable[HASHSIZE + 2];
// Remember to init pointers to Null

unsigned int	hash(char *s);
void			init_env(t_hashtable env, char **env_import);
void			init_env_with_environ(t_hashtable env);
void			set_env_var(char *name, char *value, bool export_env,
					t_hashtable env);
t_envvar		*lookup_env_var(char *name, t_hashtable env);
char			*lookup_env_var_value(char *name, t_hashtable env);
void			unset_env_var(char *name, t_hashtable env);
void			print_env(t_hashtable env, bool export_only, bool sorted);
char			**export_env(t_hashtable env);
void			clear_env(t_hashtable env);
int				switch_enviroment(t_hashtable env, t_list *loc_env);
int				switch_enviroment_variable(t_hashtable env,
					t_assignment *loc_var);
void			set_exit_status_var(int value, t_hashtable env);
void			store_ast(t_ast_node *root, t_hashtable env);

#endif
