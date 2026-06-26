/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 14:50:19 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 16:11:06 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*get_next_line(int fd)
{
	static char	*end_buffer[MAX_FD];
	char		*buffer;
	char		*final_str;

	if (fd < 0 || BUFFER_SIZE < 0 || read(fd, 0, 0) < 0)
		return (ft_free_gnl(&end_buffer[fd]), NULL);
	buffer = (malloc(sizeof(char) * (BUFFER_SIZE + 1)));
	if (!buffer)
		return (NULL);
	final_str = read_line_gnl(fd, end_buffer[fd], buffer);
	ft_free_gnl(&buffer);
	if (!final_str)
		return (ft_free_gnl(&end_buffer[fd]), end_buffer[fd] = NULL);
	end_buffer[fd] = ft_line_to_end_buf_gnl(&final_str);
	return (final_str);
}

char	*read_line_gnl(int fd, char *end_buffer, char *buffer)
{
	int		i_read;
	char	*temporary;

	i_read = 1;
	while (i_read > 0)
	{
		i_read = read(fd, buffer, BUFFER_SIZE);
		if (i_read == -1)
			return (NULL);
		else if (i_read == 0)
			break ;
		buffer[i_read] = '\0';
		if (!end_buffer)
			end_buffer = ft_strdup_gnl("");
		if (end_buffer == NULL)
			return (NULL);
		temporary = end_buffer;
		end_buffer = ft_strjoin_gnl(temporary, buffer);
		if (!end_buffer)
			return (ft_free_gnl(&temporary), NULL);
		ft_free_gnl(&temporary);
		if (ft_strchr_gnl(buffer, '\n'))
			break ;
	}
	return (end_buffer);
}

char	*ft_line_to_end_buf_gnl(char **final_str)
{
	char	*new_end_buf;
	char	*new_final_str;
	int		i;

	i = 0;
	while ((*final_str && (*final_str)[i] != '\n' && (*final_str)[i] != '\0'))
		i++;
	if (!*final_str || (*final_str)[i] == '\0' || (*final_str)[i + 1] == '\0')
		return (NULL);
	new_end_buf = ft_substr_gnl(*final_str, (i + 1), ft_strlen_gnl(*final_str)
			- (i));
	if (!new_end_buf)
		return (ft_free_gnl(final_str), *final_str = NULL);
	new_final_str = ft_substr_gnl(*final_str, 0, i + 1);
	if (!new_final_str)
		return (ft_free_gnl(&new_end_buf), new_end_buf = NULL);
	ft_free_gnl(final_str);
	*final_str = new_final_str;
	return (new_end_buf);
}

size_t	ft_strlen_gnl(const char *s)
{
	int	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

char	*ft_free_gnl(char **str)
{
	if (str && *str)
	{
		free(*str);
		*str = NULL;
	}
	return (*str);
}
