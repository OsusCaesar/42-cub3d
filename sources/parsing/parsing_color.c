/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_color.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 17:12:35 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/12 22:03:56 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>

int	count_space(char *s)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] != ' ' && s[i] != '\t')
			count++;
		i++;
	}
	return (count);
}

char	*str_no_spaces(char *s)
{
	int		count;
	char	*str_final;
	int		j;
	int		i;

	count = count_space(s);
	if (!s)
		return (NULL);
	str_final = malloc(count + 1);
	if (!str_final)
		return (NULL);
	j = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] != ' ' && s[i] != '\t')
			str_final[j++] = s[i];
		i++;
	}
	str_final[j] = '\0';
	return (str_final);
}

int	parse_rgb(t_rgb *color, char *str)
{
	char	*dup;

	if (color->r != -1 || color->g != -1 || color->b != -1)
		return (1);
	dup = str_no_spaces(str);
	if (!dup)
		return (1);
	if (get_rgb_int(color, dup))
		return (free(dup), 1);
	if (color->r < 0 || color->r > 255 || color->g < 0 || color->g > 255
		|| color->b < 0 || color->b > 255)
		return (free(dup), 1);
	color->color = ((color->r << 16) | (color->g << 8) | color->b);
	return (free(dup), 0);
}

int	parse_floor_ceiling(t_game *game, char *line)
{
	int	i;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (!ft_strncmp(&line[i], "F ", 2))
		return (parse_rgb(game->config->floor, &line[i] + 2));
	if (!ft_strncmp(&line[i], "C ", 2))
		return (parse_rgb(game->config->ceiling, &line[i] + 2));
	return (0);
}

int	next_digit(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == ',')
			return (i + 1);
		i++;
	}
	return (-1);
}
