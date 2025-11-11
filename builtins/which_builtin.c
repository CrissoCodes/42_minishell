/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   which_builtin.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 18:13:17 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/11 23:09:31 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include "libft.h"
#include <stddef.h>

t_builtin_type	which_builtin(char *cmd)
{
	int			i;
	const char	*builtins[] = {
		"echo",
		"cd",
		"pwd",
		"export",
		"unset",
		"env",
		"exit",
		NULL
	};
	//ft_printf("[%s]\n", cmd);	// REMOVE
	i = 0;
	while (builtins[i])
	{
		if (!ft_strncmp(builtins[i], cmd, ft_strlen(cmd)))
			return (i); // enum builtin_cmd 0 is NOT_BUILTIN
		i++;
	}
	return (NOT_BUILTIN);
}
