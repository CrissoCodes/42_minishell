/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 19:23:48 by crirodr2          #+#    #+#             */
/*   Updated: 2025/09/25 19:23:49 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

void	print_env(const char **env)
{
	size_t	i;

	i = 0;
	while (env && env[i])
	{
		ft_putendl_fd((char *) env[i], STDOUT_FILENO);
		i++;
	}
}
