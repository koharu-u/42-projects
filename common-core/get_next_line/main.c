/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:32:56 by kpiwan            #+#    #+#             */
/*   Updated: 2026/09/27 10:15:45 by kpiwan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

char	*get_next_line(int fd)
{
	char	*buffer;
	char	*rtnshr;
	int		chrread;
	int		writertn;
	int		counter;
	int		index;

	buffer = (char *)calloc(2, sizeof(char));
	while (buffer[0] != '\n')
	{
		chrread = read(fd, buffer, 1);
		counter++;
	}
  index = 0;
	rtnshr = (char *)calloc(counter, sizeof(char));
	while (index < counter)
	{
		chrread = read(fd, buffer, 1);
    rtnshr[index] = buffer[0];
	}
	printf("%s", rtnshr);
	(void)chrread;
	(void)writertn;
	return (rtnshr);
}

int	main(void)
{
	int	fd;

	fd = open("touhou.txt", O_RDONLY);
	printf("%s", get_next_line(fd));
	return (0);
}
