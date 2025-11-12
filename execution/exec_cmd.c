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

/*static void	exchange_temp_env(t_hashtable env, t_list *loc_env)
{
	t_envvar		*ptr;
	t_envvar		bckup;
	t_assignment	*loc_var;

	while (loc_env)
	{
		loc_var = (t_assignment *)(loc_env->content);
		bckup.name = loc_var->name;
		bckup.value = loc_var->value;
		bckup.export_env = loc_var->export_env;
		//ft_printf("in - %s : %s : %i\n", bckup.name, bckup.value, bckup.export_env);	// REMOVE
		ptr = lookup_env_var(loc_var->name, env);
		if (ptr)
		{
			//ft_printf("env - %s : %s : %i\n", ptr->name, ptr->value, ptr->export_env);	// REMOVE
			loc_var->value = ft_strdup(ptr->value);
			loc_var->export_env = ptr->export_env;
		}
		else
		{
			loc_var->value = NULL;
			loc_var->export_env = false;
		}
		//if (bckup.value == NULL && bckup.export_env == false)	// export can create VALUE=null but then export_env must be true
			unset_env_var(bckup.name, env);
		if (!(bckup.value == NULL && bckup.export_env == false))
			set_env_var(bckup.name, bckup.value, bckup.export_env, env);
		free(bckup.value);
		loc_env = loc_env->next;
	}
}*/

static int	builtin_wrap(t_command *cmd_info, t_hashtable env)
{
	int		exit_status;
	t_list	*assig;

	/*assig = cmd_info->assignments;
	while (assig)
	{
		((t_assignment *)(assig->content))->export_env = true; // This could be done during parsing
		assig = assig->next;
	}*/
	//exchange_temp_env(env, cmd_info->assignments);
	exit_status = exec_builtin(cmd_info->arguments, env);
	//exchange_temp_env(env, cmd_info->assignments);
	return (exit_status);
}

static void	exec_wrap(t_command *cmd_info, t_hashtable env)
{
	char	*cmd_path;
	char	**env_arr;
	int		exit_status;

	//set_assignations(cmd_info->assignments, env, true);
	cmd_path = find_path((cmd_info->arguments)[0], X_OK, env);
	if (!cmd_path)
	{
		ft_putstr_fd("Error: command not found: ", 2);
		ft_putendl_fd((cmd_info->arguments)[0], 2);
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
	// Clean up EVERYTHING, full on exit command : the env, the tree, any allocation when interpreting the tree, the history, the prompt (maybe I can isolate part of it forking and premptively clearing everything unecessary, but then how do I handle upstream changes to the enviroment?)
	// destroy_ast(cmd_node); // Probably Ill store a root ptr in the env spetial vars
	clear_env(env);
	rl_clear_history();
	// exit(exit_status); // PUT BACK
	exit_status = exit_status;
}

// TODO Expandir las variables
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
	if (cmd_info->arguments == NULL)
		exit_status = 0;
	else if (which_builtin((cmd_info->arguments)[0]) != NOT_BUILTIN)
		exit_status = builtin_wrap(cmd_info, env);
	else
	{
		cpid = fork();
		if (cpid == -1)
			return (perror("Error forking"), -1);
		if (cpid == 0)
		{
			exec_wrap(cmd_info, env);
			//destroy_ast(cmd_node); // REMOVE
			exit(2); // REMOVE
		}
		waitpid(cpid, &wstatus, 0);
		exit_status = WEXITSTATUS(wstatus);
	}
	undo_redirections(stdio_bckup);
	switch_enviroment(env, cmd_info->assignments);
	set_exit_status_var(exit_status, env);
	return (exit_status);
}
