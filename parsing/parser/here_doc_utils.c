/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: karlarod <karlarod@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 13:44:22 by karlarod          #+#    #+#             */
/*   Updated: 2025/11/18 13:44:23 by karlarod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "here_doc.h"
#include "expansion.h"
#include "envctl.h"
#include <stdlib.h>

bool	not_expandable_var(char *expanded, t_expansion *expander)
{
	char 	*not_expandable;

	if (expander->next != NULL)
	{
		not_expandable = ft_substr(expander->name, 0, expander->next - expander->name);
		if (not_expandable == NULL)
			return (false);
		expander->line = ft_strjoin(expanded, not_expandable);
		free(not_expandable);
	}
	else
		expander->line = ft_strjoin(expanded, expander->name);
	if (expander->line == NULL)
		return (false);
	return (true);
}

bool	set_expander_values(t_expansion *expander, t_hashtable env)
{
	size_t	len;

	expander->end_name = expander->name + 1;
	is_valid_name(&expander->end_name);
	if(*(expander->end_name) == '?') //&& (expander->name + 1) == expander->end_name)
		++(expander->end_name);
	expander->next = ft_strchr(expander->name + 1, '$');
	len = (expander->end_name - expander->name) - 1;
	if ((expander->name + 1) == expander->end_name)
		expander->expand = true;
	else
	{
		expander->name = ft_substr(expander->name, 1, len);
		if (expander->name == NULL)
			return (false);
		expander->value = lookup_env_var_value(expander->name , env);
		free (expander->name);
		expander->expand = false;
		expander->name = NULL;
	}
	return (true);
}

bool	value_not_null( char *expanded, t_expansion *expander)
{
	char	*not_expandable;

	if (*expander->end_name == '\0')
		expander->line = ft_strjoin(expanded, expander->value);
	else
	{
		if (expander->next != NULL && expander->end_name != expander->next)
		{
			not_expandable = ft_substr(expander->end_name, 0, expander->next - expander->end_name);
			if (not_expandable == NULL)
				return (false);
			expander->value = ft_strjoin(expander->value, not_expandable);
			if (expander->value == NULL)
			{
				free(not_expandable);
				return (false);
			}
			expander->line = ft_strjoin(expanded, expander->value);
			free(not_expandable);
			free (expander->value);
		}
		else if (expander->next == NULL)
		{
			expander->value = ft_strjoin(expander->value, expander->end_name);
			if (expander->value == NULL)
				return (false);
			expander->line = ft_strjoin(expanded, expander->value);
			free(expander->value);
		}
		else
			expander->line = ft_strjoin(expanded, expander->value);
	}
	if (expander->line == NULL)
		return (false);
	return(true);
}

bool	value_null( char *expanded, t_expansion *expander)
{
	char	*not_expandable;
	size_t		len;
	
	len = expander->next - expander->end_name;
	if (*expander->end_name == '\0')
		expander->line = ft_strdup(expanded);
	else
	{
		if (expander->next != NULL && expander->end_name != expander->next)
		{
			not_expandable = ft_substr(expander->end_name, 0, len);
			if (not_expandable == NULL)
				return (false);
			expander->line = ft_strjoin(expanded, not_expandable);
			free (not_expandable);
		}
		else if (expander->next ==  NULL)
			expander->line = ft_strjoin(expanded, expander->end_name);
		else if (expander->end_name == expander->next)
			expander->line = ft_strdup(expanded);
	}
	if (expander->line == NULL)
		return (false);
	return (true);
}

bool	substitute_var_here_doc(char	**line, t_hashtable env)
{
	char	*expanded;
	t_expansion	expander;

	expander = (t_expansion){};
	expander.name = ft_strchr(*line, '$');
	expander.status = true;
	expanded = ft_substr(*line, 0, expander.name - *line);
	if (expanded == NULL)
		return (false);
	while (expander.name != NULL && expander.status == true)
	{
		expander.status = set_expander_values(&expander, env);
		if(expander.value == NULL && expander.expand == false)
			expander.status = value_null( expanded, &expander);
		else if (expander.value != NULL && expander.expand == false)
			expander.status = value_not_null( expanded, &expander);
		else
			expander.status = not_expandable_var(expanded, &expander);
		free(expanded);
		expanded = expander.line;
		expander.name = expander.next;
	}
	free(*line);
	*line = expander.line;
	return (expander.status);
}
