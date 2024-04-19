/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: myerrou <myerrou@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/31 20:16:35 by myerrou           #+#    #+#             */
/*   Updated: 2024/07/31 20:17:32 by myerrou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

size_t	ft_count(char const *s, char c)
{
	size_t	i;
	size_t	cnt;

	i = 0;
	cnt = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			i++;
		else
		{
			cnt++;
			while (s[i] && s[i] != c)
				i++;
		}
	}
	return (cnt);
}

void	ft_free(char **sub)
{
	size_t	i;

	i = 0;
	while (sub[i])
	{
		free(sub[i]);
		i++;
	}
	free(sub);
}

int	creat_string(char const *s, char c, char **sub, size_t len)
{
	size_t	i;

	i = 0;
	while (s && *s)
	{
		if (*s != c)
		{
			len = 0;
			while (*s && *s != c && ++len)
				s++;
			sub[i] = ft_substr(s - len, 0, len);
			if (!sub[i])
			{
				ft_free(sub);
				return (0);
			}
			i++;
		}
		else
			s++;
	}
	sub[i] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**sub;

	if (!s)
		return (NULL);
	sub = malloc(sizeof(char *) * (ft_count(s, c) + 1));
	if (!sub)
		return (NULL);
	if (creat_string(s, c, sub, 0) == 0)
		return (NULL);
	return (sub);
}
