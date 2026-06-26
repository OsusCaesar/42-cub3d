/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_struct.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 15:46:14 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/13 16:31:16 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_free_map(char **map)
{
	int	i;

	i = 0;
	if (map && *map)
	{
		while (map[i])
		{
			free(map[i]);
			i++;
		}
		free(map);
	}
	map = NULL;
}

void	free_tmap(t_map **map)
{
	int		i;
	t_map	*map_ptr;

	i = 0;
	if (!map || !*map)
		return ;
	map_ptr = *map;
	if (map_ptr->grid)
	{
		while (i < map_ptr->rows)
		{
			if ((map_ptr)->grid[i])
				ft_free(&(map_ptr)->grid[i]);
			i++;
		}
		free(map_ptr->grid);
	}
	free(map_ptr);
	map_ptr = NULL;
}

void	free_config(t_config **config)
{
	if (!config || !*config)
		return ;
	if ((*config)->tex_no)
		ft_free(&(*config)->tex_no);
	if ((*config)->tex_so)
		ft_free(&(*config)->tex_so);
	if ((*config)->tex_we)
		ft_free(&(*config)->tex_we);
	if ((*config)->tex_ea)
		ft_free(&(*config)->tex_ea);
	if ((*config)->tex_dor0)
		ft_free(&(*config)->tex_dor0);
	if ((*config)->tex_dor1)
		ft_free(&(*config)->tex_dor1);
	if ((*config)->tex_dor2)
		ft_free(&(*config)->tex_dor2);
	if ((*config)->floor)
		free((*config)->floor);
	if ((*config)->ceiling)
		free((*config)->ceiling);
	free(*config);
}

void	free_partial_grid(char **grid, int limit)
{
	int	i;

	i = 0;
	if (!grid)
		return ;
	while (i < limit)
	{
		if (grid[i])
			ft_free(&grid[i]);
		i++;
	}
	free(grid);
}

char	*ft_free(char **str)
{
	if (str && *str)
	{
		free(*str);
		*str = NULL;
	}
	return (*str);
}
