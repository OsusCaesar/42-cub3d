/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 19:34:09 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 18:35:32 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rc_init(int x, t_game *my_game)
{
	double	camerax;
	double	deltadist[2];

	camerax = 2 * x / (double)my_game->config->width - 1;
	my_game->rc.raydir[0] = my_game->player.dirx + my_game->player.camx
		* camerax;
	my_game->rc.raydir[1] = my_game->player.diry + my_game->player.camy
		* camerax;
	my_game->rc.mapx = (int)my_game->player.posx;
	my_game->rc.mapy = (int)my_game->player.posy;
	if (my_game->rc.raydir[0] == 0)
		deltadist[0] = 1e30;
	else
		deltadist[0] = fabs(1 / my_game->rc.raydir[0]);
	if (my_game->rc.raydir[1] == 0)
		deltadist[1] = 1e30;
	else
		deltadist[1] = fabs(1 / my_game->rc.raydir[1]);
	rc_pre_dda(my_game, my_game->rc.raydir, deltadist);
}

int	get_tex_x(t_game *g, double perpwalldist, int tex_width)
{
	double	wallx;

	if (is_horizontal_hit(g->rc.side))
		wallx = g->player.posy + perpwalldist * g->rc.raydir[1];
	else
		wallx = g->player.posx + perpwalldist * g->rc.raydir[0];
	wallx -= floor(wallx);
	return ((int)(wallx * (double)tex_width));
}

void	rc_drawline(t_game *my_game, double sideDist[2], double deltadist[2])
{
	int		lineheight;
	int		draw[2];
	double	perpwalldist;
	t_img	*tex;

	if (is_horizontal_hit(my_game->rc.side))
		perpwalldist = (sideDist[0] - deltadist[0]);
	else
		perpwalldist = (sideDist[1] - deltadist[1]);
	lineheight = (int)(my_game->config->height / perpwalldist);
	draw[0] = -lineheight / 2 + my_game->config->height / 2;
	if (draw[0] < 0)
		draw[0] = 0;
	draw[1] = lineheight / 2 + my_game->config->height / 2;
	if (draw[1] >= my_game->config->height)
		draw[1] = my_game->config->height - 1;
	tex = get_texture(my_game, my_game->rc.side);
	my_game->rc.tex_x = get_tex_x(my_game, perpwalldist, tex->width);
	if (is_inverted(my_game->rc.side))
		my_game->rc.tex_x = tex->width - my_game->rc.tex_x - 1;
	my_game->rc.step = 1.0 * tex->height / lineheight;
	my_game->rc.texpos = (draw[0] - my_game->config->height / 2 + lineheight
			/ 2) * my_game->rc.step;
	draw_vert_line(my_game, draw[0], draw[1], tex);
}
