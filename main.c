/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_game_struct(t_game *game)
{
	game->mlx = NULL;
	game->win = NULL;
	game->img = NULL;
	game->img_addr = NULL;
	game->map.grid = NULL;
	game->map.width = 0;
	game->map.height = 0;
	game->north_texture_path = NULL;
	game->south_texture_path = NULL;
	game->west_texture_path = NULL;
	game->east_texture_path = NULL;
	game->floor_color.rgb = -1;
	game->ceiling_color.rgb = -1;
	game->player.x = 0;
	game->player.y = 0;
	game->player.dir_x = 0;
	game->player.dir_y = 0;
	game->player.plane_x = 0;
	game->player.plane_y = 0;
	game->textures[0].img = NULL;
	game->textures[1].img = NULL;
	game->textures[2].img = NULL;
	game->textures[3].img = NULL;
}

static int	check_arguments(int argc, char **argv)
{
	int	len;

	if (argc != 2)
	{
		printf("Usage: %s <map_file.cub>\n", argv[0]);
		return (0);
	}
	len = ft_strlen(argv[1]);
	if (len < 4 || ft_strcmp(argv[1] + len - 4, ".cub") != 0)
	{
		printf("Error: Map file must have .cub extension\n");
		return (0);
	}
	return (1);
}

static int	game_loop(t_game *game)
{
	mlx_clear_window(game->mlx, game->win);
	perform_raycasting(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}

static void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, key_handler, game);
	mlx_hook(game->win, 17, 0, close_game, game);
	mlx_loop_hook(game->mlx, game_loop, game);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (!check_arguments(argc, argv))
		return (1);
	init_game_struct(&game);
	if (!parse_file(&game, argv[1]))
	{
		cleanup_game(&game);
		return (1);
	}
	if (!validate_map(&game))
	{
		cleanup_game(&game);
		return (1);
	}
	if (!init_mlx(&game))
	{
		cleanup_game(&game);
		return (1);
	}
	setup_hooks(&game);
	mlx_loop(game.mlx);
	cleanup_game(&game);
	return (0);
}