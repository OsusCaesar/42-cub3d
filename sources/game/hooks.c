/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 19:07:27 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 16:01:08 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	mouse_move(int x, int y, t_game *g)
{
	int		center_x;
	int		delta;
	double	rotspeed;

	y += 0;
	center_x = (g)->config->width / 2;
	delta = x - center_x;
	rotspeed = 0.02;
	rotate(g, delta * rotspeed);
	mlx_mouse_move(g->mlx, g->win, center_x, g->config->height / 2);
	return (0);
}

int	keypress(int keycode, t_game **my_game)
{
	if (keycode == ESC_KEY)
		app_close(my_game, 0);
	if (keycode == W_KEY || keycode == A_KEY || keycode == S_KEY
		|| keycode == D_KEY)
		move(keycode, (*my_game));
	if (keycode == ESP_KEY)
		doors((*my_game));
	if (keycode == LEFT_KEY || keycode == RIGHT_KEY)
		rotate_key(keycode, (*my_game));
	return (0);
}

int	x_pressed(t_game **my_game)
{
	app_close(my_game, 0);
	return (0);
}

int	game_loop(t_game *my_game)
{
	int	x;

	x = 0;
	while (x < my_game->config->width)
	{
		my_game->rc.x = x;
		rc_init(x, my_game);
		x++;
	}
	update_minimap(my_game);
	mlx_put_image_to_window(my_game->mlx, my_game->win, my_game->frame.img, 0,
		0);
	mlx_put_image_to_window(my_game->mlx, my_game->win, my_game->minimap.img,
		10, 10);
	update_timing(my_game);
	return (0);
}
