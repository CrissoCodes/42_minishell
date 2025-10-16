/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 20:45:00 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:35:01 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>
#include <stdio.h>

int	cd_cmd(char *path)
{
	int	ret;

	ret = chdir(path);
	if (ret)
	{
		perror("cd_cmd");
	}
	return (ret);
}
