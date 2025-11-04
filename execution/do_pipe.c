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
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

//*
static void	close_pipe(int pipefd[2])
{
	if (pipefd[0] != -1)
		close(pipefd[0]);
	if (pipefd[1] != -1)
		close(pipefd[1]);
}

int	do_pipe(t_ast_node *node, t_hashtable env)
{
	int	pipefd[2];
	int	err;
	pid_t	pipe_pid;
	pid_t	subp_pid;
	int		wstatus;

	if (pipe(pipefd) == -1)
		return (perror("Error creating the pipe"), -1);

	pipe_pid = fork();
	if (pipe_pid == -1)
	{
		perror("Error forking");
		close_pipe(pipefd);
		return (-1);
	}
	if (pipe_pid == 0)
	{
		dup2(pipefd[1], STDOUT_FILENO);
		close_pipe(pipefd);
		subp_pid = tree_interpreter(node->left, env);
		// Clean up EVERYTHING, full on exit command : the env, the tree, any allocation when interpreting the tree, the history, the prompt (maybe I can isolate part of it forking and premptively clearing everything unecessary, but then how do I handle upstream changes to the enviroment?)
		destroy_ast(node);
		clear_env(env);
		waitpid(subp_pid, &wstatus, 0);
		exit(WEXITSTATUS(wstatus));
	}

	pipe_pid = fork();
	if (pipe_pid == -1)
	{
		perror("Error forking");
		close_pipe(pipefd);
		return (-1);
	}
	if (pipe_pid == 0)
	{
		dup2(pipefd[0], STDIN_FILENO);
		close_pipe(pipefd);
		subp_pid = tree_interpreter(node->right, env);
		// Clean up EVERYTHING, full on exit command : the env, the tree, any allocation when interpreting the tree, the history, the prompt (maybe I can isolate part of it forking and premptively clearing everything unecessary, but then how do I handle upstream changes to the enviroment?)
		destroy_ast(node);
		clear_env(env);
		waitpid(subp_pid, &wstatus, 0);
		exit(WEXITSTATUS(wstatus));
	}

	close_pipe(pipefd);
	return (pipe_pid);
}
/*/

/*
int	do_pipe(t_ast_node *node, t_hashtable env)
{
	int	pipefd[2];
	int	tmp_stdfd;
	int	err;
	int	ret;

	err = 0;
	err = err || pipe(pipefd) == -1;

	// Set left
	tmp_stdfd = dup(STDOUT_FILENO);
	err = err || !tmp_stdfd || (dup2(pipefd[1], STDOUT_FILENO) == -1);
	if (pipefd[1] != -1)
		close(pipefd[1]);
	ret = err || tree_interpreter(node->left, env);
	// Clean left
	err = err || (dup2(tmp_stdfd, STDOUT_FILENO) == -1);
	close(tmp_stdfd);

	// Set right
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
	// Clean right
	err = err || (dup2(tmp_stdfd, STDIN_FILENO) == -1);
	close(tmp_stdfd);

	if (err)
	{
		perror("Error creating the pipe"); // & cry
		return (-1);
	}
	return (ret);
}
/*/
