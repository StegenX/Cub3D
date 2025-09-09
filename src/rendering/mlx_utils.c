/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_utils_fixed.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	load_textures(t_game *game)
{
	if (!load_texture(game, &game->textures[0], game->north_texture_path))
		return (0);
	if (!load_texture(game, &game->textures[1], game->south_texture_path))
		return (0);
	if (!load_texture(game, &game->textures[2], game->west_texture_path))
		return (0);
	if (!load_texture(game, &game->textures[3], game->east_texture_path))
		return (0);
	return (1);
}

int	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->win = mlx_new_window(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!game->win)
		return (0);
	game->img = mlx_new_image(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!game->img)
		return (0);
	game->img_addr = mlx_get_data_addr(game->img, &game->bits_per_pixel,
			&game->line_length, &game->endian);
	if (!game->img_addr)
		return (0);
	if (!load_textures(game))
		return (0);
	return (1);
}

int	load_texture(t_game *game, t_texture *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(game->mlx, path, 
			&texture->width, &texture->height);
	if (!texture->img)
		return (0);
	texture->addr = mlx_get_data_addr(texture->img, &texture->bits_per_pixel,
			&texture->line_length, &texture->endian);
	if (!texture->addr)
		return (0);
	return (1);
}

int	key_handler(int key, t_game *game)
{
	if (key == ESC_KEY)
		close_game(game);
	else if (key == W_KEY)
		move_player(game, game->player.dir_x * PLAYER_SPEED, 
			game->player.dir_y * PLAYER_SPEED);
	else if (key == S_KEY)
		move_player(game, -game->player.dir_x * PLAYER_SPEED, 
			-game->player.dir_y * PLAYER_SPEED);
	else if (key == A_KEY)
		move_player(game, game->player.dir_y * PLAYER_SPEED, 
			-game->player.dir_x * PLAYER_SPEED);
	else if (key == D_KEY)
		move_player(game, -game->player.dir_y * PLAYER_SPEED, 
			game->player.dir_x * PLAYER_SPEED);
	else if (key == LEFT_ARROW)
		rotate_player(game, -ROTATION_SPEED);
	else if (key == RIGHT_ARROW)
		rotate_player(game, ROTATION_SPEED);
	return (0);
}

int	close_game(t_game *game)
{
	cleanup_game(game);
	exit(0);
	return (0);
}