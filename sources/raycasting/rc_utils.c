/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rc_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 18:27:44 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 18:54:53 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_horizontal_hit(int side)
{
	if (side == 1 || side == -1 || side == 3 || side == -3)
		return (1);
	return (0);
}

t_img	*get_texture(t_game *g, int side)
{
	t_img	*tex;

	if (side == -2)
		tex = &g->config->tex_so_img;
	else if (side == -1)
		tex = &g->config->tex_ea_img;
	else if (side == 1)
		tex = &g->config->tex_we_img;
	else if (side == 2)
		tex = &g->config->tex_no_img;
	else
		tex = &g->config->tex_dor_img;
	return (tex);
}

int	is_inverted(int side)
{
	if (side == 1 || side == -2 || side == 3 || side == -6)
		return (1);
	return (0);
}
