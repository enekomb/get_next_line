/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

static int	has_whole_line(char const *text)
{
	size_t	length;

	length = count_line_characters(text);
	return (length > 0 && text[length - 1] == '\n');
}

/* Adds pieces of the file to what was pending until there is a whole line,
** or until the file ends. If something fails, nothing is kept. */
static char	*read_until_line_ends(int fd, char *pending)
{
	char	*buffer;
	ssize_t	bytes;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	bytes = -1;
	if (buffer)
		bytes = 1;
	while (bytes > 0 && !has_whole_line(pending))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		pending = append_text(pending, buffer);
		if (!pending)
			bytes = -1;
	}
	free(buffer);
	if (bytes >= 0)
		return (pending);
	free(pending);
	return (NULL);
}

/* What has been read after the line stays here for the next call. */
char	*get_next_line(int fd)
{
	static char	*pending[MAX_FILES];
	char		*text;
	char		*line;
	size_t		length;

	if (fd < 0 || fd >= MAX_FILES || BUFFER_SIZE <= 0)
		return (NULL);
	text = read_until_line_ends(fd, pending[fd]);
	pending[fd] = NULL;
	if (!text)
		return (NULL);
	length = count_line_characters(text);
	line = copy_characters(text, length);
	if (line && text[length])
		pending[fd] = copy_characters(text + length,
				count_characters(text + length));
	free(text);
	return (line);
}
