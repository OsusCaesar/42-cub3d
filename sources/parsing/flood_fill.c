/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 17:45:59 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 14:45:57 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_map_verif_new_line(char **map)
{
	int	i;
	int	end_of_map;

	end_of_map = 0;
	i = 0;
	while (map[i])
	{
		if (is_empty_line(map[i]))
			end_of_map = 1;
		if (end_of_map == 1 && !is_empty_line(map[i]))
			return (1);
		i++;
	}
	return (0);
}

int	flood_fill(char **grid, t_game *g)
{
	char	**new_grid;

	if (ft_map_verif_new_line(grid))
		return (ft_putendl_fd("Error: map contain empty new line", 2), 1);
	if (map_zero_touch_space(grid))
		return (ft_putendl_fd("Error: map is not enclosed by walls", 2), 1);
	new_grid = ft_grid_dup(grid);
	if (!new_grid)
		return (1);
	new_grid[(int)g->player.posy][(int)g->player.posx] = '0';
	if (fill_map(new_grid, g->player.posy, g->player.posx, g->map))
	{
		ft_putendl_fd("Error: map didn't pass flood_fill", 2);
		ft_free_map(new_grid);
		return (1);
	}
	ft_free_map(new_grid);
	return (0);
}

int	fill_map(char **map_dup, int y, int x, t_map *map)
{
	if ((x == 0 || y == 0) && map_dup[y][x] != '1')
		return (1);
	if (x < 0 || y < 0)
		return (0);
	if (map_dup[y][x] == '0' || map_dup[y][x] == 'D')
	{
		map_dup[y][x] = 'X';
		if (fill_map(map_dup, y, x + 1, map))
			return (1);
		if (fill_map(map_dup, y + 1, x, map))
			return (1);
		if (fill_map(map_dup, y - 1, x, map))
			return (1);
		if (fill_map(map_dup, y, x - 1, map))
			return (1);
	}
	if (map_dup[y][x] == ' ' || map_dup[y][x] == '\0')
		return (1);
	return (0);
}

char	**ft_grid_dup(char **map)
{
	int		j;
	char	**map_dup;

	j = 0;
	map_dup = (char **)malloc(sizeof(char *) * (grid_size(map) + 1));
	if (!map_dup)
		return (NULL);
	while (map[j])
	{
		map_dup[j] = ft_strdup(map[j]);
		if (!map_dup[j])
			return ((ft_free_map(map_dup), NULL));
		j++;
	}
	map_dup[j] = NULL;
	return (map_dup);
}

int	check_algo(int i, int j, t_game *g, char **grid)
{
	char	c;

	c = grid[i][j];
	if (c != '0' && c != '1' && c != ' ' && c != 'N' && c != 'S' && c != 'E'
		&& c != 'W' && c != 'D')
		return (ft_putendl_fd("Error: unvalid char in map.", 2), 1);
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		grid[i][j] = '0';
		init_player(g, i, j, c);
	}
	if (c == 'D' && (!g->config->tex_dor0 || !g->config->tex_dor1
			|| !g->config->tex_dor2))
		return (ft_putendl_fd("Error: missing door texture.", 2), 1);
	return (0);
}
