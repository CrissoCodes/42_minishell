/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:26:14 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:25:59 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include "libft.h"
#include <stdlib.h>

static void	increase_shlvl(t_hashtable env)
{
	t_envvar	*shlvl;
	char		*curr_lvl;

	shlvl = lookup_env_var("SHLVL", env);
	if (shlvl)
		curr_lvl = ft_itoa(ft_atoi(shlvl->value) + 1);	// can fail
	else
		curr_lvl = ft_itoa(1);							// can fail
	set_env_var("SHLVL", curr_lvl, true, env);
	free(curr_lvl);
}

void	init_env(t_hashtable env, char **env_import)
{
	char	*ptr;
	char	*name;
	char	*value;

	ft_bzero(env, sizeof(t_hashtable));
	while (env_import && *env_import)
	{
		ptr = ft_strchr(*env_import, '=');
		if (ptr) // Is it a MUST?
		{
			name = ft_substr(*env_import, 0, ptr - *env_import);	// can fail
			value = ft_strdup(ptr + 1);								// can fail
			set_env_var(name, value, true, env);
			free(name);
			free(value);
		}
		env_import++;
	}
	set_exit_status_var(0, env);
	increase_shlvl(env);
	unset_env_var("_", env);		// I mustn't import the "_" special variable
}

void	init_env_with_environ(t_hashtable env)
{
	extern char	**environ;

	init_env(env, environ);
}
