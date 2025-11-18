/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 18:37:04 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/18 17:02:25 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "builtins.h"
#include "ast.h"
#include "expansion.h"
#include "envctl.h"
#include "utils.h"
#include "signaling.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <readline/readline.h>
#include <sys/stat.h>

static char	*check_exe_path(char *file_name, int *exit_status, t_hashtable env)
{
	char		*path;
	struct stat	file;

	*exit_status = 0;
	path = find_path(file_name, env);
	if (!path || access(path, F_OK))
	{
		*exit_status = 127;
		ft_putstr_fd(file_name, 2);
		if (!path)
			ft_putendl_fd(": command not found", 2);
		else
			ft_putendl_fd(": No such file or directory", 2);
	}
	stat(path, &file);
	if (!(*exit_status) && (access(path, X_OK) || S_ISDIR(file.st_mode)))
	{
		*exit_status = 126;
		ft_putstr_fd(file_name, 2);
		if (S_ISDIR(file.st_mode))
			ft_putendl_fd(": Is a directory", 2);
		else
			ft_putendl_fd(": Permission denied", 2);
	}
	return (path);
}

static void	exec_wrap(t_command *cmd_info, t_hashtable env)
{
	char	*cmd_path;
	char	**env_arr;
	int		exit_status;

	set_default_signals();
	cmd_path = check_exe_path((cmd_info->arguments)[0], &exit_status, env);
	if (!exit_status)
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
	{
		set_exit_status_var(1, env);
		return (1);
	}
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
		//signal(SIGQUIT, sighandler_cmd);
		//signal(SIGINT, sighandler_cmd);
		signal(SIGQUIT, SIG_IGN);
		signal(SIGINT, SIG_IGN);
		waitpid(cpid, &wstatus, 0);
		if (WIFEXITED(wstatus))
			exit_status = WEXITSTATUS(wstatus);
		else if (WIFSIGNALED(wstatus))
		{
			exit_status = WTERMSIG(wstatus) + 128;
			//write_to_tty(ft_itoa(exit_status));		// REMOVE
			if (exit_status == 128 + SIGINT || exit_status == 128 + SIGQUIT)
				write_to_tty("\n");//("aaa\n"); //COso
		}
		//ft_printf("%i\n", exit_status); // REMOVE
	}
	undo_redirections(stdio_bckup);
	clear_tmp_vars(env);
	set_exit_status_var(exit_status, env);
	return (exit_status);
}
