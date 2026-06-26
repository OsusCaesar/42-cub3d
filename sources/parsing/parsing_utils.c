/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 19:14:24 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 17:28:39 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>

int	grid_to_rectangle(t_map *map)
{
	int		i;
	char	**grid;
	char	*new_line;

	grid = map->grid;
	i = 0;
	while (grid[i])
	{
		new_line = ft_setw(map->cols, &grid[i]);
		if (!new_line)
		{
			ft_putendl_fd("Error: allocation failed in: grid_to_rectangle", 2);
			return (1);
		}
		grid[i] = new_line;
		i++;
	}
	grid[i] = NULL;
	return (0);
}

char	*ft_setw(int length, char **str)
{
	char	*str_dup;
	int		i;

	if (!(*str))
		return (NULL);
	str_dup = malloc(sizeof(char) * (length + 1));
	if (!str_dup)
		return (NULL);
	i = 0;
	while ((*str)[i])
	{
		str_dup[i] = (*str)[i];
		i++;
	}
	while (i < length)
	{
		str_dup[i] = ' ';
		i++;
	}
	str_dup[length] = '\0';
	ft_free(str);
	return (str_dup);
}

char	*ft_strdup_rm_newline(char *str)
{
	size_t	length;
	char	*str_dup;
	int		i;

	i = 0;
	if (!str)
		return (NULL);
	length = 0;
	while (str[length] && str[length] != '\n')
		length++;
	str_dup = malloc((sizeof(char) * (length + 1)));
	if (!str_dup)
		return (NULL);
	while (i < (int)length)
	{
		str_dup[i] = str[i];
		i++;
	}
	str_dup[length] = '\0';
	return (str_dup);
}

char	**realloc_grid(char **grid, char *new_line)
{
	char	**new_grid;
	int		size;
	int		i;

	i = 0;
	size = 0;
	if (grid)
		size = grid_size(grid);
	new_grid = malloc(sizeof(char *) * (size + 2));
	if (!new_grid)
		return (ft_putendl_fd("Error: Allocation failed", 2), NULL);
	while (i < size)
	{
		if (grid && grid[i])
			new_grid[i] = grid[i];
		i++;
	}
	new_grid[i++] = ft_strdup_rm_newline(new_line);
	new_grid[i] = NULL;
	free(grid);
	return (new_grid);
}

int	grid_size(char **grid)
{
	int	i;

	i = 0;
	while (grid[i])
	{
		i++;
	}
	return (i);
}
