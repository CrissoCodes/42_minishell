/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:26:14 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/19 20:41:09 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include "libft.h"
#include <stdlib.h>
#include <unistd.h>

static int	increase_shlvl(t_hashtable env)
{
	t_envvar	*shlvl;
	char		*curr_lvl;
	int			err;

	err = 0;
	shlvl = lookup_env_var("SHLVL", env);
	if (shlvl && shlvl->value)
		curr_lvl = ft_itoa(ft_atoi(shlvl->value) + 1);	// can fail
	else
		curr_lvl = ft_itoa(1);							// can fail
	if (!curr_lvl)
		err = 1;
	err = err || set_env_var("SHLVL", curr_lvl, true, env);
	free(curr_lvl);
	return (err);
}

int	init_env(t_hashtable env, char **env_import)
{
	char	*ptr;
	char	*name;
	char	*value;
	int		err;

	err = 0;
	ft_bzero(env, sizeof(t_hashtable));
	while (env_import && *env_import && !err)
	{
		ptr = ft_strchr(*env_import, '=');
		if (ptr)
		{
			name = ft_substr(*env_import, 0, ptr - *env_import);	// can fail
			value = ft_strdup(ptr + 1);								// can fail
			if (!name || !value)
			{
				perror();
				free(name);
				free(value);
				err = 1;
				return (1);
			}
			set_env_var(name, value, true, env);
			free(name);
			free(value);
		}
		else
			return (2);
		env_import++;
	}
	err = err || set_exit_status_var(0, env);
	err = err || increase_shlvl(env);
	unset_env_var("_", env);
	return (err);
}

void	init_env_with_environ(t_hashtable env)
{
	extern char	**environ;

	init_env(env, environ);
}
