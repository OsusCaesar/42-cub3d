/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 16:36:03 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/13 14:13:15 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	change_door(t_game *g, char c, int y, int x)
{
	if (!g->map->grid[y][x])
		return ;
	if (c == 'D')
		g->map->grid[y][x] = 'd';
	else if (c == 'd')
		g->map->grid[y][x] = 'q';
	else if (c == 'q')
		g->map->grid[y][x] = 'p';
	else if (c == 'p')
		g->map->grid[y][x] = 'D';
	return ;
}

void	doors(t_game *g)
{
	int		dist;
	int		y;
	int		x;
	char	c;

	dist = 1;
	while (dist < 5)
	{
		y = (int)(g->player.posy + dist * g->player.diry);
		x = (int)(g->player.posx + dist * g->player.dirx);
		if (x < 0 || y < 0 || x >= g->map->cols || y >= g->map->rows)
			return ;
		c = g->map->grid[y][x];
		if (c == 'D' || c == 'd' || c == 'q' || c == 'p')
		{
			change_door(g, c, y, x);
			return ;
		}
		dist++;
	}
}
