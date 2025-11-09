/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_assignations.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 03:28:20 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/09 18:44:48 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl/envctl.h"
#include "parsing/ast.h"
#include "libft.h"

void	set_assignations(t_list *assig, t_hashtable env, bool force_export)
{
	while (assig)
	{
		/*ft_printf("Stored var: name[%s]\tvalue[%s]\texport:[%i]\n",
			((t_assignment *)(assig->content))->name,
			((t_assignment *)(assig->content))->value,
			(force_export || ((t_assignment *)(assig->content))->export_env)
		);*/	// REMOVE
		set_env_var(
			((t_assignment *)(assig->content))->name,
			((t_assignment *)(assig->content))->value,
			(force_export || ((t_assignment *)(assig->content))->export_env),
			env);
		assig = assig->next;
	}
}
