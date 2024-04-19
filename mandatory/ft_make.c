/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_make.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: myerrou <myerrou@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/31 20:16:25 by myerrou           #+#    #+#             */
/*   Updated: 2024/07/31 20:16:26 by myerrou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

t_make	*ft_lstlast(t_make *lst)
{
	while (lst && lst->next)
		lst = lst->next;
	return (lst);
}

void	ft_lstadd_back(t_make **lst, t_make *new)
{
	if (!lst || !new)
		return ;
	if (*lst)
		ft_lstlast(*lst)->next = new;
	else
		*lst = new;
}

t_make	*ft_lstnew(void *data)
{
	t_make	*new_node;

	new_node = malloc(sizeof(t_make));
	if (!new_node)
		return (NULL);
	new_node->data = data;
	new_node->next = NULL;
	return (new_node);
}

void	*ft_make(size_t size)
{
	void			*new_node;
	static t_make	*head;

	new_node = malloc(size);
	if (!new_node)
		return (NULL);
	ft_lstadd_back(&head, ft_lstnew(new_node));
	return (new_node);
}
