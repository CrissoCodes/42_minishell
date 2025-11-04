/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 16:27:18 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/03 16:27:18 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl/envctl.h"
#include "utils/utils.h"
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

static char	*path_join(char *root, char *branch)
{
	char	*path;
	size_t	len_root;
	size_t	len_branch;

	len_root = ft_strlen(root);
	len_branch = ft_strlen(branch);
	if (len_root == 0)
		path = ft_strdup(branch);
	else
		path = ft_calloc(len_root + len_branch + 2, sizeof(char));
	if (!path)
		return (perror("Error allocating memory"), NULL);
	if (len_root == 0)
		return (path);
	ft_strlcpy(path, root, len_root + 1);
	path[len_root] = '/';
	ft_strlcat(path, branch, len_branch + len_root + 2);
	return (path);
}

char	*find_path(char *file_name, int mode, t_hashtable env)
{
	char	**path;
	char	*file_path;
	size_t	tmp;

	if (file_name[0] == '/' || file_name[0] == '.')
	{
		file_path = ft_strdup(file_name);
		if (!file_path)
			perror("Error allocating memory");
		return (file_path);
	}
	file_path = NULL;
	path = strict_split(lookup_env_var_value("PATH", env), ':');
	tmp = 0;
	while (path && path[tmp])
	{
		file_path = path_join(path[tmp], file_name);
		if (!access(file_path, mode))
			break ;
		free(file_path);
		file_path = NULL;
		tmp++;
	}
	free_arr(&path);
	return (file_path);
}
