/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:32:56 by kpiwan            #+#    #+#             */
/*   Updated: 2026/09/27 09:44:52 by kpiwan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*buffer;
	int		chrread;
	int		writertn;

	buffer = (char *)calloc(2, sizeof(char));
	fd = open("touhou.txt", O_RDONLY);
	while (buffer[0] != '\n')
	{
		chrread = read(fd, buffer, 1);
		writertn = write(1, buffer, 1);
	}
	(void)chrread;
	(void)writertn;
  free(buffer);
	return (0);
}
