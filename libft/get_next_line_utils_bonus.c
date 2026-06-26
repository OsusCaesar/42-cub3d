/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 10:41:53 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 16:11:12 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup_gnl(const char *s)
{
	char	*dup;
	int		i;

	i = 0;
	dup = malloc(ft_strlen_gnl(s) + 1);
	if (!dup)
		return (NULL);
	while (s[i])
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

char	*ft_strchr_gnl(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if (s[i] == (char)c)
		return ((char *)&s[i]);
	else
		return (NULL);
}

char	*ft_substr_gnl(char const *final_str, unsigned int start,
		size_t len)
{
	char	*extract;
	size_t	i;

	i = 0;
	if (!final_str)
		return (NULL);
	if (ft_strlen_gnl(final_str) < start)
		return (NULL);
	if (len > ft_strlen_gnl(final_str + start))
		len = ft_strlen_gnl(final_str + start);
	extract = (char *)malloc(sizeof(char) * len + 1);
	if (!extract)
		return (NULL);
	while (i < len)
	{
		extract[i] = final_str[start + i];
		i++;
	}
	extract[i] = '\0';
	return (extract);
}

char	*ft_strjoin_gnl(char const *s1, char const *s2)
{
	char	*new_string;
	size_t	i;

	i = ft_strlen_gnl(s1) + ft_strlen_gnl(s2);
	new_string = (char *)malloc(sizeof(char) * i + 1);
	if (!new_string)
		return (NULL);
	ft_memcpy_gnl(new_string, s1, ft_strlen_gnl(s1) + 1);
	ft_memcpy_gnl(new_string + ft_strlen_gnl(s1), s2, ft_strlen_gnl(s2) + 1);
	return (new_string);
}

void	*ft_memcpy_gnl(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*buffer;
	unsigned char	*buffer_src;

	i = 0;
	if (dest == (void *)0 && src == (void *)0)
		return (dest);
	buffer = (unsigned char *)dest;
	buffer_src = (unsigned char *)src;
	while (i < n)
	{
		buffer[i] = buffer_src[i];
		i++;
	}
	return (buffer);
}
