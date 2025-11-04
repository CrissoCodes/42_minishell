#include "ast.h"
#include "tokens.h"
#include "envctl/envctl.h"
#include "libft/libft.h"
#include <stdlib.h>

int	count_new_args(char *new)
{
	int	count;
	bool in_word;

	count = 0;
	in_word = false;
	if (new == NULL)
		return (count);
	while (*new != '\0')
	{
		if (in_word == false && ft_strchr(IFS, *new) == NULL)
		{
			++count;
			in_word = true;
		}
		if(in_word == true && ft_strchr(IFS,*new) != NULL)
			in_word = false;
		++new;
	}
	return (count);
}

int insert_arguments(t_command *cmd, int arg_indx, char *new)
{
	int		i;
	int		len;
	int		count;
	char	**args;

	i = 0;
	count = count_new_args(new);
	args = malloc((sizeof(char *)) * (count + cmd->n_args));
	if (args == NULL)
		return (0);
	while (i < (count + cmd->n_args - 1))
	{
		len = 0;
		if (i < arg_indx)
			args[i] = cmd->arguments[i];
		else if (i < arg_indx + count)
		{
			while (ft_strchr(IFS, new[len]) == NULL)
				++len;
			args[i] = ft_substr(new, 0, len);
			while (new[len] != '\0' && ft_strchr(IFS,new[len]))
				++len;
			new = new + len;
		}
		else
			args[i] = cmd->arguments[i - count + 1];
		++i;
	}
	args[i] = NULL;
	cmd->n_args = count + cmd->n_args - 1;
	free(cmd->arguments[arg_indx]);
	free (cmd->arguments);
	cmd->arguments = args;
	return (count);
}

void expand_variable(t_command *cmd, t_hashtable env)
{
	int		i;
	char	*name;
	char	*value;
	char	*line;
	bool	in_quotes;
	t_list *lst_redir;

	i = 0;
	lst_redir = (t_list *)cmd->redirs;

	//expande variables en argumentos del comando
	while (i < cmd->n_args)
	{
		in_quotes = false;
		if ( cmd->arguments[i][0] != '\'')
		{
			if (cmd->arguments[i][0] == '\"')
				in_quotes = true;
			name = ft_strchr(cmd->arguments[i],'$');
			if (name != NULL)
			{
				line = ft_strchr(name, ' ');
				name[0] = '\0';
				value = lookup_env_var_value(name + 1, env);
				if (value == NULL && line == NULL)
					line = ft_strdup(cmd->arguments[i]);
				else if (value == NULL && line != NULL)
					line = ft_strjoin(cmd->arguments[i], line);
				else if (line == NULL)
					line = ft_strjoin(cmd->arguments[i], value);
				else
				{
					ft_strlcpy(name, line, ft_strlen(line) + 1);
					line = ft_strjoin(cmd->arguments[i], line);
				}//no tokeniza solo hace split
				if (in_quotes == false)
				{
					i  = i + insert_arguments(cmd, i, line);
					free (line);
				}
				else
				{
					free(cmd->arguments[i]);
					cmd->arguments[i] = line;
				}
			}
			else
				++i;
		}
		else
			in_quotes = true;
		if (in_quotes == true)
		{		
			cmd->arguments[i][ft_strlen(cmd->arguments[i]) - 2] = '\0';
			ft_memmove(cmd->arguments[i], &cmd->arguments[i][1], ft_strlen(&cmd->arguments[i][1]));
			++i;
		}
	}
	while (lst_redir != NULL)
	{
		name = ft_strchr(((t_redir *)lst_redir->content)->file, '$');
		if (name != NULL)
		{
			value = lookup_env_var_value(name + 1, env);
			if (value == NULL && line == NULL)
				line = ft_strdup(((t_redir *)lst_redir->content)->file);
			else if (value == NULL && line != NULL)
				line = ft_strjoin(((t_redir *)lst_redir->content)->file, line);
			else if (line == NULL)
				line = ft_strjoin(((t_redir *)lst_redir->content)->file, value);
			else
			{
				ft_strlcpy(name, line, ft_strlen(line) + 1);
				line = ft_strjoin(((t_redir *)lst_redir->content)->file, line);
			}//no tokeniza solo hace split
			free(((t_redir *)lst_redir->content)->file);
			((t_redir *)lst_redir->content)->file = line;
			lst_redir = lst_redir->next;
		}
	}
	//falta expandir en los nombres de archivos de redirecciones
}
