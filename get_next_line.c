#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>//
#include <stdio.h>//

static char *line;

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

	if (!s1 || !s2)
		return (NULL);
	len = ft_strlen((char *) s1) + ft_strlen((char *) s2);
	join = malloc(len + 1);
	if (!join)
		return (NULL);
	ft_strlcpy(join, s1, ft_strlen((char *) s1) + 1);
	ft_strlcat(join, s2, len + 1);
	return (join);
}

char	*ft_strdup(const char *s)
{
	char	*dup;

	if (!s)
		return (NULL);
	dup = malloc(ft_strlen((char *) s) + 1);
	if (!dup)
		return (NULL);
	ft_strlcpy(dup, s, ft_strlen((char *) s) + 1);
	return (dup);
}

char *get_next_line(int fd)
{
    char    *buffer;
    char    *new;
    ssize_t n;
    int     i;//nog andere namen geven, duidelijker

    line = malloc(1);
    line[0] = '\0';
    i = 2;
    while (i == 2)
    {
        buffer = malloc(2);
        if (!buffer)
            return (NULL);
        n = read(fd, buffer, 1);
        if (n == -1)
            return (NULL);
        buffer[1] = '\0';
        if (buffer[0] == '\n')
            i = 1;
        if (n == 0)
        {
            free(buffer);
            return (line);
        }
        new = ft_strjoin(line, buffer);
        free(line);
        line = ft_strdup(new);
        free(new);
        free(buffer);
        if (i == 1)
            return (line);
    }
}

int main(void)
{
    int fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    printf("%s", get_next_line(fd));
    return (0);
}
