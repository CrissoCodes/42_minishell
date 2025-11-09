/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 19:23:48 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/23 18:42:17 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl/envctl.h"

int	env_cmd(char **cmd_args, t_hashtable env)
{
	print_env(env, true, false);
	return (0);
	// Werror silencers
	cmd_args = cmd_args;
	cmd_args = NULL;
}
