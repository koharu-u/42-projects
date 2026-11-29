/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpiwan <kpiwan@student.42bangkok.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 20:04:56 by kpiwan            #+#    #+#             */
/*   Updated: 2026/09/20 21:03:59 by kpiwan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>

// Don't forget to remove!
#include <stdio.h>

char *get_next_line(int fd) {
  static char *buffer;
  int bytes;

  buffer = (char *)malloc(BUFFER_SIZE + 1);
  bytes = read(fd, buffer, BUFFER_SIZE);

  printf("Buffer -> %i \n", bytes);
  printf("--------------- \nFile Content :\n%s\n", buffer);
  free(buffer);
  return (NULL);
}

// Don't forget to remove!
#include <fcntl.h>

int main() {
  int fd;
  fd = open("cirno.fumo", O_RDONLY);
  get_next_line(fd);
  get_next_line(fd);
  return (0);
}
