/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:09:50 by kpiwan            #+#    #+#             */
/*   Updated: 2026/12/05 09:50:54 by kpiwan           ###   ########.fr       */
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

char	*ft_grow(char *s, size_t len, size_t *cap)
{
	char	*ptr;
	size_t	i;

	if (s && *cap >= len + BUFFER_SIZE + 1)
		return (s);
	while (*cap < len + BUFFER_SIZE + 1)
		*cap *= 2;
	ptr = malloc(*cap);
	if (!ptr)
	{
		free(s);
		return (NULL);
	}
	i = 0;
	while (s && i < len)
	{
		ptr[i] = s[i];
		i++;
	}
	free(s);
	return (ptr);
}
