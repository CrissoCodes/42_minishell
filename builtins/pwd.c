/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 20:19:18 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:35:45 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>
#include <stdlib.h>

void	pwd_cmd(void)
{
	char	*wd;

	wd = getcwd(NULL, 0);
	ft_putendl_fd(wd, STDOUT_FILENO);
	free(wd);
}
