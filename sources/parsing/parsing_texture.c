/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_texture.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 18:47:36 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/12 21:00:41 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parse_texture_direction(char *line, char **texture)
{
	int	i;

	i = 2;
	if (*texture)
		return (1);
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	*texture = ft_strdup(line + i);
	if (!*texture)
		return (1);
	(*texture)[ft_strlen(*texture) - 1] = '\0';
	if (!ft_strnstr(*texture + ft_strlen(*texture) - 4, ".xpm", 4))
		return (1);
	return (0);
}

int	parse_texture(t_game *my_game, char *line)
{
	int	i;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (!ft_strncmp(&line[i], "NO ", 3))
		return (parse_texture_direction(&line[i], &my_game->config->tex_no));
	else if (!ft_strncmp(&line[i], "SO ", 3))
		return (parse_texture_direction(&line[i], &my_game->config->tex_so));
	else if (!ft_strncmp(&line[i], "WE ", 3))
		return (parse_texture_direction(&line[i], &my_game->config->tex_we));
	else if (!ft_strncmp(&line[i], "EA ", 3))
		return (parse_texture_direction(&line[i], &my_game->config->tex_ea));
	else if (!ft_strncmp(&line[i], "D0 ", 3))
		return (parse_texture_direction(&line[i], &my_game->config->tex_dor0));
	else if (!ft_strncmp(&line[i], "D1 ", 3))
		return (parse_texture_direction(&line[i], &my_game->config->tex_dor1));
	else if (!ft_strncmp(&line[i], "D2 ", 3))
		return (parse_texture_direction(line, &my_game->config->tex_dor2));
	return (0);
}
