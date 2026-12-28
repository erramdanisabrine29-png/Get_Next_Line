/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saerramd <saerramd@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:34:04 by saerramd          #+#    #+#             */
/*   Updated: 2026/12/18 12:51:14 by saerramd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*copy_line(char *saved, size_t len)
{
	char	*line;
	size_t	i;

	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = saved[i];
		i++;
	}
	line[i] = '\0';
	return (line);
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
	line = copy_line(*saved, i);
	if (!line)
		return (NULL);
	rest = ft_strdup(*saved + i);
	if (!rest)
	{
		free(line);
		return (NULL);
	}
	free(*saved);
	*saved = rest;
	return (line);
}

static int	read_file(int fd, char **saved, char *buffer)
{
	char	*temp;
	ssize_t	bytes;

	bytes = 1;
	while (!ft_strchr(*saved, '\n') && bytes > 0)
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

static void	clear_saved(char **saved)
{
	free(*saved);
	*saved = NULL;
}

char	*get_next_line(int fd)
{
	static char	*saved[OPEN_MAX];
	char		*buffer;
	char		*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	if (!saved[fd])
		saved[fd] = ft_strdup("");
	if (!saved[fd])
		return (free(buffer), NULL);
	if (read_file(fd, &saved[fd], buffer) == -1)
		return (free(buffer), clear_saved(&saved[fd]), NULL);
	free(buffer);
	if (!saved[fd] || !*saved[fd])
		return (clear_saved(&saved[fd]), NULL);
	line = extract_line(&saved[fd]);
	return (line);
}
