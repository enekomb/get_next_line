/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 11:49:35 by emunoz            #+#    #+#             */
/*   Updated: 2023/02/13 16:12:54 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_line(char *line)
{
	size_t	i;
	char	*aux;

	i = 0;
	while (line[i] != '\n' && line[i] != '\0')
		i++;
	if (line[i] == '\0')
		return (0);
	aux = ft_substr(line, i + 1, ft_strlen(line) - i);
	if (*aux == '\0')
	{
		free(aux);
		aux = NULL;
	}
	line[i + 1] = '\0';
	return (aux);
}

static char	*ft_read(int fd, char *buff, char *tmp)
{
	char	*aux;
	int		bytes;

	bytes = 1;
	while (bytes != 0)
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes == -1)
			return (0);
		else if (bytes == 0)
			break ;
		buff[bytes] = '\0';
		if (!tmp)
			tmp = ft_strdup("");
		aux = tmp;
		tmp = ft_strjoin(aux, buff);
		free (aux);
		aux = NULL;
		if (ft_strchr(buff, '\n'))
			break ;
	}
	return (tmp);
}

char	*get_next_line(int fd)
{
	char		*buff;
	char		*line;
	static char	*tmp;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (0);
	buff = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buff)
		return (0);
	line = ft_read(fd, buff, tmp);
	free(buff);
	buff = NULL;
	if (!line)
	{
		free(tmp);
		tmp = NULL;
		return (0);
	}
	tmp = ft_line(line);
	return (line);
}
