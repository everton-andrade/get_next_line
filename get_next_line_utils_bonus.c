/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eguedes- <eguedes-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/02 12:02:24 by eguedes-          #+#    #+#             */
/*   Updated: 2026/06/04 21:22:48 by eguedes-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	const char	*ptr;

	if (!str)
		return (0);
	ptr = str;
	while (*ptr)
		ptr++;
	return (ptr - str);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s != (char)c)
	{
		if (*s == '\0')
			return (NULL);
		s++;
	}
	return ((char *)s);
}

char	*ft_strjoin(char *s1, char *s2, size_t *len1, ssize_t len2)
{
	char	*new;
	char	*walker;
	size_t	i;

	new = malloc(sizeof(char) * (*len1 + len2 + 1));
	if (!new)
		return (NULL);
	walker = new;
	i = *len1;
	if (s1)
		while (i--)
			*walker++ = *s1++;
	if (s2)
		while (*s2)
			*walker++ = *s2++;
	*walker = '\0';
	*len1 += len2;
	return (new);
}
