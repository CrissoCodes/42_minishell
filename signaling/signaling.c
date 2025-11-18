/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signaling.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:33:56 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/18 20:31:27 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signaling.h"
#include "libft.h"
#include <signal.h>
#include <readline/readline.h>
#include <unistd.h>

t_sigstat	g_sigstat = SIG_BASE;

void	save_signal(int signal)
{
	g_sigstat = signal;
}

void	reset_prompt(int signal)
{
		//g_sigstat = SIG_SIGINT;
		//rl_on_new_line();
		//rl_redisplay();
		//ft_putendl_fd("", STDOUT_FILENO);
		write_to_tty("\n");//("bbb\n"); // coso
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
}

void	cancel_heredoc(int signal)
{
	g_sigstat = SIG_SIGINT;
	write_to_tty("\n");//("ccc\n"); // coso
}

void	set_prompt_signals(void)
{
	//ft_printf("SIG_STATUS: %i\n", g_sigstat);
	g_sigstat = SIG_BASE;
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, reset_prompt);
}

void	set_execution_signals(void)
{
	g_sigstat = SIG_BASE;
	signal(SIGQUIT, save_signal);
	signal(SIGINT, save_signal);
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
