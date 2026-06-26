/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 17:20:11 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 16:40:09 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_game(t_game **game)
{
	t_game	*g;

	if (!game || !*game)
		return ;
	g = *game;
	if (g->config)
		free_config(&g->config);
	if (g->map)
		free_tmap(&g->map);
	free(g);
	*game = NULL;
}

void	free_game_init(t_game *game)
{
	if (game->map)
	{
		free(game->map);
		game->map = NULL;
	}
	if (game->config)
	{
		if (game->config->floor)
		{
			free(game->config->floor);
			game->config->floor = NULL;
		}
		if (game->config->ceiling)
		{
			free(game->config->ceiling);
			game->config->ceiling = NULL;
		}
		free(game->config);
		game->config = NULL;
	}
}

void	destroy_images(t_game *game)
{
	if (game->frame.img)
		mlx_destroy_image(game->mlx, game->frame.img);
	if (game->minimap.img)
		mlx_destroy_image(game->mlx, game->minimap.img);
	if (game->config->tex_no_img.img)
		mlx_destroy_image(game->mlx, game->config->tex_no_img.img);
	if (game->config->tex_so_img.img)
		mlx_destroy_image(game->mlx, game->config->tex_so_img.img);
	if (game->config->tex_we_img.img)
		mlx_destroy_image(game->mlx, game->config->tex_we_img.img);
	if (game->config->tex_ea_img.img)
		mlx_destroy_image(game->mlx, game->config->tex_ea_img.img);
	if (game->config->tex_dor0_img.img)
		mlx_destroy_image(game->mlx, game->config->tex_dor0_img.img);
	if (game->config->tex_dor1_img.img)
		mlx_destroy_image(game->mlx, game->config->tex_dor1_img.img);
	if (game->config->tex_dor2_img.img)
		mlx_destroy_image(game->mlx, game->config->tex_dor2_img.img);
}

void	app_close(t_game **my_game, int status)
{
	if ((*my_game)->mlx)
	{
		if ((*my_game)->win)
			mlx_mouse_show((*my_game)->mlx, (*my_game)->win);
		destroy_images(*my_game);
		if ((*my_game)->win)
			mlx_destroy_window((*my_game)->mlx, (*my_game)->win);
		mlx_destroy_display((*my_game)->mlx);
		free((*my_game)->mlx);
	}
	free_game(my_game);
	exit(status);
}
