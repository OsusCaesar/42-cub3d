/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 15:21:08 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 19:47:04 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_game	*init_game(t_game *new_game)
{
	new_game->map = malloc(sizeof(t_map));
	if (!new_game->map)
		return (NULL);
	new_game->config = malloc(sizeof(t_config));
	if (!new_game->config)
		return (free_game_init(new_game), NULL);
	new_game->config->floor = malloc(sizeof(t_rgb));
	if (!new_game->config->floor)
		return (free_game_init(new_game), NULL);
	new_game->config->ceiling = malloc(sizeof(t_rgb));
	if (!new_game->config->ceiling)
		return (free_game_init(new_game), NULL);
	init_map(new_game);
	init_player_struct(new_game);
	init_raytracing(new_game);
	init_config(new_game);
	init_img(&new_game->frame);
	init_img(&new_game->minimap);
	new_game->minimap.height = new_game->config->height * 0.125;
	new_game->minimap.width = new_game->config->height * 0.125;
	new_game->time = 0;
	new_game->mlx = NULL;
	new_game->win = NULL;
	return (new_game);
}

double	get_camlen(char c)
{
	if (c == 'N' || c == 'S')
		return (-0.66);
	else if (c == 'W' || c == 'E')
		return (0.66);
	return (0.0);
}

void	init_player(t_game *my_game, int i, int j, char c)
{
	my_game->player.posx = j + 0.5;
	my_game->player.posy = i + 0.5;
	if (c == 'N')
	{
		my_game->player.dirx = 0;
		my_game->player.diry = -1;
	}
	else if (c == 'S')
	{
		my_game->player.dirx = 0;
		my_game->player.diry = 1;
	}
	else if (c == 'E')
	{
		my_game->player.dirx = 1;
		my_game->player.diry = 0;
	}
	else if (c == 'W')
	{
		my_game->player.dirx = -1;
		my_game->player.diry = 0;
	}
	my_game->player.camx = my_game->player.diry * get_camlen(c);
	my_game->player.camy = my_game->player.dirx * get_camlen(c);
	my_game->player.dir = c;
}
