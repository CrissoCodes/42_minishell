/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 21:09:57 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/18 21:17:24 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokens.h"
// #include "../parsing/ast.h"
#include "libft.h"
#include "execution.h"
// #include "../execution/utils/utils.h"
#include "envctl.h"
#include "hash.h"
#include "signaling.h"
#include <stdlib.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/wait.h>
#include <signal.h>

static char	*rl_gets(void)
{
	char	*line_read;

	line_read = readline("$ ");
	//line_read = readline("");
	if (line_read && *line_read)
		add_history(line_read);
	return (line_read);
}

int	main(void)
{
	t_hashtable	env;
	char		*input;

	init_env_with_environ(env);
	while (1)
	{
		//write_to_tty("new prompt\n");	// REMOVE
		set_prompt_signals();
		input = rl_gets();
		/*if (!input)
			ft_printf("INPUT: [%s]\n", "(null)");
		else if (!input[0])
			ft_printf("INPUT: [%s]\n", "(nill)");
		else
			ft_printf("INPUT: [%s]\n", input);*/
		if (!input)
			break ;
		tokenize_line(input, env);
		while (wait(NULL) != -1)
			continue ;
		//ft_printf("[%i]\n", g_sigstat);
		if (g_sigstat == SIG_SIGINT) // || SIGQUIT?
			write_to_tty("\n"); //COso);
	}
	clear_env(env);
	rl_clear_history();
	return (EXIT_SUCCESS);
}
