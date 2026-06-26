/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_structs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 15:21:46 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 19:13:10 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_img(t_img *img)
{
	img->img = NULL;
	img->addr = NULL;
	img->bits_per_pixel = 0;
	img->line_length = 0;
	img->endian = 0;
	img->width = 0;
	img->height = 0;
	img->status = 0;
}

void	init_map(t_game *new_game)
{
	new_game->map->grid = NULL;
	new_game->map->rows = 0;
	new_game->map->cols = 0;
}

void	init_player_struct(t_game *new_game)
{
	new_game->player.posx = 0;
	new_game->player.posy = 0;
	new_game->player.dirx = 0;
	new_game->player.diry = 0;
	new_game->player.dir = '\0';
	new_game->player.movespeed = 0;
	new_game->player.rotspeed = 0;
	new_game->player.camx = 0;
	new_game->player.camy = 0;
}

void	init_raytracing(t_game *new_game)
{
	new_game->rc.x = 0;
	new_game->rc.mapx = 0;
	new_game->rc.mapy = 0;
	new_game->rc.side = 0;
	new_game->rc.raydir[0] = 0.0;
	new_game->rc.raydir[1] = 0.0;
	new_game->rc.step = 0.0;
	new_game->rc.texpos = 0.0;
	new_game->rc.tex_x = 0;
}

void	init_config(t_game *new_game)
{
	new_game->config->width = 1920;
	new_game->config->height = 1080;
	new_game->config->tex_no = NULL;
	new_game->config->tex_so = NULL;
	new_game->config->tex_we = NULL;
	new_game->config->tex_ea = NULL;
	new_game->config->tex_dor0 = NULL;
	new_game->config->tex_dor1 = NULL;
	new_game->config->tex_dor2 = NULL;
	init_img(&new_game->config->tex_no_img);
	init_img(&new_game->config->tex_dor_img);
	init_img(&new_game->config->tex_dor0_img);
	init_img(&new_game->config->tex_dor1_img);
	init_img(&new_game->config->tex_dor2_img);
	init_img(&new_game->config->tex_so_img);
	init_img(&new_game->config->tex_we_img);
	init_img(&new_game->config->tex_ea_img);
	new_game->config->floor->r = -1;
	new_game->config->floor->g = -1;
	new_game->config->floor->b = -1;
	new_game->config->floor->color = 0;
	new_game->config->ceiling->r = -1;
	new_game->config->ceiling->g = -1;
	new_game->config->ceiling->b = -1;
	new_game->config->ceiling->color = 0;
}
