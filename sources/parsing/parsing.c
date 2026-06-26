/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 17:12:35 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 17:28:26 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>

int	parse_valid(t_game *g, char **line)
{
	if (!line && !*line)
		return (ft_putendl_fd("Error: cannot read file", 2), 1);
	ft_free(line);
	if (is_all_texture(g))
		return (ft_putendl_fd("Error: missing texture.", 2), 1);
	if (!g->map->grid)
		return (ft_putendl_fd("Error: wtf where is the map bro.", 2), 1);
	if (check_map(g->map->grid, g) || grid_to_rectangle(g->map)
		|| flood_fill(g->map->grid, g))
		return (1);
	return (0);
}

int	open_fd(int *fd, char *filename)
{
	if (!ft_strnstr(filename + ft_strlen(filename) - 4, ".cub", 4))
	{
		close(*fd);
		return (ft_putendl_fd("Error: filename is not [.cub]", 2), 1);
	}
	*fd = open(filename, O_RDONLY);
	if (*fd < 0)
	{
		close(*fd);
		ft_putstr_fd("Error: cannot open ", 2);
		ft_putstr_fd(filename, 2);
		return (ft_putendl_fd(".", 2), 1);
	}
	if (read(*fd, NULL, 0) < 0)
	{
		close(*fd);
		ft_putstr_fd("Error: ", 2);
		ft_putstr_fd(filename, 2);
		return (ft_putendl_fd(" is a directory.", 2), 1);
	}
	return (0);
}

int	parse_file(char *filename, t_game **g)
{
	char	*l;
	int		fd;

	if (open_fd(&fd, filename))
		return (1);
	l = get_next_line(fd);
	if (!l)
		return (close(fd), ft_putendl_fd("Error: missing data.", 2), 1);
	while (l)
	{
		if (is_grid(l, NULL) && (is_all_texture((*g)) || is_all_color((*g))))
			return (close(fd), ft_free(&l),
				ft_putendl_fd("Error: missing data before map.", 2), 1);
		if (parse_texture((*g), l))
			return (close(fd), ft_free(&l), ft_putendl_fd("Error: map texture.",
					2), 1);
		if (parse_floor_ceiling((*g), l))
			return (close(fd), ft_free(&l), ft_putendl_fd("Error: map color.",
					2), 1);
		if (is_grid(l, NULL) && (parse_grid((*g)->map, &l, fd)))
			return (close(fd), ft_free(&l), 1);
		free(l);
		l = get_next_line(fd);
	}
	return (close(fd), parse_valid((*g), &l));
}

int	cols_size(char **grid)
{
	size_t	size;
	int		i;

	i = 0;
	size = 0;
	while (grid[i])
	{
		if (ft_strlen(grid[i]) > size)
			size = ft_strlen(grid[i]);
		i++;
	}
	return ((int)size);
}

int	parse_grid(t_map *map, char **line, int fd)
{
	while (*line)
	{
		map->grid = realloc_grid(map->grid, *line);
		if (!map->grid)
			return (1);
		map->rows++;
		ft_free(line);
		*line = get_next_line(fd);
		if (!line)
			return (1);
	}
	map->rows = grid_size(map->grid);
	map->cols = cols_size(map->grid);
	return (0);
}
