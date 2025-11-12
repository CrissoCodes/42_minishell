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

#include "../parsing/tokens.h"
#include "../parsing/ast.h"
#include "../libft/libft.h"
#include "../execution/execution.h"
#include "../execution/utils/utils.h"
#include "../envctl/envctl.h"
#include "libft.h"
#include <stdlib.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/wait.h>

char	*rl_gets(void)
{
	static char *line_read = (char *) NULL;

	if (line_read)
	{
		free(line_read);
		line_read = (char *) NULL;
	}
	line_read = readline("\n> ");
	if (line_read && *line_read)
		add_history(line_read);
	return (line_read);
}

int	main(void)
{
	t_hashtable	env;
	char		*input;
	t_token		**tokens;
	t_ast_node	*root;

	init_env_with_environ(env);
	while (1)
	{
		input = rl_gets();
		if (!ft_strncmp("exit", input, 5))
		{
			free(input);
			break ;
		}
		/*if (!input)
			ft_printf("[%s]\n", "(null)");
		else if (!input[0])
			ft_printf("[%s]\n", "(nill)");
		else
			ft_printf("[%s]\n", input);*/
		tokens = tokenize_line(input);
		//print_tokens(tokens);				// REMOVE
		root = make_ast(tokens);
		store_ast(root, env);
		//print_tree(root, 0);				// REMOVE
		tree_interpreter(root, env);
		//destroy_ast(root);
		store_ast(NULL, env);
		while (wait(NULL) != -1)
			continue ;
	}
	rl_clear_history();
	clear_env(env);
	return(EXIT_SUCCESS);
}
