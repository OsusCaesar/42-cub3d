/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_get.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 22:03:09 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 14:46:27 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	*get_digit(char *str, int start)
{
	int		i;
	char	*str_cpy;
	char	*sub;

	i = 0;
	str_cpy = str + start;
	if (!ft_isdigit(str_cpy[i]))
		return (NULL);
	while (str_cpy[i] && ft_isdigit(str_cpy[i + 1]))
		i++;
	sub = ft_substr(str_cpy, 0, i + 1);
	if (!sub)
		return (NULL);
	return (sub);
}

int	get_rgb_int(t_rgb *color, char *str)
{
	int		n2;
	int		n3;
	char	*r_str;
	char	*g_str;
	char	*b_str;

	g_str = NULL;
	b_str = NULL;
	r_str = NULL;
	if (!is_good_rgb_str(str))
		return (1);
	n2 = next_digit(str);
	n3 = next_digit(str + n2);
	if (n2 == -1 || n3 == -1 || next_digit(str + n2 + n3) != -1)
		return (1);
	r_str = get_digit(str, 0);
	g_str = get_digit(str, n2);
	b_str = get_digit(str + n2, n3);
	if (is_valid_rgb(r_str, g_str, b_str))
		return (free(r_str), free(g_str), free(b_str), 1);
	color->r = ft_atoi(r_str);
	color->g = ft_atoi(g_str);
	color->b = ft_atoi(b_str);
	return (free(r_str), free(g_str), free(b_str), 0);
}

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (1);
	while (line[i] && (line[i] == '\n' || line[i] == ' ' || line[i] == '\t'))
		i++;
	return (line[i] == '\0');
}

int	check_map(char **grid, t_game *g)
{
	int		i;
	int		j;
	int		player;
	char	c;

	player = 0;
	i = 0;
	while (grid[i])
	{
		j = 0;
		while (grid[i][j])
		{
			c = grid[i][j];
			if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
				player++;
			if (check_algo(i, j, g, grid))
				return (1);
			j++;
		}
		i++;
	}
	if (player != 1)
		return (ft_putendl_fd("Error: wrong number of player.", 2), 1);
	return (0);
}

int	map_zero_touch_space(char **map)
{
	int	y;
	int	x;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == '0')
			{
				if (map[y][x + 1] == ' ' || (x > 0 && map[y][x - 1] == ' ')
					|| (y > 0 && map[y - 1][x] == ' ') || (map[y + 1] && map[y
						+ 1][x] == ' '))
					return (1);
			}
			x++;
		}
		y++;
	}
	return (0);
}
