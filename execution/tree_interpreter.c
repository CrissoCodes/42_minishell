/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_interpreter.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 19:41:26 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/02 19:52:06 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/ast.h"
#include "envctl/envctl.h"
#include "execution/execution.h"
#include <sys/types.h>
#include <sys/wait.h>

static void	set_assignations(t_list *assig, t_hashtable env)
{
	while (assig)
	{
		set_env_var(
			((t_assignment *)(assig->content))->name,
			((t_assignment *)(assig->content))->value,
			false,				// force false export? or use what is given?
			env);
		assig = assig->next;
	}
}

int	tree_interpreter(t_ast_node *node, t_hashtable env)
{
	int	pid;
	int	wstatus;

	if (node->type == AST_SIMPLE_CMD)
		return (execute_command(node, env));					// returning a pid
	else if (node->type == AST_PIPE)
		return (do_pipe(node, env));							// returning a pid
	else if (node->type == AST_AND || node->type == AST_OR)
	{
		pid = tree_interpreter(node->left, env);				// Careful! Handle error returns
		waitpid(pid, &wstatus, 0);
		if ((node->type == AST_AND && !WEXITSTATUS(wstatus))
			|| (node->type == AST_OR && WEXITSTATUS(wstatus)))
			return (tree_interpreter(node->right, env));		// returning cascade
	}
	else if (node->type == AST_PARENTHESES)
		return (tree_interpreter(node->left, env));				// returning cascade
	else if (node->type == AST_ASSIGNMENT)
	{
		if (!(node->root && node->root->type == AST_PIPE))
			set_assignations((t_list *)(node->data), env);
		return (0);												// returning a status code
	}
	return (1);													// returning a status code
}
