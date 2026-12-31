/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stddef.h>

/* How many bytes are read each time. Choose another with -D BUFFER_SIZE=n. */
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

/* How many files can be half read at the same time. */
# define MAX_FILES 1024

char	*get_next_line(int fd);

size_t	count_characters(char const *text);
size_t	count_line_characters(char const *text);
char	*copy_characters(char const *text, size_t length);
char	*append_text(char *text, char const *addition);

#endif
