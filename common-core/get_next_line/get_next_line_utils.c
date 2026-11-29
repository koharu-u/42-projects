/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:09:50 by kpiwan            #+#    #+#             */
/*   Updated: 2026/11/29 16:37:35 by kpiwan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s && (((unsigned char)*s) != (unsigned char)c))
		s++;
	if ((unsigned char)*s == (unsigned char)c)
		return ((char *)s);
	return (0);
}

char	*ft_strjoin(char *s1, char const *s2)
{
	size_t	i;
	size_t	j;
	size_t	n_s1;
	size_t	n_s2;
	char	*ptr;

	n_s1 = ft_strlen(s1);
	n_s2 = ft_strlen(s2);
	ptr = malloc(n_s1 + n_s2 + 1);
	if (!ptr)
	{
		free(s1);
		return (NULL);
	}
	i = 0;
	j = 0;
	while (n_s1 > j)
		ptr[i++] = s1[j++];
	j = 0;
	while (n_s2 > j)
		ptr[i++] = s2[j++];
	ptr[i] = '\0';
	free(s1);
	return (ptr);
}

size_t	ft_strlen(const char *s)
{
	size_t	cnt;

	if (!s)
		return (0);
	cnt = 0;
	while (*s++)
		cnt++;
	return (cnt);
}
