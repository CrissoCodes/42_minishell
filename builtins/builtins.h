/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 21:15:28 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/23 18:43:06 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H
# include "envctl/envctl.h"
# include <stdbool.h>

typedef enum e_builtin_type
{
	NOT_BUILTIN = 0,
	ECHO_CMD,
	CD_CMD,
	PWD_CMD,
	EXPORT_CMD,
	UNSET_CMD,
	ENV_CMD,
	EXIT_CMD
}	t_builtin_type;

typedef int	(*t_builtin_cmd)(char **cmd_args, t_hashtable env);

t_builtin_type	is_builtin(char *cmd);
int				exec_builtin(char **cmd_args, t_hashtable env);
void			pwd_cmd(void);
int				cd_cmd(char *path);
void			echo_cmd(char *s, int flagN);
void			env_cmd(t_hashtable env);
void			unset_cmd(char *name, t_hashtable env);
void			export_cmd(char *argument, t_hashtable env);

#endif
