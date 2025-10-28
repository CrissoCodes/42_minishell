/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 19:23:39 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:35:15 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>
#include <stdbool.h>

void	echo_cmd(char *s, bool flagN)
{
	ft_putstr_fd(s, STDOUT_FILENO);
	if (!flagN)
		ft_putchar_fd('\n', STDOUT_FILENO);
}
