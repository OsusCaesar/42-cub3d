/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphic_draw.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 17:04:26 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 19:08:48 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_vert_line(t_game *my_game, int drawStart, int drawEnd, t_img *tex)
{
	int	i;
	int	texy;

	i = 0;
	while (i < my_game->config->height)
	{
		if (i < drawStart)
			my_mlx_pixel_put(&my_game->frame, my_game->rc.x, i,
				my_game->config->ceiling->color);
		else if (i < drawEnd)
		{
			texy = (int)my_game->rc.texpos & (tex->height - 1);
			my_game->rc.texpos += my_game->rc.step;
			my_mlx_pixel_put(&my_game->frame, my_game->rc.x, i,
				my_mlx_pixel_get(tex, my_game->rc.tex_x, texy));
		}
		else
			my_mlx_pixel_put(&my_game->frame, my_game->rc.x, i,
				my_game->config->floor->color);
		i++;
	}
}

void	draw_player(t_game *game)
{
	int	start_p[2];
	int	end_p[2];

	start_p[0] = game->minimap.width / 2;
	start_p[1] = game->minimap.height / 2;
	end_p[0] = game->minimap.width / 2 + (game->player.dirx * 10);
	end_p[1] = game->minimap.height / 2 + (game->player.diry * 10);
	draw_line(&game->minimap, start_p, end_p, 0x00FF0000);
}

void	set_side(int side[2], int start[2], int end[2])
{
	if (start[0] < end[0])
		side[0] = 1;
	else
		side[0] = -1;
	if (start[1] < end[1])
		side[1] = 1;
	else
		side[1] = -1;
}

void	draw_line(t_img *img, int start[2], int end[2], int color)
{
	int	dist[2];
	int	side[2];
	int	err[2];

	dist[0] = abs(end[0] - start[0]);
	dist[1] = -abs(end[1] - start[1]);
	set_side(side, start, end);
	err[0] = dist[0] + dist[1];
	while (1)
	{
		my_mlx_pixel_put(img, start[0], start[1], color);
		if (start[0] == end[0] && start[1] == end[1])
			break ;
		err[1] = 2 * err[0];
		if (err[1] >= dist[1])
		{
			err[0] += dist[1];
			start[0] += side[0];
		}
		if (err[1] <= dist[0])
		{
			err[0] += dist[0];
			start[1] += side[1];
		}
	}
}
