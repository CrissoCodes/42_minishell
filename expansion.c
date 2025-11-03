#include "ast.h"
#include "tokens.h"
#include "envctl/envctl.h"
#include "libft/libft.h"
#include <stdlib.h>

int	len_tokens(t_token **tokens)
{
	int	len;

	len = 0;
	if (tokens == NULL)
		return (len);
	while (tokens[len] != NULL)
		++len;
	return (len);
}

int	find_token(t_token **tokens)
{
	int		position;
	bool	found;

	position = 0;
	found = false;
	while (tokens[position] != NULL && found == false)
	{
		if (tokens[position]->type == TOKEN_WORD)
		{
			if(ft_strchr(tokens[position]->value, '$'))
				found = true;
			else
				++position;
		}
		else
			++position;
	}
	if (found == false)
		return (-1);
	return (position);
}

void insert_arguments(t_command *cmd, int arg_indx, t_token **new)
{
	int		i;
	int		len;
	char	**args;

	i = 0;
	len = len_tokens(new);
	args = malloc(len + cmd->n_args);
	if (args == NULL)
		return;
	while (i < (len + cmd->n_args - 1))
	{
		if (i < arg_indx)
			args[i] = cmd->arguments[i];
		else if (i < arg_indx + len)
			args[i] = new[i - arg_indx]->value;
		else
			args[i] = cmd->arguments[i - len + 1];
		++i;
	}
	args[i] = NULL;
	cmd->n_args = len + cmd->n_args - 1;
	free(cmd->arguments[arg_indx]);
	free (cmd->arguments);
	cmd->arguments = args;
}

t_token	**insert_tokens(t_token **tokens, t_command *cmd, int arg_index , t_token **new)
{
	t_token	**reallocated_tokens;
	int		position;
	int		len_token;
	int		len_new;
	int		i;
	int		j;

	i = 0;
	j = 0;
	position = find_token(tokens);
	len_token = len_tokens(tokens);
	len_new = len_tokens(new);
	reallocated_tokens = malloc(sizeof(t_token) * (len_token + len_new + 1));
	if (reallocated_tokens == NULL)
		return (NULL);
	free(tokens[position]);
	while (i < (len_token + len_new - 1))
	{
		if (i < position)
			reallocated_tokens[i] = tokens[i];
		else if ( i < (position + len_new))
			reallocated_tokens[i] = new[i - position];
		else
			reallocated_tokens[i] = tokens[i - len_new + 1];
		++i;
	}
	free(tokens);
	insert_arguments(cmd, arg_index, new);
	return(reallocated_tokens);
}

t_token	**expand_variable(t_command *cmd, t_token **tokens, t_hashtable env)
{
	int		i;
	char	*name;
	char	*value;
	char	*line;
	t_token	**new;

	i = 0;
	//expande variables en argumentos del comando
	while (i < cmd->n_args)
	{
		if ( cmd->arguments[i][0] != '\'')
		{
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
				}
				name[0] = '$';
				new = tokenize_line(line);
				free (line);
				tokens = insert_tokens(tokens, cmd, i, new);
				i = i + len_tokens(new);
				free(new);
			}
			else
				++i;
		}
		else
			++i;
	}
	return (tokens);
	//falta expandir en los nombres de archivos de redirecciones
}