/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 19:07:27 by jferrand          #+#    #+#             */
/*   Updated: 2025/12/12 19:08:01 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	update_timing(t_game *my_game)
{
	struct timeval	tv;
	long long		frametime;

	gettimeofday(&tv, NULL);
	frametime = ((tv.tv_sec * 1000000 + tv.tv_usec) - my_game->time);
	my_game->time = tv.tv_sec * 1000000 + tv.tv_usec;
	my_game->player.movespeed = (double)(frametime) / 1000000 * 7.0;
	my_game->player.rotspeed = (double)(frametime) / 1000000 * 3.0;
}
