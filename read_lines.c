/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_lines.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Shows a file, or what arrives by the keyboard, with its lines numbered. */
int	main(int argc, char **argv)
{
	int		fd;
	int		number;
	char	*line;

	fd = STDIN_FILENO;
	if (argc > 1)
		fd = open(argv[1], O_RDONLY);
	if (fd < 0)
	{
		perror(argv[1]);
		return (1);
	}
	number = 1;
	line = get_next_line(fd);
	while (line)
	{
		printf("%3d  %s", number++, line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
