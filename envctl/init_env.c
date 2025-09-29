/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 23:26:14 by crirodr2          #+#    #+#             */
/*   Updated: 2025/09/29 23:26:14 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include "libft.h"
#include <stdlib.h>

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
}
