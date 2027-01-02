/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saerramd <saerramd@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:34:04 by saerramd          #+#    #+#             */
/*   Updated: 2026/12/31 14:25:22 by saerramd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static void	copy_line(char *line, char *saved, size_t len)
{
	size_t	j;

	j = 0;
	while (j < len)
	{
		line[j] = saved[j];
		j++;
	}
	line[j] = '\0';
}

char	*extract_line(char **saved)
{
	char	*line;
	char	*rest;
	size_t	i;

	i = 0;
	while ((*saved)[i] && (*saved)[i] != '\n')
		i++;
	if ((*saved)[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	copy_line(line, *saved, i);
	rest = ft_strdup(*saved + i);
	if (!rest)
		rest = NULL;
	free(*saved);
	*saved = rest;
	return (line);
}

static int	read_file(int fd, char **saved, char *buffer)
{
	char	*temp;
	ssize_t	bytes;

	bytes = 1;
	while (((!*saved) || !ft_strchr(*saved, '\n')) && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (-1);
		buffer[bytes] = '\0';
		if (bytes > 0)
		{
			if (*saved)
				temp = ft_strjoin(*saved, buffer);
			else
				temp = ft_strjoin("", buffer);
			if (!temp)
				return (-1);
			free(*saved);
			*saved = temp;
		}
	}
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	if (read_file(fd, &saved, buffer) == -1)
	{
		free(buffer);
		return (NULL);
	}
	free(buffer);
	if (!saved || !*saved)
	{
		free(saved);
		saved = NULL;
		return (NULL);
	}
	line = extract_line(&saved);
	return (line);
}
