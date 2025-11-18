/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: karlarod <karlarod@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 13:44:35 by karlarod          #+#    #+#             */
/*   Updated: 2025/11/18 13:44:36 by karlarod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HERE_DOC_H
# define HERE_DOC_H

# include "hash.h"
# include <stdbool.h>

# define  VALID_NAME "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"

typedef struct	s_heredoc
{
	char	*delimiter;
	bool	expand_vars;
	int		fd;
	char	*file_name;
	bool	status;
}	t_heredoc;

bool	substitute_var_here_doc(char	**line, t_hashtable env);


#endif