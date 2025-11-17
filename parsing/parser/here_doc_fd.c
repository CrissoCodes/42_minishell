#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <strings.h>
#include <wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <limits.h>
#include "libft.h"
#include <sys/stat.h>
#include <fcntl.h>
#include "ast.h"
#include "expansion.h"
#include "envctl.h"

//Solo identifica el final de archivo si el delimeter aparece en una
//nueva linea sin ningun espacio
// Con comillas no expande
//Las comillas pueden aparecer en cualquier parte del delimeter y pueden ser simples o dobles
//ejem "EOF" o EO"F" 'EOF'
// Si no se cierran las comillas se queda como abierto el archivo

// yo recibo [n]<<[-]delimiter
	// here-doc
// delimiter

// tengo que devolver un token tipo redir
void	substitute_var_here_doc(char	**line, t_hashtable env)
{
	char	*expanded;
	char	*not_expandable;
	char	*arg;
	t_expansion expander;

	arg = *line;
	expander = (t_expansion){};
	expander.name = ft_strchr(arg, '$');
	expanded = ft_substr(arg, 0, expander.name - arg);
	expander.end_name = expander.name;
	while (expander.name != NULL)
	{
		expander.end_name = expander.name + 1;
		is_valid_name(&expander.end_name);
		expander.next = ft_strchr(expander.end_name, '$');
		expander.name = ft_substr(expander.name, 1, (expander.end_name - expander.name) - 1);
		expander.value = lookup_env_var_value(expander.name , env);
		free (expander.name);
		if (expander.value == NULL && *expander.end_name == '\0')
			expander.line = ft_strdup(expanded);
		else if (expander.value == NULL && *expander.end_name != '\0')
		{
			if (expander.next != NULL && expander.end_name != expander.next)
			{
				not_expandable = ft_substr(expander.end_name, 0, expander.next - expander.end_name);
				expander.line = ft_strjoin(expanded, not_expandable);
				free (not_expandable);
			}
			else if (expander.next ==  NULL)
				expander.line = ft_strjoin(expanded, expander.end_name);
			else if (expander.end_name == expander.next)
				expander.line = ft_strdup(expanded);
		}
		else if (expander.value != NULL && *expander.end_name == '\0')
			expander.line = ft_strjoin(expanded, expander.value);
		else// value != NULL && end_name != NULL
		{
			if (expander.next != NULL && expander.end_name != expander.next)
			{
				not_expandable = ft_substr(expander.end_name, 0, expander.next - expander.end_name);
				expander.value = ft_strjoin(expander.value, not_expandable);
				expander.line = ft_strjoin(expanded, expander.value);
				free(not_expandable);
				free (expander.value);
			}
			else if (expander.next == NULL)
			{
				expander.value = ft_strjoin(expander.value, expander.end_name);
				expander.line = ft_strjoin(expanded, expander.value);
				free(expander.value);
			}
			else
				expander.line = ft_strjoin(expanded, expander.value);

		}
		// }
		free(expanded);
		if (expander.next != NULL)
		{
			expanded = expander.line;
			expander.name = expander.next;
		}
		else
			expander.name =NULL;
	}
	free(*line);
	*line = expander.line;
}

void	reading_heredoc(t_heredoc *heredoc, t_hashtable env)
{
	char	*line;
	int		i;

	i = 0;
	while ( i == 0 )
	{
		line = readline("> ");
		if (strcmp(line, heredoc->delimiter) != 0)
		{
			if (heredoc->expand_vars == true)
			{
				if(ft_strchr(line, '$'))
					substitute_var_here_doc(&line, env);
			}

			write(heredoc->fd, line, ft_strlen(line));
			write(heredoc->fd, "\n", 1);
		}
		else
			i = 1;
		free(line);
	}
	close(heredoc->fd);
	heredoc->fd = open(heredoc->file_name, O_RDONLY);
	unlink(heredoc->file_name);
}

void	ft_mkstmp(t_heredoc *heredoc, t_hashtable env)
{
	int		fd_random;
	int		fd_tmp_file;
	char 	random_data[8];
	char	name[10];
	char	char_set[] = "abcdefghijklmnoprstuvwxyzABCDEFGHIJKLMNOPQRZ";
	char	*file_name;
	size_t	bytes_read;
	int		i;

	i = 1;
	name[0] = '/';
	fd_random = open("/dev/urandom", O_RDONLY);
	if (fd_random < 0)
		return ;
	else
	{
		bytes_read = read(fd_random, random_data, sizeof(random_data));
		if (bytes_read < 0 )
		{
			// free(char_set);
			close(fd_random);
			heredoc->fd = -1;
			return ;
		}
		close(fd_random);
	}
	while (i < bytes_read)
	{
		name[i] = char_set[random_data[i] % (sizeof (char_set) -1 )];
		++i;
	}
	name[bytes_read] = '\0';
	heredoc->file_name = lookup_env_var_value("HOME", env); // Maybe it'd be best if we put this somewhere else, specially because HOME can be unset
	heredoc->file_name = ft_strjoin(heredoc->file_name, name);
	fd_tmp_file = open(heredoc->file_name, O_RDWR | O_CREAT | O_EXCL, 0600);//0600
	heredoc->fd = fd_tmp_file;
}

bool setup_heredoc(t_list *redir, bool status, t_hashtable env )
{
	t_heredoc	here_doc;
	t_expansion quotes;

	quotes = (t_expansion){};
	here_doc.delimiter = ft_strdup(((t_redir *)redir->content)->file);
	if (here_doc.delimiter == NULL)
		return(false);
	here_doc.status = true;
	here_doc.expand_vars = true;
	is_quoted(here_doc.delimiter, &quotes);
	if (quotes.in_quotes == true)
	{
		here_doc.expand_vars = false;
		remove_quotes(here_doc.delimiter, &quotes);
	}
	ft_mkstmp(&here_doc, env);
	if (here_doc.fd == -1)
		return (false);
	//unlink(here_doc.file_name);// quitar si here doc no esta implementado en ejecucion
	reading_heredoc(&here_doc, env);
	free(here_doc.delimiter);
	if (here_doc.status == false)
		return(false);
	free(((t_redir *)redir->content)->file);

	//ft_printf("[%s]\n", here_doc.file_name); // REMOVE
	// ((t_redir *)redir->content)->file = here_doc.file_name;
	// ((t_redir *)redir->content)->type = TOKEN_REDIR_IN;
	((t_redir *)redir->content)->file = NULL;
	((t_redir *)redir->content)->fd_here_doc = here_doc.fd;
	return (true);
}

bool	search_heredoc(t_ast_node *root, bool status, t_hashtable env)
{
	t_list	*lst_redirs;

	if (root == NULL)
		return (status);
	search_heredoc(root->left, status, env);
	search_heredoc(root->right, status, env);
	if (root->type == AST_SIMPLE_CMD)
	{
		lst_redirs = ((t_command *)root->data)->redirs;
		while (lst_redirs != NULL)
		{
			if (((t_redir *)lst_redirs->content)->type == TOKEN_HERE_DOC)
			{
				status = setup_heredoc(lst_redirs, status, env);
				if (status == false)
					return(status);
			}
			lst_redirs = lst_redirs->next;
		}
	}
	return(status);
}
