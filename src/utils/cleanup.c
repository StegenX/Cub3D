/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_fixed.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	cleanup_textures(t_game *game)
{
	if (game->north_texture_path)
	{
		free(game->north_texture_path);
		game->north_texture_path = NULL;
	}
	if (game->south_texture_path)
	{
		free(game->south_texture_path);
		game->south_texture_path = NULL;
	}
	if (game->west_texture_path)
	{
		free(game->west_texture_path);
		game->west_texture_path = NULL;
	}
	if (game->east_texture_path)
	{
		free(game->east_texture_path);
		game->east_texture_path = NULL;
	}
}

void	cleanup_map(t_game *game)
{
	if (game->map.grid)
	{
		free_string_array(game->map.grid);
		game->map.grid = NULL;
	}
	game->map.width = 0;
	game->map.height = 0;
}

static void	destroy_texture_images(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (game->textures[i].img)
		{
			mlx_destroy_image(game->mlx, game->textures[i].img);
			game->textures[i].img = NULL;
		}
		i++;
	}
}

void	cleanup_mlx(t_game *game)
{
	destroy_texture_images(game);
	if (game->img)
	{
		mlx_destroy_image(game->mlx, game->img);
		game->img = NULL;
	}
	if (game->win)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
}

void	cleanup_game(t_game *game)
{
	if (!game)
		return ;
	cleanup_map(game);
	cleanup_textures(game);
	cleanup_mlx(game);
}