/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:05:52 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/26 21:19:29 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include <unistd.h>
#include <stdlib.h>

static size_t	size_arr(char **arr)
{
	size_t	i;

	i = 0;
	while (arr[i])
		i++;
	return (i);
}

static void	sort_env_arr(char ***env_arr)
{
	size_t	i;
	size_t	j;
	size_t	n;
	char	*tmp;

	n = size_arr(*env_arr);
	i = 0;
	while (i < n - 1)
	{
		j = 0;
		while (j < n - i - 1)
		{
			if (ft_strncmp((*env_arr)[j], (*env_arr)[j + 1], -1) > 0)
			{
				tmp = (*env_arr)[j];
				(*env_arr)[j] = (*env_arr)[j + 1];
				(*env_arr)[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

void	print_env(t_hashtable env, bool sorted)
{
	char	**env_arr;
	size_t	i;

	env_arr = export_env(env);
	if (sorted)
		sort_env_arr(&env_arr);
	i = 0;
	while (env_arr[i] != NULL)
	{
		ft_putendl_fd(env_arr[i], STDOUT_FILENO);
		free(env_arr[i]);
		i++;
	}
	free(env_arr);
}
