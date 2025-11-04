/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_pipe.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:42:07 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/28 19:57:58 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution/execution.h"
#include "parsing/ast.h"
#include <unistd.h>
#include <stdio.h>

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
	if (pipefd[1] != -1)
		close(pipefd[1]);
	ret = err || tree_interpreter(node->left, env); // or forcing execute_command
	err = err || (dup2(tmp_stdfd, STDOUT_FILENO) == -1);
	close(tmp_stdfd);
	tmp_stdfd = dup(STDIN_FILENO);
	err = err || !tmp_stdfd || (dup2(pipefd[0], STDIN_FILENO) == -1);
	if (err)
	{
		perror("Error creating the pipe"); // & cry
		return (-1);
	}
	if (pipefd[0] != -1)
		close(pipefd[0]);
	ret = tree_interpreter(node->right, env); // or forcing execute_command
	err = err || (dup2(tmp_stdfd, STDIN_FILENO) == -1);
	close(tmp_stdfd);
	if (err)
	{
		perror("Error creating the pipe"); // & cry
		return (-1);
	}
	return (ret);
}
