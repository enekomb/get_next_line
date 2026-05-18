/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 11:49:41 by emunoz            #+#    #+#             */
/*   Updated: 2023/03/18 20:38:16 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "get_next_line.c"
#include "get_next_line_utils.c"

int	main(void)
{
	int		fd;
	int		i;
	char	*line;

	line = "";
	i = 0;
	fd = open("README.md", O_RDONLY);
	while (line)
	{
		line = get_next_line(fd);
		printf("%s", line);
	}
}

/* int	main(void)
{
	int		fd;

	char	*line;

	line = "";
	fd = open("README.md", O_RDONLY);
	line = get_next_line(fd);
	printf("%s", line);
} */