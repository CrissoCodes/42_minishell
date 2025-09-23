/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 19:23:39 by crirodr2          #+#    #+#             */
/*   Updated: 2025/09/25 19:23:41 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

void	echo(char *s, int flagN)
{
	ft_putstr_fd(s, STDOUT_FILENO);
	if (!flagN)
		ft_putchar_fd('\n', STDOUT_FILENO);
}
