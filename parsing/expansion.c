#include "ast.h"
#include "tokens.h"
#include "envctl/envctl.h"
#include "libft/libft.h"
#include <stdlib.h>
#include "expansion.h"

//no tienen por que estar al principio y final las comillas, pueden aparecer en cualquier lugar

void	remove_quotes(char *str, t_expansion *parameters)
{
	bool	in_single_quote;
	bool	in_double_quote;
	int		len;

	in_double_quote = false;
	in_single_quote = false;
	if (*parameters->start_quotes == '\'')
		in_single_quote = true;
	else if (*parameters->start_quotes == '\"')
		in_double_quote = true;
	len = ft_strlen(parameters->start_quotes);
	ft_memmove(parameters->start_quotes, parameters->start_quotes + 1, len);
	parameters->end_quotes = parameters->end_quotes - 1;
	len = ft_strlen(parameters->end_quotes);
	ft_memmove(parameters->end_quotes, parameters->end_quotes + 1, len);
	parameters->start_quotes = str;
	while (parameters->start_quotes != NULL)
	{
		if (in_single_quote == true)
			parameters->start_quotes = ft_strchr(str, '\'');
		else if (in_double_quote == true)
			parameters->start_quotes = ft_strchr(str, '\"');
		if (parameters->start_quotes != NULL)
		{
			len = ft_strlen(parameters->start_quotes);
			ft_memmove(parameters->start_quotes, parameters->start_quotes + 1, len);
		}
	}
}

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
void	is_quoted(char	*arg, t_expansion *parameters)
{
	char		*d_quote;

	parameters->start_quotes = ft_strchr(arg, '\'');
	parameters->end_quotes = ft_strrchr(arg, '\'');
	d_quote = ft_strchr(arg, '\"');
	if (parameters->start_quotes || d_quote)
	{
		parameters->in_quotes = true;
		if (parameters->start_quotes == NULL)
		{
			parameters->start_quotes = d_quote;
			parameters->end_quotes = ft_strrchr(arg, '\"');
		}
		else if (d_quote != NULL && d_quote < parameters->start_quotes)
		{
			parameters->start_quotes = d_quote;
			parameters->end_quotes = ft_strrchr(arg, '\"');
		}
	}
}

void	is_expandable(char	*arg, t_expansion *parameters)
{
	char		*d_quote;

	parameters->start_quotes = ft_strchr(arg, '\'');
	parameters->end_quotes = ft_strrchr(arg, '\'');
	d_quote = ft_strchr(arg, '\"');
	parameters->name = ft_strchr(arg, '$');
	if (parameters->start_quotes   || d_quote)
	{
		parameters->in_quotes = true;
		if (parameters->start_quotes == NULL)
		{
			parameters->start_quotes = d_quote;
			parameters->end_quotes = ft_strrchr(arg, '\"');
			parameters->expand_var = true;
		}
		else if (d_quote != NULL && d_quote < parameters->start_quotes)
		{
			parameters->start_quotes = d_quote;
			parameters->end_quotes = ft_strrchr(arg, '\"');
			parameters->expand_var = true;
		}
		else if (parameters->name != NULL && (parameters->name < parameters->start_quotes || parameters->name > parameters->end_quotes))
			parameters->expand_var = true;
	}
	else
		parameters->expand_var = true;
	//if (parameters->expand_var == true)

}
void	substitute_var(char	*arg, t_hashtable env, t_expansion *parameters)
{
	int	len;
	char	*quotes;
	char	*s_quotes;

	parameters->line = ft_strchr(parameters->name, ' ');
	quotes = ft_strchr(parameters->name, '\"');
	s_quotes = ft_strchr(parameters->name, '\'');
	if (s_quotes != NULL && s_quotes < quotes)
		quotes = s_quotes;
	if (quotes !=  NULL && (parameters->line == NULL || quotes < parameters->line))
	{
			len = quotes - parameters->name - 1;
			parameters->line = quotes;
	}
	else if (parameters->line != NULL)
		len = parameters->line - parameters->name - 1;
	else
		len = ft_strlen(parameters->name) - 1;
	parameters->name = ft_substr(parameters->name, 1, len);
	parameters->value = lookup_env_var_value(parameters->name , env);
	free (parameters->name);
	parameters->name = ft_strchr(arg, '$');
	parameters->name[0] = '\0';
	if (parameters->value == NULL && parameters->line == NULL)
		parameters->line = ft_strdup(arg);
	else if (parameters->value == NULL && parameters->line != NULL)
		parameters->line = ft_strjoin(arg, parameters->line);
	else if (parameters->line == NULL)
		parameters->line = ft_strjoin(arg, parameters->value);
	else
	{
		parameters->name = ft_strjoin(parameters->value, parameters->line);
		parameters->line = ft_strjoin(arg, parameters->name);
		free(parameters->name);
		parameters->name = ft_strchr(arg,'\0');
		parameters->name[0] = '$';
	}
}

void expand_args(t_command	*cmd, t_hashtable env)
{
	int			i;
	t_expansion	parameters;

	i = 0;
	parameters = (t_expansion){};
	//expande variables en argumentos del comando
	while (i < cmd->n_args)
	{
		parameters.in_quotes = false;
		parameters.expand_var = false;
		is_expandable(cmd->arguments[i], &parameters);
		if (parameters.name != NULL && parameters.expand_var == true)
		{
			substitute_var(cmd->arguments[i], env, &parameters);
			//no tokeniza solo hace split
			if (parameters.in_quotes == false || (parameters.name < parameters.start_quotes || parameters.name > parameters.end_quotes))
			{
				i  = i + insert_arguments(cmd, i, parameters.line);
				free (parameters.line);
			}
			else
			{
				free(cmd->arguments[i]);
				is_quoted(parameters.line, &parameters);
				cmd->arguments[i] = parameters.line;
			}
		}
		if (parameters.in_quotes == true)
		{
			remove_quotes(cmd->arguments[i], &parameters);
			++i;
		}
		else if (parameters.name == NULL || parameters.expand_var == false)
			++i;
	}
}

void	expand_redirs(t_command *cmd, t_hashtable env)
{
	t_expansion	parameters;
	t_list 		*lst_redir;

	parameters = (t_expansion){};
	lst_redir = cmd->redirs;
	while (lst_redir != NULL)
	{
		parameters.in_quotes = false;
		is_expandable(((t_redir *)lst_redir->content)->file, &parameters);
		if (parameters.name != NULL && parameters.expand_var == true)
		{
			substitute_var(((t_redir *)lst_redir->content)->file, env, &parameters);
			//no tokeniza solo hace split
			if (parameters.in_quotes == false || (parameters.name < parameters.start_quotes || parameters.name > parameters.end_quotes))
			{
				if (count_new_args(((t_redir *)lst_redir->content)->file) > 1)
				{
					ft_printf("%s: ambigous redirect", parameters.name);// error y borrar todo y salir
					free (parameters.line);
					break;
				}
			}
			free(((t_redir *)lst_redir->content)->file);
			is_quoted(parameters.line, &parameters);
			((t_redir *)lst_redir->content)->file = parameters.line;
		}
		if (parameters.in_quotes == true)
			remove_quotes(((t_redir *)lst_redir->content)->file, &parameters);
		lst_redir = lst_redir->next;

	}
}
void	expand_assignment(t_list *lst_assignment, t_hashtable env)
{
	t_expansion	parameters;


	parameters = (t_expansion){};
	while (lst_assignment != NULL)
	{
		parameters.in_quotes = false;
		is_expandable(((t_assignment *)lst_assignment->content)->value, &parameters);
		if (parameters.name != NULL && parameters.expand_var == true)
		{
			substitute_var(((t_assignment *)lst_assignment->content)->value, env, &parameters);
			//no tokeniza solo hace split
			free(((t_assignment *)lst_assignment->content)->value);
			is_quoted(parameters.line, &parameters);
			((t_assignment *)lst_assignment->content)->value = parameters.line;
		}
		ft_printf("Stored var: name[%s]\tvalue[%s]\texport:[%i]\n",
			((t_assignment *)lst_assignment->content)->name,
			((t_assignment *)lst_assignment->content)->value,
			((t_assignment *)lst_assignment->content)->export_env
		);	// REMOVE
		set_env_var(
			((t_assignment *)lst_assignment->content)->name,
			((t_assignment *)lst_assignment->content)->value,
			((t_assignment *)lst_assignment->content)->export_env,
			env);
		lst_assignment = lst_assignment->next;

	}
}

void expand_cmd(t_command *cmd, t_hashtable env)
{
	t_list	*lst_redir;
	t_list	*lst_assignment;
	 //expansion en nombres de archivos//falta expandir en los nombres de archivos de redirecciones
	lst_redir = cmd->redirs;
	lst_assignment = cmd->assignments;
	expand_args(cmd, env);
	if (lst_assignment != NULL)
		expand_assignment(lst_assignment, env);
	if (lst_redir != NULL)
		expand_redirs(cmd, env);
}
