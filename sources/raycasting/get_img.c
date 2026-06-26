/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_img.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 19:31:41 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 12:28:54 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	load_no_ea(t_game *g)
{
	g->config->tex_no_img.img = mlx_xpm_file_to_image(g->mlx, g->config->tex_no,
			&g->config->tex_no_img.width, &g->config->tex_no_img.height);
	if (!g->config->tex_no_img.img)
		return (ft_putendl_fd("Error: invalid north texture file.", 2), 1);
	g->config->tex_no_img.addr = mlx_get_data_addr(g->config->tex_no_img.img,
			&g->config->tex_no_img.bits_per_pixel,
			&g->config->tex_no_img.line_length, &g->config->tex_no_img.endian);
	if (!g->config->tex_no_img.addr)
		return (1);
	g->config->tex_ea_img.img = mlx_xpm_file_to_image(g->mlx, g->config->tex_ea,
			&g->config->tex_ea_img.width, &g->config->tex_ea_img.height);
	if (!g->config->tex_ea_img.img)
		return (ft_putendl_fd("Error: invalid east texture file.", 2), 1);
	g->config->tex_ea_img.addr = mlx_get_data_addr(g->config->tex_ea_img.img,
			&g->config->tex_ea_img.bits_per_pixel,
			&g->config->tex_ea_img.line_length, &g->config->tex_ea_img.endian);
	return (!g->config->tex_ea_img.addr);
}

int	load_we_so(t_game *g)
{
	g->config->tex_we_img.img = mlx_xpm_file_to_image(g->mlx, g->config->tex_we,
			&g->config->tex_we_img.width, &g->config->tex_we_img.height);
	if (!g->config->tex_we_img.img)
		return (ft_putendl_fd("Error: invalid west texture file.", 2), 1);
	g->config->tex_we_img.addr = mlx_get_data_addr(g->config->tex_we_img.img,
			&g->config->tex_we_img.bits_per_pixel,
			&g->config->tex_we_img.line_length, &g->config->tex_we_img.endian);
	if (!g->config->tex_we_img.addr)
		return (1);
	g->config->tex_so_img.img = mlx_xpm_file_to_image(g->mlx, g->config->tex_so,
			&g->config->tex_so_img.width, &g->config->tex_so_img.height);
	if (!g->config->tex_so_img.img)
		return (ft_putendl_fd("Error: invalid south texture file.", 2), 1);
	g->config->tex_so_img.addr = mlx_get_data_addr(g->config->tex_so_img.img,
			&g->config->tex_so_img.bits_per_pixel,
			&g->config->tex_so_img.line_length, &g->config->tex_so_img.endian);
	return (!g->config->tex_so_img.addr);
}

int	load_dor01(t_game *g)
{
	t_config	*cnfg;

	cnfg = g->config;
	cnfg->tex_dor0_img.img = mlx_xpm_file_to_image(g->mlx,
			cnfg->tex_dor0, &cnfg->tex_dor0_img.width,
			&cnfg->tex_dor0_img.height);
	if (!cnfg->tex_dor0_img.img)
		return (ft_putendl_fd("Error: invalid door0 texture file.", 2), 1);
	cnfg->tex_dor0_img.addr = mlx_get_data_addr(cnfg->tex_dor0_img.img,
			&cnfg->tex_dor0_img.bits_per_pixel,
			&cnfg->tex_dor0_img.line_length,
			&cnfg->tex_dor0_img.endian);
	if (!cnfg->tex_dor0_img.addr)
		return (1);
	cnfg->tex_dor1_img.img = mlx_xpm_file_to_image(g->mlx,
			cnfg->tex_dor1, &cnfg->tex_dor1_img.width,
			&cnfg->tex_dor1_img.height);
	if (!cnfg->tex_dor1_img.img)
		return (ft_putendl_fd("Error: invalid door1 texture file.", 2), 1);
	cnfg->tex_dor1_img.addr = mlx_get_data_addr(cnfg->tex_dor1_img.img,
			&cnfg->tex_dor1_img.bits_per_pixel,
			&cnfg->tex_dor1_img.line_length,
			&cnfg->tex_dor1_img.endian);
	return (!cnfg->tex_dor1_img.addr);
}

int	load_dor2(t_game *g)
{
	t_config	*cnfg;

	cnfg = g->config;
	cnfg->tex_dor2_img.img = mlx_xpm_file_to_image(g->mlx,
			cnfg->tex_dor2, &cnfg->tex_dor2_img.width,
			&cnfg->tex_dor2_img.height);
	if (!cnfg->tex_dor2_img.img)
		return (ft_putendl_fd("Error: invalid door2 texture file.", 2), 1);
	cnfg->tex_dor2_img.addr = mlx_get_data_addr(cnfg->tex_dor2_img.img,
			&cnfg->tex_dor2_img.bits_per_pixel,
			&cnfg->tex_dor2_img.line_length,
			&cnfg->tex_dor2_img.endian);
	return (!cnfg->tex_dor2_img.addr);
}

int	get_img(t_game *g)
{
	if (load_no_ea(g))
		return (1);
	if (load_we_so(g))
		return (1);
	if (g->config->tex_dor0 && g->config->tex_dor1 && load_dor01(g))
		return (1);
	if (g->config->tex_dor2 && load_dor2(g))
		return (1);
	g->frame.img = mlx_new_image(g->mlx, g->config->width,
			g->config->height);
	if (!g->frame.img)
		return (1);
	g->frame.addr = mlx_get_data_addr(g->frame.img,
			&g->frame.bits_per_pixel, &g->frame.line_length,
			&g->frame.endian);
	g->minimap.img = mlx_new_image(g->mlx, g->minimap.width,
			g->minimap.height);
	if (!g->minimap.img)
		return (1);
	g->minimap.addr = mlx_get_data_addr(g->minimap.img,
			&g->minimap.bits_per_pixel, &g->minimap.line_length,
			&g->minimap.endian);
	if (!g->minimap.addr || !g->frame.addr)
		return (1);
	return (0);
}
