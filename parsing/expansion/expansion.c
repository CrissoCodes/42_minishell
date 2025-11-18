#include "ast.h"
#include "tokens.h"
#include "envctl.h"
#include "libft.h"
#include <stdlib.h>
#include "expansion.h"

//no tienen por que estar al principio y final las comillas, pueden aparecer en cualquier lugar

void	remove_quotes(char *str, t_expansion *expander)
{
	bool	in_single_quote;
	bool	in_double_quote;
	int		len;

	in_double_quote = false;
	in_single_quote = false;
	if (*expander->start_quotes == '\'')
		in_single_quote = true;
	else if (*expander->start_quotes == '\"')
		in_double_quote = true;
	len = ft_strlen(expander->start_quotes);
	ft_memmove(expander->start_quotes, expander->start_quotes + 1, len);
	expander->end_quotes = expander->end_quotes - 1;
	len = ft_strlen(expander->end_quotes);
	ft_memmove(expander->end_quotes, expander->end_quotes + 1, len);
	expander->start_quotes = str;
	while (expander->start_quotes != NULL)
	{
		if (in_single_quote == true)
			expander->start_quotes = ft_strchr(str, '\'');
		else if (in_double_quote == true)
			expander->start_quotes = ft_strchr(str, '\"');
		if (expander->start_quotes != NULL)
		{
			len = ft_strlen(expander->start_quotes);
			ft_memmove(expander->start_quotes, expander->start_quotes + 1, len);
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
void	is_quoted(char	*arg, t_expansion *expander)
{
	char		*d_quote;

	expander->start_quotes = ft_strchr(arg, '\'');
	expander->end_quotes = ft_strrchr(arg, '\'');
	d_quote = ft_strchr(arg, '\"');
	if (expander->start_quotes || d_quote)
	{
		expander->in_quotes = true;
		if (expander->start_quotes == NULL)
		{
			expander->start_quotes = d_quote;
			expander->end_quotes = ft_strrchr(arg, '\"');
		}
		else if (d_quote != NULL && d_quote < expander->start_quotes)
		{
			expander->start_quotes = d_quote;
			expander->end_quotes = ft_strrchr(arg, '\"');
		}
	}
}
// void find_next(t_expansion *expander)
// {
// 	int	len;

// 	expander->next = expander->name + 1;
// 	while(*expander->next != '\0' && ft_strchr(END_NAME, *expander->next) == NULL)
// 		++expander->next;
// 	len = expander->next - expander->name;
// 	expander->name = ft_substr(expander->name, 1, len);
// }

void	is_expandable( t_expansion *expander)
{
	//expander->name = ft_strchr(arg, '$');
	expander->expand = false;
	if (expander->name == NULL)
	{
		expander->expand = false;
		return ;
	}

	// if (expander->start_quotes   || d_quote)
	// {
	// 	expander->in_quotes = true;
	// 	if (expander->start_quotes == NULL)
	// 	{
	// 		expander->start_quotes = d_quote;
	// 		expander->end_quotes = ft_strrchr(arg, '\"');
	// 		expander->expand = true;
	// 	}
	// 	else if (d_quote != NULL && d_quote < expander->start_quotes)
	// 	{
	// 		expander->start_quotes = d_quote;
	// 		expander->end_quotes = ft_strrchr(arg, '\"');
	// 		expander->expand = true;
	// }
	if (expander->start_quotes == NULL || *expander->start_quotes == '\"')
	{
		expander->expand = true;
		return ;
	}
	// while (expander->name != NULL)
	// {
	if (expander->expand == false &&
			(expander->name < expander->start_quotes || expander->name > expander->end_quotes))
		{
			expander->expand = true;
			return ;
			//expander->expand = true;
		}
	else
	{
			//expander->name = ft_strchr(expander->name + 1, '$') ;
			expander->expand = false;
	}
	// }
}

void	substitute_var(char	*arg, t_expansion *expander, t_hashtable env)
{
	char	*expanded;
	char	*not_expandable;

	expanded = ft_substr(arg, 0, expander->name - arg);
	expander->end_name = expander->name;
	while (expander->name != NULL)
	{
		expander->end_name = expander->name + 1;
		is_valid_name(&expander->end_name);
		if(*(expander->end_name) == '?') //&& (expander->name + 1) == expander->end_name)
			++(expander->end_name);
		expander->next = ft_strchr(expander->name + 1, '$');
		is_expandable(expander);
		if ((expander->name + 1) == expander->end_name)
			expander->expand = false;
		if(expander->expand == false)
		{
			if (expander->next != NULL)
			{
				not_expandable = ft_substr(expander->name, 0, expander->next - expander->name);
				expander->line = ft_strjoin(expanded, not_expandable);
				free(not_expandable);
			}
			else
				expander->line = ft_strjoin(expanded, expander->name);

		}
		else
		{
			expander->name = ft_substr(expander->name, 1, (expander->end_name - expander->name) - 1);
			expander->value = lookup_env_var_value(expander->name , env);
			free (expander->name);
			if (expander->value == NULL && *expander->end_name == '\0')
				expander->line = ft_strdup(expanded);
			else if (expander->value == NULL && *expander->end_name != '\0')
			{
				if (expander->next != NULL && expander->end_name != expander->next)
				{
					not_expandable = ft_substr(expander->end_name, 0, expander->next - expander->end_name);
					expander->line = ft_strjoin(expanded, not_expandable);
					free (not_expandable);
				}
				else if (expander->next ==  NULL)
					expander->line = ft_strjoin(expanded, expander->end_name);
				else if (expander->end_name == expander->next)
					expander->line = ft_strdup(expanded);
			}
			else if (expander->value != NULL && *expander->end_name == '\0')
				expander->line = ft_strjoin(expanded, expander->value);
			else// value != NULL && end_name != NULL
			{
				if (expander->next != NULL && expander->end_name != expander->next)
				{
					not_expandable = ft_substr(expander->end_name, 0, expander->next - expander->end_name);
					expander->value = ft_strjoin(expander->value, not_expandable);
					expander->line = ft_strjoin(expanded, expander->value);
					free(not_expandable);
					free (expander->value);
				}
				else if (expander->next == NULL)
				{
					expander->value = ft_strjoin(expander->value, expander->end_name);
					expander->line = ft_strjoin(expanded, expander->value);
					free(expander->value);
				}
				else
					expander->line = ft_strjoin(expanded, expander->value);

			}
		}
		free(expanded);
		if (expander->next != NULL)
		{
			expanded = expander->line;
			expander->name = expander->next;
			is_expandable(expander);
		}
		else
			expander->name =NULL;
	}
}
//expande variables en argumentos del comando
void expand_args(t_command	*cmd, t_hashtable env)
{
	int			i;
	t_expansion	expander;

	i = 0;
	while (i < cmd->n_args)
	{
		expander = (t_expansion){};
		is_quoted(cmd->arguments[i], &expander);
		//is_expandable(cmd->arguments[i], &expander);
		expander.name = ft_strchr(cmd->arguments[i], '$');
		if (expander.name != NULL)
		{
			substitute_var(cmd->arguments[i], &expander, env);
			//no tokeniza solo hace split
			if (expander.in_quotes == false )//|| (expander.name < expander.start_quotes || expander.name > expander.end_quotes))
			{
				i  = i + insert_arguments(cmd, i, expander.line);
				free (expander.line);
			}
			else
			{
				free(cmd->arguments[i]);
				is_quoted(expander.line, &expander);
				cmd->arguments[i] = expander.line;
				remove_quotes(cmd->arguments[i], &expander);
				++i;
			}
		}
		else
		{
			if (expander.in_quotes == true)
			{
				remove_quotes(cmd->arguments[i], &expander);
			}
			++i;
		}
	}
}

void	expand_redirs(t_list *redirs, t_hashtable env)
{
	t_expansion	expander;
	char 		*file;


	while (redirs != NULL)
	{
		file = ((t_redir *)redirs->content)->file;
		if (!file)
		{
			redirs = redirs->next;
			continue;
		}
		expander = (t_expansion){};
		is_quoted(file, &expander);
		expander.name = ft_strchr(file, '$');
		if (expander.name != NULL )
		{
			substitute_var(file, &expander, env);
			if (expander.in_quotes == false || (expander.name < expander.start_quotes || expander.name > expander.end_quotes))
			{
				if (count_new_args(file) > 1)
				{
					ft_printf("%s: ambigous redirect", expander.name);// error y borrar todo y salir
					free (expander.line);
					break;
				}
			}
			free(((t_redir *)redirs->content)->file);
			is_quoted(expander.line, &expander);
			((t_redir *)redirs->content)->file = expander.line;
		}
		if (expander.in_quotes == true)
			remove_quotes(((t_redir *)redirs->content)->file, &expander);
		redirs = redirs->next;

	}

}
// No hace IFS split
//que pasa si en una asigna
void	expand_assignment(t_list *assignments, t_hashtable env)
{
	t_expansion		expander;
	t_assignment	*variable;

	while (assignments != NULL)
	{
		expander = (t_expansion){};
		variable = (t_assignment *)assignments->content;
		is_quoted(variable->value, &expander);
		expander.name = ft_strchr(variable->value, '$');
		if (expander.name != NULL)
		{
			substitute_var(variable->value, &expander, env);
			free(variable->value);
			is_quoted(expander.line, &expander);
			variable->value = expander.line;
		}
		if (expander.in_quotes == true)
			remove_quotes(variable->value, &expander);
		set_tmp_var(variable->name, variable->value, env);
		//ft_printf("Assignment %s\n", variable->value);	// REMOVE
		assignments = assignments->next;
	}
}

void expand_cmd(t_command *cmd, t_hashtable env)
{
	t_list	*redirs;
	t_list	*assignments;
	 //expansion en nombres de archivos//falta expandir en los nombres de archivos de redirecciones
	redirs = cmd->redirs;
	assignments = cmd->assignments;
	expand_args(cmd, env);// == false)
	//	return (false);
	if (redirs != NULL)
		expand_redirs(redirs, env);// == false)
		//	return(false);
	if (assignments != NULL)
		expand_assignment(assignments, env);
	// return (true);
}
