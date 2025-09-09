/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stegen <stegen@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2025/09/09 02:42:36 by stegen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	error_exit(char *message)
{
	printf("%s\n", message);
	exit(1);
}

void	free_string_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

// void	cleanup_game(t_game *game)
// {
// 	int	i;

// 	if (game->map.grid)
// 		free_string_array(game->map.grid);
// 	if (game->north_texture_path)
// 		free(game->north_texture_path);
// 	if (game->south_texture_path)
// 		free(game->south_texture_path);
// 	if (game->west_texture_path)
// 		free(game->west_texture_path);
// 	if (game->east_texture_path)
// 		free(game->east_texture_path);
// 	i = 0;
// 	while (i < 4)
// 	{
// 		if (game->textures[i].img)
// 			mlx_destroy_image(game->mlx, game->textures[i].img);
// 		i++;
// 	}
// 	if (game->img)
// 		mlx_destroy_image(game->mlx, game->img);
// 	if (game->win)
// 		mlx_destroy_window(game->mlx, game->win);
// 	if (game->mlx)
// 	{
// 		mlx_destroy_display(game->mlx);
// 		free(game->mlx);
// 	}
// }