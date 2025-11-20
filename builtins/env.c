/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 19:23:48 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/20 14:02:17 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include "envctl.h"

int	env_cmd(char **cmd_args, t_hashtable env)
{
	print_env(env, false);
	return (0);
	do_nothing_builtins(cmd_args, env);
}
