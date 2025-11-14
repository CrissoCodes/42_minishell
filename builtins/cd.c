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

// Std behavior: cd <no arg> = cd $HOME. Doesn't seem necessary to implement per subject spacifications
int	cd_cmd(char **cmd_args, t_hashtable env)
{
	int		ret;
	char	*path;
	int		n_args;
	char	*pwd;

	n_args = 0;
	while (cmd_args[n_args] != NULL)
		n_args++;
	if (n_args != 2)
	{
		if (n_args > 2)
			ft_putendl_fd("builtins: cd: too many arguments", STDERR_FILENO);
		if (n_args < 2)
			ft_putendl_fd("builtins: cd: missing argument", STDERR_FILENO);
		return (1);
	}
	pwd = getcwd(NULL, 0);
	path = cmd_args[1];
	ret = chdir(path);
	if (ret)
	{
		perror("builtins: cd");
		free(pwd);
		return (1);
	}
	set_env_var("OLDPWD", pwd, true, env);
	free(pwd);
	pwd =  getcwd(NULL, 0);
	set_env_var("PWD", pwd, true, env);
	free(pwd);
	return (0);
	// Werror silencers
	env = env;
	env = NULL;
}
