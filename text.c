/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>

size_t	count_characters(char const *text)
{
	size_t	length;

	length = 0;
	while (text && text[length])
		length++;
	return (length);
}

/* The line break counts too, if there is one. */
size_t	count_line_characters(char const *text)
{
	size_t	length;

	length = 0;
	while (text && text[length] && text[length] != '\n')
		length++;
	if (text && text[length] == '\n')
		length++;
	return (length);
}

char	*copy_characters(char const *text, size_t length)
{
	char	*copy;
	size_t	i;

	copy = malloc(length + 1);
	if (!copy)
		return (NULL);
	i = 0;
	while (i < length)
	{
		copy[i] = text[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

/* The first text can be missing, and it is always freed. */
char	*append_text(char *text, char const *addition)
{
	char	*joined;
	size_t	length;
	size_t	i;

	joined = malloc(count_characters(text) + count_characters(addition) + 1);
	if (joined)
	{
		length = 0;
		while (text && text[length])
		{
			joined[length] = text[length];
			length++;
		}
		i = 0;
		while (addition[i])
			joined[length++] = addition[i++];
		joined[length] = '\0';
	}
	free(text);
	return (joined);
}
