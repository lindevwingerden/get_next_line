/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: lvan-win <lvan-win@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/05/04 17:04:20 by lvan-win      #+#    #+#                 */
/*   Updated: 2026/06/04 17:14:47 by lvan-win      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;

	if (!dst || !src)
		return (0);
	if (size == 0)
		return (ft_strlen((char *) src));
	i = 0;
	while (src[i] && i < size - 1)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (ft_strlen((char *) src));
}

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	destlen;
	size_t	i;
	size_t	j;

	if (!dst || !src)
		return (0);
	if (size == 0)
		return (ft_strlen((char *) src));
	destlen = ft_strlen(dst);
	i = destlen;
	j = 0;
	while (src[j] && i < size - 1)
	{
		dst[i] = src[j];
		i++;
		j++;
	}
	dst[i] = '\0';
	if (size < destlen)
		return (size + ft_strlen((char *) src));
	else
		return (destlen + ft_strlen((char *) src));
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*join;
	size_t	len;

	if (!s1)
	{
		len = ft_strlen((char *) s2) + 1;
		join = malloc(len);
		if (!join)
			return (NULL);
		ft_strlcpy(join, s2, len);
	}
	else
	{
		len = ft_strlen((char *) s1) + ft_strlen((char *) s2) + 1;
		join = malloc(len);
		if (!join)
			return (NULL);
		ft_strlcpy(join, s1, ft_strlen((char *) s1) + 1);
		ft_strlcat(join, s2, len + 1);
	}
	return (join);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (i <= ft_strlen((char *) s))
	{
		if (s[i] == (unsigned char) c)
			return ((char *) &s[i]);
		i++;
	}
	return (0);
}
