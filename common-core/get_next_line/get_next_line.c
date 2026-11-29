/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:04:56 by kpiwan            #+#    #+#             */
/*   Updated: 2026/09/27 15:55:41 by kpiwan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char	*buffer;
	char	*rtnshr;
	int		chrread;
	int		writertn;
	int		counter;

	while (buffer[0] != '\n')
	{
		chrread = read(fd, buffer, 1);
		counter++;
	}
	rtnshr = calloc(counter, sizeof(char));
	chrread = read(fd, buffer, counter);
	rtnshr = buffer;
	(void)chrread;
	(void)writertn;
	return (rtnshr);
}
