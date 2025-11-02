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

#include "parsing/ast.h"
#include "parsing/tokens.h"
#include "envctl/envctl.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

/*
	Steps if t_ast_node->t_node_type==COMMAND:
		(Pipe  should be set)
		Expand variables???
		Set redirections

*/

static void	free_arr(char	***arr) // REMOVE
{
	size_t	i;

	if (!(*arr))
		return ;
	i = 0;
	while ((*arr)[i])
		free((*arr)[i++]);
	free(*arr);
	*arr = NULL;
}

static char	*path_join(char *root, char *branch)
{
// Imported directly from pipex. Needs revision.
	char	*path;
	size_t	len_root;
	size_t	len_branch;

	len_root = ft_strlen(root);
	len_branch = ft_strlen(branch);
	path = ft_calloc(len_root + len_branch + 2, sizeof(char));
	if (!path)
		return (perror("Error allocating memory"), NULL);
	ft_strlcpy(path, root, len_root + 1);
	path[len_root] = '/';
	ft_strlcat(path, branch, len_branch + len_root + 2);
	return (path);
}

static char	*find_cmd_path(char *cmd_name, t_hashtable env)
{
// Imported directly from pipex. Needs revision.
	char	**path;
	char	*cmd_path;
	size_t	tmp;

	if (cmd_name[0] == '/' || cmd_name[0] == '.')
		return (cmd_name);
	cmd_path = NULL;
	path = ft_split(lookup_env_var_value("PATH", env), ':');
	tmp = 0;
	while (path && path[tmp])
	{
		cmd_path = path_join(path[tmp], cmd_name);
		if (!access(cmd_path, X_OK))
			break ;
		free(cmd_path);
		cmd_path = NULL;
		tmp++;
	}
	free_arr(&path);
	return (cmd_path);
}

// Either do this after fork or remember to fix stdin and stdout afterwards
// Asumes no heredocs
static int	set_redirections(t_list *redirs_lst)
{
	t_redir	*redir;
	int		tmp_fd;
	int		err;

	while (redirs_lst)
	{
		redir = (t_redir *)(redirs_lst->content);
		if (redir->type == TOKEN_REDIR_IN)
			tmp_fd = open(redir->file, O_RDONLY);
		else if (redir->type == TOKEN_REDIR_OUT || redir->type == TOKEN_APPEND)
			tmp_fd = open(redir->file, (O_CREAT | O_WRONLY
						| O_TRUNC * (redir->type == TOKEN_REDIR_OUT)
						| O_APPEND * (redir->type == TOKEN_APPEND)),
					(S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH));
		err = (tmp_fd < 0
				|| dup2(tmp_fd,
					(STDIN_FILENO * (redir->type == TOKEN_REDIR_IN)
						| STDOUT_FILENO * !(redir->type == TOKEN_REDIR_IN))
					) == -1);
		if (err)
			return (perror("Redirection error"), 1);
		close(tmp_fd);
		redirs_lst = redirs_lst->next;
	}
	return (0);
} // Culpo al límite de lineas por lo ilegible que es esta función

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

static int	exec_wrap(char	**cmd_args, t_hashtable env)
{
	int		exit_status;
	char	*cmd_path;
	char	**env_arr;

	cmd_path = find_cmd_path(cmd_args[0], env);
	if (!cmd_path)
	{
		ft_putstr_fd("Error: command not found: ", 2);
		ft_putendl_fd((cmd_args)[0], 2);
		exit_status = 127;
	}
	else
	{
		env_arr = export_env(env);
		execve(cmd_path, cmd_args, env_arr);
		perror("Error executing the command");
		exit_status = -1;
		free_arr(&env_arr);
	}
	free(cmd_path);
	return (exit_status);
}

// TODO integrate builtins
// TODO Expandir las variables
int	execute_command(t_ast_node *cmd_node, t_hashtable env)
{
	t_command	*cmd_info;
	pid_t		cpid;
	int			exit_status;

	cmd_info = (t_command *)(cmd_node->data);
	cpid = fork();
	if (cpid == -1)
		return (perror("Error forking"), -1);
	if (cpid == 0)
	{
		set_redirections(cmd_info->redirs);
		set_assignations(cmd_info->assignments, env);
		if (cmd_info->arguments == NULL)
			exit_status = 0;
		//else if ((cmd_info->arguments)[0] is builtin)
		//	exit_status = builtin result
		else
			exit_status = exec_wrap(cmd_info->arguments, env);
		// Clean up EVERYTHING, full on exit command : the env, the tree, any allocation when interpreting the tree, the history, the prompt (maybe I can isolate part of it forking and premptively clearing everything unecessary, but then how do I handle upstream changes to the enviroment?)
		destroy_ast(cmd_node);
		clear_env(env);
		exit(exit_status);
	}
	return (cpid);
}
