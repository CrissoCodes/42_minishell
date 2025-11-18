/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signaling.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:33:56 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/17 18:33:56 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <signal.h>
#include <readline/readline.h>
#include <unistd.h>

void	reset_prompt(int signal)
{
		//rl_on_new_line();
		//rl_redisplay();
		ft_putendl_fd("", STDOUT_FILENO);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
}

void	set_prompt_signals(void)
{
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, reset_prompt);
}

void	set_default_signals(void)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
}
