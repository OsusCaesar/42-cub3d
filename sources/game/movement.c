/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 12:23:47 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 19:56:25 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_empty_square(t_game *my_game, int y, int x)
{
	if (x < 0 || y < 0 || x >= my_game->map->cols || y >= my_game->map->rows)
		return (0);
	return (my_game->map->grid[y][x] == '0' || my_game->map->grid[y][x] == 'p');
}

void	move(int keycode, t_game *g)
{
	double	new_x;
	double	new_y;
	double	ms;

	ms = g->player.movespeed;
	if (keycode == W_KEY || keycode == S_KEY)
	{
		new_x = g->player.posx + g->player.dirx * ms * ((keycode - 117) / 2.0);
		new_y = g->player.posy + g->player.diry * ms * ((keycode - 117) / 2.0);
	}
	else
	{
		new_x = g->player.posx + g->player.camx * ms * ((keycode - 98.5) / 1.5);
		new_y = g->player.posy + g->player.camy * ms * ((keycode - 98.5) / 1.5);
	}
	if (is_empty_square(g, (int)g->player.posy, (int)new_x))
		g->player.posx = new_x;
	if (is_empty_square(g, (int)new_y, (int)g->player.posx))
		g->player.posy = new_y;
}

void	rotate_key(int keycode, t_game *my_game)
{
	if (keycode == RIGHT_KEY)
	{
		rotate(my_game, 1.0);
	}
	else if (keycode == LEFT_KEY)
	{
		rotate(my_game, -1.0);
	}
}

void	rotate(t_game *my_game, double rot)
{
	double	old_dir_x;
	double	old_plane_x;

	if (!my_game || !my_game->mlx || !my_game->win || !my_game->config)
		return ;
	old_dir_x = my_game->player.dirx;
	my_game->player.dirx = my_game->player.dirx * cos(my_game->player.rotspeed
			* rot) - my_game->player.diry * sin(my_game->player.rotspeed * rot);
	my_game->player.diry = old_dir_x * sin(my_game->player.rotspeed * rot)
		+ my_game->player.diry * cos(my_game->player.rotspeed * rot);
	old_plane_x = my_game->player.camx;
	my_game->player.camx = my_game->player.camx * cos(my_game->player.rotspeed
			* rot) - my_game->player.camy * sin(my_game->player.rotspeed * rot);
	my_game->player.camy = old_plane_x * sin(my_game->player.rotspeed * rot)
		+ my_game->player.camy * cos(my_game->player.rotspeed * rot);
}
