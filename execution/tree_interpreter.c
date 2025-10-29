/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_interpreter.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 19:41:26 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/29 21:52:26 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/ast.h"
#include "envctl/envctl.h"
#include "execution/execution.h"
#include <sys/types.h>
#include <sys/wait.h>

int	tree_interpreter(t_ast_node *node, t_hashtable env)
{
	int	pid;
	int	wstatus;
	//ft_putchar_fd(node->type+'0', 2); // REMOVE
	if (node->type == AST_SIMPLE_CMD)
		return (execute_command(node, env));
	else if (node->type == AST_PIPE)
		return (do_pipe(node, env));
	else if (node->type == AST_AND || node->type == AST_OR)
	{
		pid = tree_interpreter(node->left, env);
		waitpid(pid, &wstatus, 0);
		if ((node->type == AST_AND && !WEXITSTATUS(wstatus))
			|| (node->type == AST_OR && WEXITSTATUS(wstatus)))
			return (tree_interpreter(node->right, env));
	}
	else if (node->type == AST_PARENTHESES)
		return (tree_interpreter(node->left, env));
	else if (node->type == AST_ASSIGNMENT)
	{
		// TODO cambiar a lista de assignments
		set_env_var(((t_assignment *)(node->data))->name,
			((t_assignment *)(node->data))->value, false, env);
		return (0);
	}
	return (1);
}
