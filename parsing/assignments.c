#include "ast.h"
#include "tokens.h"
#include <stdlib.h>
#include "libft/libft.h"

bool is_assignment(char	*str)
{
	if (ft_isalpha(*str) == 0 && *str != '_')
		return(false);
	++str;
	while (*str)
	{
		if (*str == '=')
			return (true);
		else if (ft_isalnum(*str) == 0 && *str != '_')
			return (false);
		++str;
	}
	return (false);
}

void	add_assignment(t_list **assignment, t_token **tokens, bool *status, int *indx)
{
	t_assignment *new_assignment;
	t_list *new_node;

	new_assignment = malloc(sizeof(t_assignment));
	if (new_assignment != NULL)
	{
		new_assignment->export_env = false;
		new_assignment->name = ft_strdup(tokens[*indx]->value);
		new_assignment->value = ft_strchr(new_assignment->name, '=');
		*new_assignment->value = '\0';
		new_assignment->value = ft_strdup(new_assignment->value + 1);
		++*indx;
		ft_printf(" new value = %s name = %s\n", new_assignment->value, new_assignment->name);
	}
	new_node = ft_lstnew(new_assignment);
	ft_lstadd_back(assignment, new_node);
	// Werror silencers
	status = status;
	status = NULL;
}
