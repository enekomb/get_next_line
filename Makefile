# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#   Makefile                                             :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#   By: emunoz <emunoz@student.42.fr>                +#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#   Created: 2023/02/14 12:00:00 by emunoz              #+#    #+#             #
#   Updated: 2026/12/31 18:00:00 by emunoz             ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME		= read_lines
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -I.
BUILD		= build
SANITIZE	= -g -fsanitize=address,undefined
SOURCES		= get_next_line.c text.c
TEST_SIZES	= 1 3 42 4096 1000000

all: $(NAME)

$(NAME): read_lines.c $(SOURCES) get_next_line.h
	$(CC) $(CFLAGS) read_lines.c $(SOURCES) -o $@

test:
	@mkdir -p $(BUILD)
	@set -e; for size in $(TEST_SIZES); do \
		$(CC) $(CFLAGS) $(SANITIZE) -D BUFFER_SIZE=$$size \
			test/test_get_next_line.c $(SOURCES) -o $(BUILD)/test; \
		./$(BUILD)/test; \
	done

clean:
	rm -rf $(BUILD)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all test clean fclean re
