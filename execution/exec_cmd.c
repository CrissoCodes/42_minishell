/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 18:37:04 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/02 19:47:52 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "builtins/builtins.h"
#include "parsing/ast.h"
#include "envctl/envctl.h"
#include "utils/utils.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

static void	set_assignations(t_list *assig, t_hashtable env)
{
	while (assig)
	{
		set_env_var(
			((t_assignment *)(assig->content))->name,
			((t_assignment *)(assig->content))->value,
			true,
			env);
		assig = assig->next;
	}
}

static int	exec_wrap(char **cmd_args, t_hashtable env)
{
	char	*cmd_path;
	char	**env_arr;

	cmd_path = find_path(cmd_args[0], X_OK, env);
	if (!cmd_path)
	{
		ft_putstr_fd("Error: command not found: ", 2);
		ft_putendl_fd((cmd_args)[0], 2);
		return (127);
	}
	env_arr = export_env(env);
	execve(cmd_path, cmd_args, env_arr);
	perror("Error executing the command");
	free_arr(&env_arr);
	free(cmd_path);
	return (-1);
}

// TODO integrate builtins
// TODO Expandir las variables
int	execute_command(t_ast_node *cmd_node, t_hashtable env)
{
	t_command	*cmd_info;
	pid_t		cpid;
	int			exit_status;
	int			wstatus;
	int			stdio_bckup[2];

	cmd_info = (t_command *)(cmd_node->data);
	set_redirections(cmd_info->redirs, stdio_bckup);
	if (cmd_info->arguments == NULL)
		exit_status = 0;
	else if (which_builtin((cmd_info->arguments)[0]) != NOT_BUILTIN)
		exit_status = exec_builtin(cmd_info->arguments, env);	// Builtins musnt be before a fork, but must be after redirections and assignation T.T
	else
	{
		cpid = fork();
		if (cpid == -1)
			return (perror("Error forking"), -1);
		if (cpid == 0)
		{
			set_assignations(cmd_info->assignments, env);
			exit_status = exec_wrap(cmd_info->arguments, env);
			// Clean up EVERYTHING, full on exit command : the env, the tree, any allocation when interpreting the tree, the history, the prompt (maybe I can isolate part of it forking and premptively clearing everything unecessary, but then how do I handle upstream changes to the enviroment?)
			destroy_ast(cmd_node);
			clear_env(env);
			exit(exit_status);
		}
		waitpid(cpid, &wstatus, 0);
		exit_status = WEXITSTATUS(wstatus);
	}
	undo_redirections(stdio_bckup);
	return (exit_status);
}
