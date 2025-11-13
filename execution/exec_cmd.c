/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 18:37:04 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/11 23:19:17 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "builtins/builtins.h"
#include "parsing/ast.h"
#include "parsing/expansion.h"
#include "envctl/envctl.h"
#include "utils/utils.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <readline/readline.h>

static void	exec_wrap(t_command *cmd_info, t_hashtable env)
{
	char	*cmd_path;
	char	**env_arr;
	int		exit_status;

	cmd_path = find_path((cmd_info->arguments)[0], X_OK, env);
	if (!cmd_path)
	{
		ft_putstr_fd((cmd_info->arguments)[0], 2);
		ft_putendl_fd(": command not found", 2);
		exit_status = 127;		// If cmd_name found but not executable exit status shall be 126
	}
	else
	{
		env_arr = export_env(env);
		execve(cmd_path, cmd_info->arguments, env_arr);
		perror("Error executing the command");
		free_arr(&env_arr);
		free(cmd_path);
		exit_status = 1;
	}
	clear_env(env);
	rl_clear_history();
	exit(exit_status);
}

int	execute_command(t_ast_node *cmd_node, t_hashtable env)
{
	t_command	*cmd_info;
	pid_t		cpid;
	int			exit_status;
	int			wstatus;
	int			stdio_bckup[2];

	cmd_info = (t_command *)(cmd_node->data);
	expand_cmd(cmd_info, env);
	if (set_redirections(cmd_info->redirs, stdio_bckup))
		return (1);
	if (cmd_info->arguments == NULL || cmd_info->arguments[0] == NULL)
		exit_status = 0;
	else if (which_builtin((cmd_info->arguments)[0]) != NOT_BUILTIN)
		exit_status = exec_builtin(cmd_info->arguments, env);
	else
	{
		cpid = fork();
		if (cpid == -1)
			return (perror("Error forking"), -1);
		if (cpid == 0)
			exec_wrap(cmd_info, env);
		waitpid(cpid, &wstatus, 0);
		exit_status = WEXITSTATUS(wstatus);
	}
	undo_redirections(stdio_bckup);
	switch_enviroment(env, cmd_info->assignments);
	set_exit_status_var(exit_status, env);
	return (exit_status);
}
