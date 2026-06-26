/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_dda.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 19:34:09 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 19:08:41 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rc_pre_dda(t_game *my_game, double raydir[2], double deltadist[2])
{
	int		step[2];
	double	sidedist[2];

	if (raydir[0] < 0)
		sidedist[0] = (my_game->player.posx - my_game->rc.mapx) * deltadist[0];
	else
		sidedist[0] = (my_game->rc.mapx + 1.0 - my_game->player.posx)
			* deltadist[0];
	if (raydir[1] < 0)
		sidedist[1] = (my_game->player.posy - my_game->rc.mapy) * deltadist[1];
	else
		sidedist[1] = (my_game->rc.mapy + 1.0 - my_game->player.posy)
			* deltadist[1];
	step[0] = (raydir[0] > 0) - (raydir[0] < 0);
	step[1] = (raydir[1] > 0) - (raydir[1] < 0);
	rc_dda(my_game, step, sidedist, deltadist);
}

int	is_hit(t_game *game, int y, int x)
{
	char	c;

	c = game->map->grid[y][x];
	if (c == '1')
		return (1);
	if (c != 'D' && c != 'd' && c != 'q')
		return (0);
	if (c == 'D')
		game->config->tex_dor_img = game->config->tex_dor0_img;
	if (c == 'd')
		game->config->tex_dor_img = game->config->tex_dor1_img;
	if (c == 'q')
		game->config->tex_dor_img = game->config->tex_dor2_img;
	game->rc.side *= 3;
	return (1);
}

void	rc_dda(t_game *g, int step[2], double sidedist[2], double deltadist[2])
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		if (sidedist[0] < sidedist[1])
		{
			sidedist[0] += deltadist[0];
			g->rc.mapx += step[0];
			g->rc.side = step[0];
		}
		else
		{
			sidedist[1] += deltadist[1];
			g->rc.mapy += step[1];
			g->rc.side = step[1] * 2;
		}
		if (is_hit(g, g->rc.mapy, g->rc.mapx))
			hit = 1;
	}
	rc_drawline(g, sidedist, deltadist);
}
