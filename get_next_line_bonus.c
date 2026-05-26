/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mnoorpra <mnoorpra@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 16:45:39 by mnoorpra          #+#    #+#             */
/*   Updated: 2026/05/18 16:58:59 by mnoorpra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	ft_getnewlineindex(char *s)
{
	int		i;
	int		c;

	if (!s)
		return (-1);
	i = 0;
	c = '\n';
	while (s[i] != '\0')
	{
		if ((unsigned char) s[i] == (unsigned char) c)
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_getremainder(char **src, int len)
{
	char	*res;

	res = ft_substr(*src, 0, len);
	if (!res)
	{
		ft_freeme(src);
		return (NULL);
	}
	ft_freeme(src);
	return (res);
}

char	*ft_extractline(char **src, int newlineindex)
{
	char	*res;

	res = ft_substr(*src, 0, newlineindex + 1);
	if (!res)
	{
		ft_freeme(src);
		return (NULL);
	}
	return (res);
}

char	*ft_getline(char **src)
{
	char	*temp;
	char	*res;
	int		len;
	int		newlineindex;

	if (!src || !*src)
		return (NULL);
	temp = *src;
	len = ft_strlen(temp);
	newlineindex = ft_getnewlineindex(temp);
	if (newlineindex == -1)
		return (ft_getremainder(src, len));
	res = ft_extractline(src, newlineindex);
	if (!res)
		return (NULL);
	*src = NULL;
	if (len - (newlineindex + 1) > 0)
	{
		*src = ft_substr(temp, (newlineindex + 1), (len - (newlineindex + 1)));
		if (!*src)
			return (free(temp), free(res), NULL);
	}
	free(temp);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*src[OPEN_MAX];
	char		*buffer;
	int			bytes;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (ft_freeme(&src[fd]), NULL);
	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (ft_freeme(&src[fd]), NULL);
	bytes = 1;
	while (bytes > 0 && ft_getnewlineindex(src[fd]) == -1)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
			return (free(buffer), ft_freeme(&src[fd]), NULL);
		buffer[bytes] = '\0';
		if (bytes > 0)
			src[fd] = ft_strjoin(src[fd], buffer);
		if (bytes > 0 && !src[fd])
			return (free(buffer), NULL);
	}
	free(buffer);
	if (!src[fd] || *src[fd] == '\0')
		return (ft_freeme(&src[fd]), NULL);
	return (ft_getline(&src[fd]));
}
