/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphic.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 17:04:26 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 17:07:40 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(t_img *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

unsigned int	my_mlx_pixel_get(t_img *data, int x, int y)
{
	char			*dst;
	unsigned int	color;

	dst = NULL;
	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	color = *(unsigned int *)dst;
	return (color);
}

void	update_minimap(t_game *game)
{
	int	i;
	int	j;
	int	x;
	int	y;
	int	color;

	i = 0;
	while (i < game->minimap.height)
	{
		j = 0;
		while (j < game->minimap.width)
		{
			x = (int)floor(game->player.posx - (11.0 / 2.0) + (double)j * (11.0
						/ (double)game->minimap.width));
			y = (int)floor(game->player.posy - (11.0 / 2.0) + (double)i * (11.0
						/ (double)game->minimap.height));
			color = get_color(game, x, y);
			my_mlx_pixel_put(&game->minimap, j, i, color);
			j++;
		}
		i++;
	}
	draw_player(game);
}

int	is_door(char c)
{
	if (c == 'D' || c == 'd' || c == 'q' || c == 'p')
		return (1);
	return (0);
}

int	get_color(t_game *game, int x, int y)
{
	int	color;

	color = 0;
	if (x < 0 || y < 0 || x >= game->map->cols || y >= game->map->rows)
		color = 0x00000000;
	else if (game->map->grid[y][x] == '1')
		color = 0x006F839D;
	else if (is_door(game->map->grid[y][x]))
		color = 0x009D826F;
	else if (game->map->grid[y][x] == '0')
		color = game->config->floor->color;
	return (color);
}
