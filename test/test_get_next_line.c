#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Runs with several sizes of BUFFER_SIZE: see "make test". */

static int	g_checks;
static int	g_failures;

static void	check(int is_right, const char *what)
{
	g_checks++;
	if (is_right)
		return ;
	g_failures++;
	printf("KO with BUFFER_SIZE %d: %s\n", BUFFER_SIZE, what);
}

static int	open_file_with(const char *content, size_t length)
{
	char	name[] = "/tmp/get_next_line_XXXXXX";
	int		fd;

	fd = mkstemp(name);
	unlink(name);
	if (write(fd, content, length) != (ssize_t)length)
		check(0, "cannot write the test file");
	lseek(fd, 0, SEEK_SET);
	return (fd);
}

static void	check_line(int fd, const char *expected, const char *what)
{
	char	*line;

	line = get_next_line(fd);
	if (expected)
		check(line && !strcmp(line, expected), what);
	else
		check(line == NULL, what);
	free(line);
}

static void	test_ends(void)
{
	int	fd;

	fd = open_file_with("one\n\n\ntwo", 9);
	check_line(fd, "one\n", "first line");
	check_line(fd, "\n", "empty line");
	check_line(fd, "\n", "another empty line");
	check_line(fd, "two", "last line, without a line break");
	check_line(fd, NULL, "end of the file");
	check_line(fd, NULL, "still at the end");
	close(fd);
	fd = open_file_with("", 0);
	check_line(fd, NULL, "empty file");
	close(fd);
}

static void	test_long_line(void)
{
	char	*text;
	int		fd;

	text = malloc(5002);
	memset(text, 'x', 5000);
	strcpy(text + 5000, "\n");
	fd = open_file_with(text, 5001);
	check_line(fd, text, "line of 5,000 characters");
	check_line(fd, NULL, "end after the long line");
	close(fd);
	free(text);
}

static void	test_two_files_at_once(void)
{
	int	first;
	int	second;

	first = open_file_with("a1\na2\n", 6);
	second = open_file_with("b1\nb2\n", 6);
	check_line(first, "a1\n", "two files, a1");
	check_line(second, "b1\n", "two files, b1");
	check_line(first, "a2\n", "two files, a2");
	check_line(second, "b2\n", "two files, b2");
	check_line(first, NULL, "two files, end of the first one");
	check_line(second, NULL, "two files, end of the second one");
	close(first);
	close(second);
}

/* The file stops working in the middle of a line: what was pending is freed only once. */
static void	test_errors(void)
{
	int	fd;
	int	folder;

	check_line(-1, NULL, "not a file");
	check_line(MAX_FILES, NULL, "too many files");
	fd = open_file_with("first\nhalf of the second, which is longer than a small buffer", 60);
	check_line(fd, "first\n", "line before the error");
	folder = open("/", O_RDONLY);
	dup2(folder, fd);
	check_line(fd, NULL, "reading error");
	check_line(fd, NULL, "reading error, again");
	close(folder);
	close(fd);
}

int	main(void)
{
	test_ends();
	test_long_line();
	test_two_files_at_once();
	test_errors();
	printf("BUFFER_SIZE %-8d %d checks, %d failures\n", BUFFER_SIZE, g_checks, g_failures);
	return (g_failures > 0);
}
