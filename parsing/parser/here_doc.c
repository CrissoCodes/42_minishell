/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: karlarod <karlarod@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 13:44:28 by karlarod          #+#    #+#             */
/*   Updated: 2025/11/18 13:44:29 by karlarod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <limits.h>
#include "libft.h"
#include <sys/stat.h>
#include <fcntl.h>
#include "ast.h"
#include "here_doc.h"
#include "expansion.h"

void	reading_heredoc(t_heredoc *heredoc, t_hashtable env)
{
	char	*line;
	size_t bytes_write;
	int		i;
	
	bytes_write = 0;
	i = 0;
	while ( i == 0  && heredoc->status == true)
	{
		line = readline("> ");
		if (ft_strncmp(line, heredoc->delimiter, ft_strlen(heredoc->delimiter)) != 0)
		{
			if (heredoc->expand_vars == true)
			{
				if(ft_strchr(line, '$'))
					heredoc->status = substitute_var_here_doc(&line, env);
			}
			bytes_write = write(heredoc->fd, line, ft_strlen(line));
			if (bytes_write < 0)
				heredoc->status = false;
			bytes_write = write(heredoc->fd, "\n", 1);
			if (bytes_write < 0)
				heredoc->status = false;
		}
		else
			i = 1;
		free(line);
	}
	close(heredoc->fd); 
	if (heredoc->status == true)
	{
		heredoc->fd = open(heredoc->file_name, O_RDONLY);
		unlink(heredoc->file_name);
		if (heredoc->fd < 0)
			heredoc->status = false;
	}
	free(heredoc->file_name);
}

bool	ft_mkstmp(t_heredoc *heredoc)
{
	int		fd_random;
	char 	random_data[9];
	char	name[10];
	char	*char_set;
	size_t	bytes_read;
	size_t		i;

	i = 0;
	fd_random = open("/dev/urandom", O_RDONLY);
	char_set = ft_strdup(VALID_NAME);
	if (fd_random < 0)
		return(free(char_set), false) ;
	bytes_read = read(fd_random, random_data, sizeof(random_data));
	if (bytes_read < 0 )
	{
		// free(char_set);
		close(fd_random);
		return (free(char_set), false) ;
	}
	close(fd_random);
	while (i < bytes_read)
	{
		name[i] = char_set[random_data[i] % (sizeof (char_set) -1 )];
		++i;
	}
	name[bytes_read] = '\0';
	heredoc->file_name = ft_strjoin("/tmp/here_doc_",name);
	free(char_set);
	if (heredoc->file_name == NULL)
		return (false);
	heredoc->fd = open(heredoc->file_name, O_RDWR | O_CREAT | O_EXCL, 0600);//0600
	if (heredoc->fd < 0)
		return (free(heredoc->file_name), false);
	return (true);
}
bool setup_heredoc(t_list *redir, t_hashtable env )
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
	if (ft_mkstmp(&here_doc) == false)
		return (free(here_doc.delimiter), false);
	//unlink(here_doc.file_name);// quitar si here doc no esta implementado en ejecucion
	reading_heredoc(&here_doc, env);
	free(here_doc.delimiter);
	if (here_doc.status == false)
		return(false);
	free(((t_redir *)redir->content)->file);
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
				status = setup_heredoc(lst_redirs, env);
				if (status == false)
					return(status);
			}
			lst_redirs = lst_redirs->next;
		}
	}
	return(status);
}
