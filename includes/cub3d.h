/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 16:34:51 by tlecuyer          #+#    #+#             */
/*   Updated: 2025/12/13 17:30:49 by tlecuyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "libft.h"
# include <fcntl.h>
# include <math.h>
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define A_KEY 97
# define D_KEY 100
# define S_KEY 115
# define W_KEY 119
# define ESP_KEY 32
# define LEFT_KEY 65361
# define UP_KEY 65362
# define RIGHT_KEY 65363
# define DOWN_KEY 65364
# define ESC_KEY 65307

typedef struct s_img
{
	void			*img;
	char			*addr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	int				width;
	int				height;
	int				status;
}					t_img;

typedef struct s_rgb
{
	int				r;
	int				g;
	int				b;
	int				color;
}					t_rgb;

typedef struct s_config
{
	int				width;
	int				height;
	char			*tex_no;
	char			*tex_so;
	char			*tex_we;
	char			*tex_ea;
	char			*tex_dor0;
	char			*tex_dor1;
	char			*tex_dor2;
	t_img			tex_no_img;
	t_img			tex_dor_img;
	t_img			tex_dor0_img;
	t_img			tex_dor1_img;
	t_img			tex_dor2_img;
	t_img			tex_so_img;
	t_img			tex_we_img;
	t_img			tex_ea_img;
	t_rgb			*floor;
	t_rgb			*ceiling;
}					t_config;

typedef struct s_map
{
	char			**grid;
	int				rows;
	int				cols;
}					t_map;

typedef struct s_player
{
	double			posx;
	double			posy;
	double			dirx;
	double			diry;
	char			dir;
	double			movespeed;
	double			rotspeed;
	double			camx;
	double			camy;
}					t_player;

typedef struct s_raycasting
{
	int				x;
	int				mapx;
	int				mapy;
	int				side;
	double			raydir[2];
	double			step;
	double			texpos;
	int				tex_x;
}					t_raycasting;

typedef struct s_game
{
	t_config		*config;
	t_map			*map;
	t_player		player;
	t_raycasting	rc;
	t_img			frame;
	t_img			minimap;

	long long		time;
	void			*mlx;
	void			*win;
}					t_game;

/*	PARSING	*/
//		FLOOD FILL
int					flood_fill(char **grid, t_game *g);
int					fill_map(char **map_dup, int y, int x, t_map *map);
char				**ft_grid_dup(char **map);
int					check_map(char **grid, t_game *g);
int					map_zero_touch_space(char **map);
int					check_algo(int i, int j, t_game *g, char **grid);

//		IS PARSING
int					is_all_texture(t_game *g);
int					is_valid_rgb(char *r_str, char *g_str, char *b_str);
int					is_grid(char *line, int *parsed_map);
int					is_good_rgb_str(char *str);
int					is_all_color(t_game *g);

//		COLOR
int					parse_rgb(t_rgb *color, char *str);
int					parse_floor_ceiling(t_game *game, char *line);
int					next_digit(char *str);
char				*get_digit(char *str, int start);
int					get_rgb_int(t_rgb *color, char *str);
//		TEXTURE
int					parse_texture_direction(char *line, char **texture);
int					parse_texture(t_game *my_game, char *line);
//		UTILS
int					grid_to_rectangle(t_map *map);
char				*ft_setw(int length, char **str);
char				*ft_strdup_rm_newline(char *str);
char				**realloc_grid(char **grid, char *new_line);
int					grid_size(char **grid);
//		PARSING
int					parse_file(char *filename, t_game **my_game);
int					cols_size(char **grid);
int					parse_grid(t_map *map, char **line, int fd);
int					is_empty_line(char *line);

/*	INIT	*/
//		INIT GAME
t_game				*init_game(t_game *new_game);
void				init_player(t_game *my_game, int i, int j, char c);

//		INIT STRUCTS
void				init_img(t_img *img);
void				init_map(t_game *new_game);
void				init_player_struct(t_game *new_game);
void				init_raytracing(t_game *new_game);
void				init_config(t_game *new_game);

/*	GAME	*/
//		HOOKS
int					keypress(int keycode, t_game **my_game);
int					x_pressed(t_game **my_game);
int					game_loop(t_game *my_game);
int					mouse_move(int x, int y, t_game *g);
//		MOVEMENT
void				move(int keycode, t_game *my_game);
void				rotate_key(int keycode, t_game *my_game);
void				rotate(t_game *my_game, double rot);
//		DOORS
void				change_door(t_game *g, char c, int y, int x);
void				doors(t_game *my_game);
//		TIME
void				update_timing(t_game *my_game);

/*	RAYCASTING	*/
//		RAYCASTING
void				rc_init(int x, t_game *my_game);
void				rc_drawline(t_game *my_game, double sideDist[2],
						double deltaDist[2]);
int					get_tex_x(t_game *g, double perpwalldist, int tex_width);
//		RAYCASTING DDA
void				rc_pre_dda(t_game *my_game, double raydir[2],
						double deltaDist[2]);
void				rc_dda(t_game *my_game, int step[2], double sideDist[2],
						double deltaDist[2]);

//		GRAPHIC
void				my_mlx_pixel_put(t_img *data, int x, int y, int color);
unsigned int		my_mlx_pixel_get(t_img *data, int x, int y);
void				update_minimap(t_game *game);
int					get_color(t_game *game, int x, int y);
//		GRAPHIC DRAW
void				draw_vert_line(t_game *my_game, int drawStart, int drawEnd,
						t_img *tex);
void				draw_player(t_game *game);
void				draw_line(t_img *img, int start[2], int end[2], int color);
//		GET IMG
int					get_img(t_game *my_game);
//		UTILS
int					is_horizontal_hit(int side);
t_img				*get_texture(t_game *g, int side);
int					is_inverted(int side);

/*	FREE	*/
//		FREE STRUCT
void				ft_free_map(char **map);
void				free_tmap(t_map **map);
void				free_config(t_config **config);
void				free_partial_grid(char **grid, int limit);
char				*ft_free(char **str);
//		FREE GAME
void				free_game(t_game **game);
void				free_game_init(t_game *game);
void				app_close(t_game **my_game, int status);
void				destroy_images(t_game *game);

#endif