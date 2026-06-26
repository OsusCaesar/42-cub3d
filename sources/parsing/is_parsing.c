/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 18:43:58 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 14:09:34 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_all_texture(t_game *g)
{
	return (!g->config->tex_no || !g->config->tex_so || !g->config->tex_we
		|| !g->config->tex_ea);
}

int	is_all_color(t_game *g)
{
	return (g->config->ceiling->r == -1 || g->config->ceiling->g == -1
		|| g->config->ceiling->b == -1 || g->config->floor->r == -1
		|| g->config->floor->g == -1 || g->config->floor->b == -1);
}

int	is_valid_rgb(char *r_str, char *g_str, char *b_str)
{
	int	i;

	i = 0;
	if (!r_str || !g_str || !b_str)
		return (1);
	while (r_str[i])
		if (!ft_isdigit(r_str[i++]) || i > 3)
			return (1);
	i = 0;
	while (g_str[i])
		if (!ft_isdigit(g_str[i++]) || i > 3)
			return (1);
	i = 0;
	while (b_str[i])
		if (!ft_isdigit(b_str[i++]) || i > 3)
			return (1);
	return (0);
}

int	is_grid(char *line, int *parsed_map)
{
	int	i;

	i = 0;
	while (line[i] == ' ')
		i++;
	if (line[i] != '1' && line[i] != '0')
		return (0);
	if (parsed_map != NULL)
		*parsed_map = 1;
	return (1);
}

int	is_good_rgb_str(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '\n')
	{
		if (str[i] != ' ' && str[i] != ',' && !ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}
