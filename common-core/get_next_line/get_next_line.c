/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:04:56 by kpiwan            #+#    #+#             */
/*   Updated: 2026/11/29 18:44:29 by kpiwan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *saved_buffer)
{
	char	*buff_line;
	int		n_line;
	int		i;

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

char	*update_saved(char *saved_buffer)
{
	int		i;
	int		j;
	char	*new_saved;

	i = 0;
	while (saved_buffer[i] && saved_buffer[i] != '\n')
		i++;
	if (!saved_buffer[i] || !saved_buffer[i + 1])
	{
		free(saved_buffer);
		return (NULL);
	}
	new_saved = malloc(ft_strlen(saved_buffer) - i);
	if (!new_saved)
	{
		free(saved_buffer);
		return (NULL);
	}
	i++;
	j = 0;
	while (saved_buffer[i])
		new_saved[j++] = saved_buffer[i++];
	new_saved[j] = '\0';
	free(saved_buffer);
	return (new_saved);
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
	char	*buffer;
	ssize_t	bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free_all(NULL, saved_buffer));
	while (!ft_strchr(saved_buffer, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
			return (free_all(buffer, saved_buffer));
		if (bytes == 0)
			break ;
		buffer[bytes] = '\0';
		saved_buffer = ft_strjoin(saved_buffer, buffer);
		if (!saved_buffer)
			return (free_all(buffer, NULL));
	}
	free(buffer);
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
