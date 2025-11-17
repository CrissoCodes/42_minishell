/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 21:09:57 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/11 23:20:52 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokens.h"
// #include "../parsing/ast.h"
#include "libft.h"
// #include "../execution/execution.h"
// #include "../execution/utils/utils.h"
#include "envctl.h"
#include "hash.h"
#include <stdlib.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/wait.h>
#include <signal.h>

/*static void	sigint_handler(int signal)
{
		//rl_on_new_line();
		//rl_redisplay();
		ft_putendl_fd("", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
}*/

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
	// t_token		**tokens;
	// t_ast_node	*root;

//	signal(SIGQUIT, SIG_IGN);
//	signal(SIGINT, sigint_handler);
	init_env_with_environ(env);
	while (1)
	{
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
		//free(input);
		//print_tokens(tokens);				// REMOVE
		//root = make_ast(tokens);
		// store_ast(root, env);
		// //print_tree(root, 0);				// REMOVE
		// tree_interpreter(root, env);
		// //destroy_ast(root);
		// store_ast(NULL, env);
		while (wait(NULL) != -1)
			continue ;
	}
	clear_env(env);
	rl_clear_history();
	return (EXIT_SUCCESS);
}
