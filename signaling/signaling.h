/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signaling.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:28:48 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/18 14:37:17 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALING_H
# define SIGNALING_H
# include <signal.h>

typedef enum signal_status
{
	SIG_BASE,
	SIG_SIGINT = SIGINT,
	SIG_SIGQUIT = SIGQUIT
}	t_sigstat;

static int	g_signal = SIG_BASE;

void	set_prompt_signals(void);
void	set_default_signals(void);
void	reset_prompt(int signal);

#endif
