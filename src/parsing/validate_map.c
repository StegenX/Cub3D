/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S' 
		|| c == 'E' || c == 'W' || c == ' ');
}

static int	validate_map_chars(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < game->map.width)
		{
			if (!is_valid_char(game->map.grid[i][j]))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

static int	check_borders(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < game->map.width)
		{
			if (game->map.grid[i][j] == '0' 
				|| game->map.grid[i][j] == 'N'
				|| game->map.grid[i][j] == 'S' 
				|| game->map.grid[i][j] == 'E'
				|| game->map.grid[i][j] == 'W')
			{
				if (i == 0 || i == game->map.height - 1 
					|| j == 0 || j == game->map.width - 1)
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

static int	check_surrounded_by_walls(t_game *game, int x, int y)
{
	if (x <= 0 || x >= game->map.width - 1 
		|| y <= 0 || y >= game->map.height - 1)
		return (0);
	if (game->map.grid[y - 1][x] == ' ' 
		|| game->map.grid[y + 1][x] == ' '
		|| game->map.grid[y][x - 1] == ' ' 
		|| game->map.grid[y][x + 1] == ' ')
		return (0);
	return (1);
}

static int	validate_empty_spaces(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < game->map.width)
		{
			if (game->map.grid[i][j] == '0' 
				|| game->map.grid[i][j] == 'N'
				|| game->map.grid[i][j] == 'S' 
				|| game->map.grid[i][j] == 'E'
				|| game->map.grid[i][j] == 'W')
			{
				if (!check_surrounded_by_walls(game, j, i))
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	validate_map(t_game *game)
{
	if (!game->north_texture_path || !game->south_texture_path
		|| !game->west_texture_path || !game->east_texture_path)
		return (0);
	if (game->floor_color.rgb == -1 || game->ceiling_color.rgb == -1)
		return (0);
	if (!game->map.grid)
		return (0);
	if (!validate_map_chars(game))
		return (0);
	if (!check_borders(game))
		return (0);
	if (!validate_empty_spaces(game))
		return (0);
	return (1);
}