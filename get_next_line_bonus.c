/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/02 15:28:05 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/04 21:35:15 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_extract_line(char *str)
{
	char	*line;
	char	*ptr_str;
	char	*ptr_line;
	size_t	len;

	if (!str || *str == '\0')
		return (NULL);
	ptr_str = str;
	while (*ptr_str != '\0' && *ptr_str != '\n')
		ptr_str++;
	len = ptr_str - str;
	if (*ptr_str == '\n')
		len++;
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	ptr_str = str;
	ptr_line = line;
	while (len > 0)
	{
		*ptr_line++ = *ptr_str++;
		len--;
	}
	*ptr_line = '\0';
	return (line);
}

char	*read_loop(int fd, char *str, char *buffer)
{
	ssize_t	bytes_read;
	char	*temp;
	size_t	str_len;

	str_len = ft_strlen(str);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(buffer), free(str), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(str, buffer, &str_len, bytes_read);
		free(str);
		str = temp;
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (free(buffer), str);
}

char	*ft_read(int fd, char *str)
{
	char	*buffer;

	if (ft_strchr(str, '\n'))
		return (str);
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	return (read_loop(fd, str, buffer));
}

char	*get_rest(char *str)
{
	char	*new;
	char	*walker;
	size_t	i;

	i = 0;
	while (str[i] != '\n' && str[i] != '\0')
		i++;
	if (str[i] == '\0' || str[i + 1] == '\0')
		return (free(str), NULL);
	i++;
	walker = &str[i];
	while (*walker)
		walker++;
	new = malloc(sizeof(char) * ((walker - &str[i]) + 1));
	if (!new)
		return (free(str), NULL);
	walker = new;
	while (str[i])
		*walker++ = str[i++];
	*walker = '\0';
	free(str);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*str[1024];
	char		*next_line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		if (fd >= 0 && fd < 1024 && str[fd])
		{
			free(str[fd]);
			str[fd] = NULL;
		}
		return (NULL);
	}
	str[fd] = ft_read(fd, str[fd]);
	if (!str[fd])
		return (NULL);
	next_line = ft_extract_line(str[fd]);
	if (!next_line)
	{
		free(str[fd]);
		str[fd] = NULL;
		return (NULL);
	}
	str[fd] = get_rest(str[fd]);
	return (next_line);
}
