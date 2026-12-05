/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:04:56 by kpiwan            #+#    #+#             */
/*   Updated: 2026/12/05 09:58:37 by kpiwan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char *saved_buffer)
{
	char	*buff_line;
	size_t	n_line;
	size_t	i;

	if (!saved_buffer || !saved_buffer[0])
		return (NULL);
	n_line = 0;
	while (saved_buffer[n_line] && saved_buffer[n_line] != '\n')
		n_line++;
	if (saved_buffer[n_line] == '\n')
		n_line++;
	buff_line = malloc(n_line + 1);
	if (!buff_line)
		return (NULL);
	i = 0;
	while (i < n_line)
	{
		buff_line[i] = saved_buffer[i];
		i++;
	}
	buff_line[i] = '\0';
	return (buff_line);
}

static char	*update_saved(char *saved_buffer)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (saved_buffer[i] && saved_buffer[i] != '\n')
		i++;
	if (!saved_buffer[i] || !saved_buffer[i + 1])
	{
		free(saved_buffer);
		return (NULL);
	}
	i++;
	j = 0;
	while (saved_buffer[i])
		saved_buffer[j++] = saved_buffer[i++];
	saved_buffer[j] = '\0';
	return (saved_buffer);
}

static char	*free_all(char *s1, char *s2)
{
	free(s1);
	free(s2);
	s1 = NULL;
	s2 = NULL;
	return (NULL);
}

static char	*read_to_saved(int fd, char *saved_buffer)
{
	size_t	len;
	size_t	cap;
	ssize_t	bytes;

	if (ft_strchr(saved_buffer, '\n'))
		return (saved_buffer);
	len = ft_strlen(saved_buffer);
	cap = (size_t)BUFFER_SIZE + 1;
	bytes = 1;
	while (bytes > 0)
	{
		saved_buffer = ft_grow(saved_buffer, len, &cap);
		if (!saved_buffer)
			return (NULL);
		bytes = read(fd, saved_buffer + len, BUFFER_SIZE);
		if (bytes == -1)
			return (free_all(saved_buffer, NULL));
		saved_buffer[len + bytes] = '\0';
		if (ft_strchr(saved_buffer + len, '\n'))
			break ;
		len += bytes;
	}
	return (saved_buffer);
}

char	*get_next_line(int fd)
{
	static char	*saved_buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	saved_buffer = read_to_saved(fd, saved_buffer);
	if (!saved_buffer || !*saved_buffer)
	{
		saved_buffer = free_all(saved_buffer, NULL);
		return (NULL);
	}
	line = extract_line(saved_buffer);
	if (!line)
	{
		saved_buffer = free_all(saved_buffer, NULL);
		return (NULL);
	}
	saved_buffer = update_saved(saved_buffer);
	return (line);
}
