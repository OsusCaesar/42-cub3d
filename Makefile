# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tlecuyer <tlecuyer@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/06 11:43:17 by jferrand          #+#    #+#              #
#    Updated: 2025/12/13 17:29:46 by tlecuyer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Cub3d
NAME = cub3D
NAME_ARGS = [map_name].cub
NAME_BONUS = cub3D_bonus
BONUS_ARGS = [map_name].cub

# Source files
SRC_DIR = sources/
SRC_FILES = main/cub3d.c \
			free/free_game.c \
			free/free_struct.c \
			game/doors.c \
			game/hooks.c \
			game/movement.c \
			game/time.c \
			init/init_game.c \
			init/init_structs.c \
			parsing/flood_fill.c \
			parsing/is_parsing.c \
			parsing/parsing_color.c \
			parsing/parsing_texture.c \
			parsing/parsing_utils.c \
			parsing/parsing.c \
			parsing/parsing_get.c \
			raycasting/get_img.c \
			raycasting/graphic_draw.c \
			raycasting/graphic.c \
			raycasting/raycasting_dda.c \
			raycasting/raycasting.c \
			raycasting/rc_utils.c

			
SRC = $(addprefix $(SRC_DIR), $(SRC_FILES))
SRC_BONUS_FILES = main/cub3d_bonus.c \
			free/free_game.c \
			free/free_struct.c \
			game/doors.c \
			game/hooks.c \
			game/movement.c \
			game/time.c \
			init/init_game.c \
			init/init_structs.c \
			parsing/flood_fill.c \
			parsing/is_parsing.c \
			parsing/parsing_color.c \
			parsing/parsing_texture.c \
			parsing/parsing_utils.c \
			parsing/parsing.c \
			parsing/parsing_get.c \
			raycasting/get_img.c \
			raycasting/graphic_draw.c \
			raycasting/graphic.c \
			raycasting/raycasting_dda.c \
			raycasting/raycasting.c \
			raycasting/rc_utils.c
SRC_BONUS = $(addprefix $(SRC_DIR), $(SRC_BONUS_FILES))

# Object files
OBJ_DIR = objs/
OBJ_SUBDIRS = $(addprefix $(OBJ_DIR), main/ free/ parsing/ game/ raycasting/ init/)
OBJ := $(addprefix $(OBJ_DIR), $(SRC_FILES:%.c=%.o))
OBJ_BONUS := $(addprefix $(OBJ_DIR), $(SRC_BONUS_FILES:%.c=%.o))

# Includes and libraries
#	Header files
INC_DIR = includes/

#	Libft
LIBFT_DIR = libft/
LIBFT = $(addprefix $(LIBFT_DIR), libft.a)

#	MLX
MLX_DIR = minilibx-linux
MLX_LINK = https://github.com/42paris/minilibx-linux.git
MLX_MAKE = $(MAKE) -s -C $(MLX_DIR) 2>/dev/null

# Compiling setup
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
CPPFLAGS = -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR)

# Font styles
DEFAULT = \033[0m
WHITE = \033[1;37m
GREEN = \033[0;92m
YELLOW = \033[0;93m
CYAN = \033[0;96m
UNDERLINE = \033[4m
BOLD = \033[1m

all:
	@len=$$(echo "$(NAME)" | wc -m); pad=$$((len+13)); \
	echo "$(CYAN)$(BOLD)╔$$(printf '═%.0s' $$(seq 1 $$pad))╗"; \
	echo "║ Welcome to $(NAME)! ║"; \
	echo "╚$$(printf '═%.0s' $$(seq 1 $$pad))╝$(DEFAULT)"
	@echo "$(CYAN)$(BOLD)We are about to compile everything for you, this may take a while.$(DEFAULT)"
	@$(MAKE) --no-print-directory $(NAME)

# Clones MLX git
$(MLX_DIR):
	@echo "$(YELLOW)$(BOLD)Getting MLX library from: $(UNDERLINE)$(MLX_LINK)$(DEFAULT)"
	@git clone -q $(MLX_LINK) $(MLX_DIR)
	@echo "$(GREEN)$(BOLD)MLX cloned to $(MLX_DIR)!$(DEFAULT)"

# Compiles the libft
$(LIBFT):
	@echo "$(YELLOW)$(BOLD)Compiling libft...$(DEFAULT)"
	@$(MAKE) -s -C libft/
	@echo "$(GREEN)$(BOLD)Libft compiled!$(DEFAULT)"

# Compiles mlx and then links
$(NAME): $(LIBFT) $(MLX_DIR) $(OBJ)
	@echo "$(GREEN)$(BOLD)All sources compiled!$(DEFAULT)"
	@echo "$(YELLOW)$(BOLD)Compiling MLX...$(DEFAULT)"
	@$(MLX_MAKE)
	@echo "$(GREEN)$(BOLD)MLX compiled!$(DEFAULT)"
	@echo "$(YELLOW)$(BOLD)Linking $@...$(DEFAULT)"
	@$(CC) $(CFLAGS) $(OBJ) -Llibft -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -o $@
	@echo "$(GREEN)$(BOLD)SUCCESS! You can now use './$@ $(NAME_ARGS)'$(DEFAULT)"

# Compiles the .c files into .o files
$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(OBJ_DIR) $(OBJ_SUBDIRS)
	@echo "$(YELLOW)$(BOLD)Compiling $<...$(DEFAULT)"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(NAME_BONUS): $(LIBFT) $(MLX_DIR) $(OBJ_BONUS)
	@echo "$(GREEN)All sources compiled for the bonus!$(DEFAULT)"
	@echo "$(YELLOW)$(BOLD)Compiling MLX...$(DEFAULT)"
	@$(MLX_MAKE)
	@echo "$(GREEN)$(BOLD)MLX compiled!$(DEFAULT)"
	@echo "$(YELLOW)Linking $(NAME_BONUS)...$(DEFAULT)"
	@$(CC) $(CFLAGS) $(OBJ_BONUS) -Llibft -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -o $(NAME_BONUS)
	@echo "$(GREEN)SUCCESS! You can now use $(BOLD)$(ITALIC)'./$(NAME_BONUS) $(BONUS_ARGS)'$(DEFAULT)"

bonus: $(NAME_BONUS)

clean:
	@echo "$(YELLOW)$(BOLD)Erasing objects...$(DEFAULT)"
	@rm -rf $(OBJ_DIR)
	@echo "$(YELLOW)$(BOLD)Cleaning libft...$(DEFAULT)"
	@$(MAKE) -s clean -C libft/
	@echo "$(YELLOW)$(BOLD)Cleaning MLX...$(DEFAULT)"
	@$(MLX_MAKE) clean || true
	@echo "$(GREEN)$(BOLD)Cleaned!$(DEFAULT)"

fclean: clean
	@echo "$(YELLOW)$(BOLD)Erasing $(NAME), $(NAME_BONUS) and $(MLX_DIR)...$(DEFAULT)"
	@rm -rf $(NAME) $(NAME_BONUS) $(MLX_DIR)
	@echo "$(YELLOW)$(BOLD)Erasing libft.a...$(DEFAULT)"
	@$(MAKE) -s fclean -C libft/
	@echo "$(GREEN)$(BOLD)Everything fully cleaned!$(DEFAULT)"

re: fclean all

.PHONY: all clean fclean re bonus
