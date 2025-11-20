/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_signals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:55:45 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/20 15:02:22 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signaling.h"
#include <signal.h>

void	cancel_heredoc(int signal)
{
	if (signal == SIG_SIGINT)
		g_sigstat = SIG_SIGINT;
	write_to_tty("\n");
}

void	set_heredoc_signals(void)
{
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, cancel_heredoc);
}
