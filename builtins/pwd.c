/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 20:19:18 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:35:45 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl/envctl.h"
#include "libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int	pwd_cmd(char **cmd_args, t_hashtable env)
{
	char	*wd;

	wd = getcwd(NULL, 0);
	if (!wd)
	{
		perror("builtin: pwd");
		return (1);
	}
	ft_putendl_fd(wd, STDOUT_FILENO);
	free(wd);
	return (0);
	// Werror silencers
	cmd_args = cmd_args;
	cmd_args = NULL;
	env = env;
	env = NULL;
}
