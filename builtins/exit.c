/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 05:49:54 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/12 05:49:54 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl/envctl.h"
#include "libft.h"
#include <stdlib.h>
#include <readline/readline.h>

int	exit_cmd(char **cmd_args, t_hashtable env)
{
	int	exit_status;

	ft_printf("EXIT\n"); // REMOVE
	exit_status = ft_atoi(lookup_env_var_value("?", env));	// I think it is impossible for the str to be null, but if it is it will cause a segfault
	rl_clear_history();
	clear_env(env);
	exit(exit_status);
	return (1);
}
