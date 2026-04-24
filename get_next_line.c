/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgumberi <mgumberi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 12:23:46 by mgumberi          #+#    #+#             */
/*   Updated: 2025/12/11 14:51:27 by mgumberi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

static char	*read_and_stash(int fd, char *stash)
{
	ssize_t	rd;
	char	buffer[BUFFER_SIZE + 1];

	rd = 1;
	while (!contains_nl(stash) && rd > 0)
	{
		rd = read(fd, buffer, BUFFER_SIZE);
		if (rd < 0)
		{
			free(stash);
			return (NULL);
		}
		buffer[rd] = '\0';
		if (rd > 0)
		{
			stash = str_join(stash, buffer);
			if (!stash)
				return (NULL);
		}
	}
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_and_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	stash = update_stash(stash);
	return (line);
}

char	*extract_line(const char *s)
{
	int		i;
	char	*line;

	if (!s || !s[0])
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	line = malloc(i + 2);
	if (!line)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
	{
		line[i] = s[i];
		i++;
	}
	if (s[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*update_stash(char *s)
{
	int		i;
	char	*new_stash;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (!s[i])
	{
		free(s);
		return (NULL);
	}
	new_stash = malloc(ft_strlen(s) - i);
	if (!new_stash)
		return (NULL);
	i++;
	ft_strcpy(new_stash, s + i);
	free(s);
	return (new_stash);
}

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("1char.txt", O_RDONLY);
// 	if (fd == -1)
// 		return (1);
// 	line = get_next_line(fd);
// 	while (line != NULL)
// 	{
// 		printf("%s", line);
// 		if (line[ft_strlen(line) - 1] != '\n')
// 			printf("\n");
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	close(fd);
// 	return (0);
// }

// int main(int argc, char **argv)
// {
//     int fd;

//     if (argc == 2)
//     {
//         fd = open(argv[1], O_RDONLY);
//         if (fd == -1)
//         {
//             return (1);
//         }
//     }
//     else
//     {
//         // No file → read from standard input
//         fd = STDIN_FILENO;
//     }

//     char *line = get_next_line(fd);

//     if (line != NULL)
//     {
//         printf("%s", line);
//         free(line);
//     }

//     if (argc == 2)
//         close(fd);

//     return 0;
// }
