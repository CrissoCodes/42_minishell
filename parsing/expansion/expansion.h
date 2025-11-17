#ifndef EXPANSION_H
# define EXPANSION_H

# include "ast.h"


typedef struct s_expansion
{
	char		*name;
	char		*end_name;
	char		*next;
	char		*value;
	char		*line;
	char		*start_quotes;
	char		*end_quotes;
	bool		in_quotes;
	bool		expand;
	bool		status;
}	t_expansion;


void	expand_cmd(t_command *cmd, t_hashtable env);
void	del_args(char **args);
void	remove_quotes(char *str, t_expansion *expander);
void	expand_assignment(t_list *assignments, t_hashtable env );
void	is_expandable(char *arg, t_expansion *expander);
void	is_quoted(char *arg, t_expansion *expander);

#endif
//  2.8.2 Exit Status for Commands

// Each command has an exit status that can influence the behavior of other shell commands. The exit status of commands that are not utilities is documented in this section. The exit status of the standard utilities is documented in their respective sections.

// If a command is not found, the exit status shall be 127. If the command name is found, but it is not an executable utility, the exit status shall be 126. Applications that invoke utilities without using the shell should use these exit status values to report similar errors.

// If a command fails during word expansion or redirection, its exit status shall be greater than zero.

// Internally, for purposes of deciding whether a command exits with a non-zero exit status, the shell shall recognize the entire status value retrieved for the command by the equivalent of the wait() function WEXITSTATUS macro (as defined in the System Interfaces volume of IEEE Std 1003.1-2001). When reporting the exit status with the special parameter '?', the shell shall report the full eight bits of exit status available. The exit status of a command that terminated because it received a signal shall be reported as greater than 128.