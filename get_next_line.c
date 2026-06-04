/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: lvan-win <lvan-win@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/05/04 17:04:57 by lvan-win      #+#    #+#                 */
/*   Updated: 2026/05/04 17:04:57 by lvan-win      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*return_null(char **leftover, char *buffer)
{
	if (*leftover)
	{
		free(*leftover);
		*leftover = NULL;
	}
	free(buffer);
	return (NULL);
}

char	*return_leftover(char **leftover, char *buffer)
{
	char	*new_leftover;

	new_leftover = *leftover;
	*leftover = NULL;
	free(buffer);
	return (new_leftover);
}

char	*split_new_line(char *str)
{
	char	*leftover;
	size_t	i;
	size_t	len;

	i = 0;
	while (i <= ft_strlen(str))
	{
		if (str[i] == '\n')
		{
			len = ft_strlen(&str[i + 1]) + 1;
			if (len == 1)
				return (NULL);
			leftover = malloc(len);
			if (!leftover)
				return (NULL);
			ft_strlcpy(leftover, &str[i + 1], len);
			str[i + 1] = '\0';
			return (leftover);
		}
		i++;
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*leftover;
	char		*buffer;
	char		*new;
	ssize_t		n;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	n = read(fd, buffer, BUFFER_SIZE);
	if (n == -1 || (n == 0 && leftover == NULL))
		return (return_null(&leftover, buffer));
	if (n == 0 && ft_strchr(leftover, '\n') == 0)
		return (return_leftover(&leftover, buffer));
	buffer[n] = '\0';
	new = ft_strjoin(leftover, buffer);
	free(leftover);
	free(buffer);
	if (ft_strchr(new, '\n') != 0)
	{
		leftover = split_new_line(new);
		return (new);
	}
	leftover = new;
	return (get_next_line(fd));
}
