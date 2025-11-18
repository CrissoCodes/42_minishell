/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signaling.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:33:56 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/18 14:37:39 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signaling.h"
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

void	cancel_heredoc(int signal)
{
	g_signal = SIG_SIGINT;
}

void	set_prompt_signals(void)
{
	ft_printf("SIG_STATUS: %i\n", g_signal);
	g_signal = SIG_BASE;
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, reset_prompt);
}

void	set_default_signals(void)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
}

void	set_heredoc_signals(void)
{
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, cancel_heredoc);
}
