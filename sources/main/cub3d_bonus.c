/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 16:34:08 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 17:36:37 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>

int	main(int argc, char **argv)
{
	t_game	*g;

	if (argc != 2)
		return (ft_putendl_fd("Error: bad arguments", 2), 1);
	g = malloc(sizeof(t_game));
	if (!g)
		return (1);
	if (!init_game(g))
		return (1);
	if (parse_file(argv[1], &g))
		return (destroy_images(g), free_game(&g), 1);
	g->mlx = mlx_init();
	if (!g->mlx || get_img(g))
		return (app_close(&g, 1), 1);
	g->win = mlx_new_window(g->mlx, g->config->width, g->config->height,
			"Cub3D");
	mlx_mouse_hide(g->mlx, g->win);
	mlx_mouse_move(g->mlx, g->win, g->config->width / 2, g->config->height / 2);
	mlx_hook(g->win, 2, 1L << 0, keypress, &g);
	mlx_hook(g->win, 6, 1L << 6, mouse_move, g);
	mlx_hook(g->win, 17, 1L << 0, x_pressed, &g);
	mlx_loop_hook(g->mlx, game_loop, g);
	mlx_loop(g->mlx);
	return (0);
}
