/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 19:23:48 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:33:55 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "envctl/envctl.h"
#include <unistd.h>

void	env_cmd(const char **env)
{
	size_t	i;

	i = 0;
	while (env && env[i])
	{
		ft_putendl_fd((char *) env[i], STDOUT_FILENO);
		i++;
	}
}
