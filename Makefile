# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: stegen <stegen@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/12/01 10:00:00 by user              #+#    #+#              #
#    Updated: 2025/09/09 02:44:00 by stegen           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror -g3
MLXFLAGS =  -L /usr/local/minilibx-linux -lmlx -lXext -lX11 -lm

SRC_DIR = src
PARSE_DIR = $(SRC_DIR)/parsing
RAY_DIR = $(SRC_DIR)/raycasting
RENDER_DIR = $(SRC_DIR)/rendering
PLAYER_DIR = $(SRC_DIR)/player
UTILS_DIR = $(SRC_DIR)/utils

SRCS = main.c \
       $(PARSE_DIR)/parse_file.c \
       $(PARSE_DIR)/parse_textures.c \
       $(PARSE_DIR)/parse_colors.c \
       $(PARSE_DIR)/parse_map.c \
       $(PARSE_DIR)/validate_map.c \
       $(RAY_DIR)/raycasting.c \
       $(RAY_DIR)/dda_algorithm.c \
       $(RAY_DIR)/texture_rendering.c \
       $(RENDER_DIR)/mlx_utils.c \
       $(RENDER_DIR)/draw_utils.c \
       $(RENDER_DIR)/image_utils.c \
       $(PLAYER_DIR)/player_movement.c \
       $(PLAYER_DIR)/player_rotation.c \
       $(UTILS_DIR)/utils.c \
       $(UTILS_DIR)/error_handling.c \
       $(UTILS_DIR)/cleanup.c \
       $(UTILS_DIR)/get_next_line.c \
       $(UTILS_DIR)/ft_split.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(MLXFLAGS) -o $(NAME)

%.o: %.c cub3d_final.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re