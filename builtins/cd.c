/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 20:45:00 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:35:01 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl/envctl.h"
#include "libft.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

static int	count_args(char **cmd_args)
{
	int	n_args;

	n_args = 0;
	while (cmd_args[n_args] != NULL)
		n_args++;
	return (n_args);
}

// Std behavior: cd <no arg> = cd $HOME. Doesn't seem necessary to implement per subject spacifications
int	cd_cmd(char **cmd_args, t_hashtable env)
{
	int		ret;
	char	*path;
	int		n_args;
	char	*pwd;

	n_args = count_args(cmd_args);
	if (n_args > 2)
		return (ft_putendl_fd("builtins: cd: too many arguments",
			STDERR_FILENO), 1);
	if (n_args < 2)
		path = lookup_env_var_value("HOME", env);
	else
		path = cmd_args[1];
	if (!path)
		return (ft_putendl_fd("builtins: cd: HOME not set", STDERR_FILENO), 1);
	pwd = getcwd(NULL, 0);
	if (chdir(path))
		return (perror("builtins: cd"), free(pwd), 1);
	set_env_var("OLDPWD", pwd, true, env);
	free(pwd);
	pwd =  getcwd(NULL, 0);
	set_env_var("PWD", pwd, true, env);
	free(pwd);
	return (0);
}
