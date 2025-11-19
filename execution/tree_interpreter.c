/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_interpreter.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 19:41:26 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/19 17:37:52 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"
#include "expansion.h"
#include "envctl.h"
#include "execution.h"
#include "signaling.h"

int	tree_interpreter(t_ast_node *node, t_hashtable env)
{
	int	exit_status;

	if (!node)
		return (0);
	if (g_sigstat == SIG_SIGINT)
		return (128 + SIG_SIGINT);
	if (node->type == AST_SIMPLE_CMD)
		return (execute_command(node, env));
	else if (node->type == AST_PIPE)
		return (do_pipe(node, env));
	else if (node->type == AST_AND || node->type == AST_OR)
	{
		exit_status = tree_interpreter(node->left, env);
		if ((node->type == AST_AND && !exit_status)
			|| (node->type == AST_OR && exit_status))
			return (tree_interpreter(node->right, env));
		else
			return (exit_status);
	}
	else if (node->type == AST_PARENTHESES)
		return (tree_interpreter(node->left, env));
	else if (node->type == AST_ASSIGNMENT)
	{
		expand_assignment((t_list *)(node->data), env);
		lock_tmp_vars(env);
		set_exit_status_var(0, env);
		return (0);
	}
	return (1);
}
