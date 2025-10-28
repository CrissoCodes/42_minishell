/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_pipe.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:42:07 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/27 20:42:07 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "ast.h"
#include <unistd.h>

int	do_pipe(t_ast_node *node, t_hashtable env)
{
	int	pipefd[2];
	int	tmp_stdfd;
	int	err;
	int	ret;

	err = 0;
	err = err || pipe(pipefd) == -1;
	tmp_stdfd = dup(STDOUT_FILENO);
	err = err || !tmp_stdfd || (dup2(pipefd[1], STDOUT_FILENO) == -1);
	err || tree_interpreter(node->left, env); // or forcing execute_command
	err = err || (dup2(STDOUT_FILENO, tmp_stdfd) == -1);
	tmp_stdfd = dup(STDIN_FILENO);
	err = err || !tmp_stdfd || (dup2(pipefd[0], STDIN_FILENO) == -1);
	if (err)
		perror("Error creating the pipe"); // & cry
	ret = tree_interpreter(node->right, env); // or forcing execute_command
	err = err || (dup2(STDIN_FILENO, tmp_stdfd) == -1);
	if (err)
		perror("Error creating the pipe"); // & cry
	return (ret);
	// Maybe I should also close stuff
}
