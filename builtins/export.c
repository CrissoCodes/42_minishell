/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 20:37:06 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 21:03:56 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
Use:
	NAME=VALUE : set_env_var(NAME, VALUE, Null, env)
	export NAME=VALUE : set_env_var(NAME, VALUE, True, env)
	export NAME : set_env_var(NAME, Null, True, env)
*/

#include "envctl/envctl.h"
#include <stdbool.h>

void	export_cmd(char *argument, t_hashtable env)
{
	set_env_var(var_name, var_value, true, env);
}
