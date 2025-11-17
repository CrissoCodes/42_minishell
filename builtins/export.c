/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 20:37:06 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/09 20:14:27 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

/*
*	@param <argument> Either a NULL pointer or a "NAME" or "NAME=VALUE" string
*/
static bool	is_valid(char *str)
{
	if (ft_isalpha(*str) == 0 && *str != '_')
		return(false);
	++str;
	while (*str)
	{
		if (*str == '=')
			return (true);
		else if (ft_isalnum(*str) == 0 && *str != '_')
			return (false);
		++str;
	}
	return (true);
}

int	export_cmd(char **cmd_args, t_hashtable env)
{
	char	*ptr;
	char	*name;
	char	*value;
	int		err;

	err = 0;
	if (!*(++cmd_args))
		return (print_env(env, true), 0);
	while (*cmd_args) // Check that the assignment is valid, parsing has some code I can bring here
	{
		if (!is_valid(*cmd_args))
		{
			ft_putendl_fd(
				"builtins: export: not a valid identifier", STDERR_FILENO);
			err = 1;
		}
		else
		{
			ptr = ft_strchr(*cmd_args, '=');
			if (ptr)
			{
				name = ft_substr(*cmd_args, 0, ptr - *cmd_args);		// can fail
				value = ft_strdup(ptr + 1);							// can fail
			}
			else
			{
				name = ft_strdup(*cmd_args);							// can fail
				value = NULL;
			}
			set_env_var(name, value, true, env);
			free(name);
			free(value);
		}
		cmd_args++;
	}
	return (err);
}
