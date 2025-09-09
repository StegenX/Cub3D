/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	count_map_lines(char **lines, int start)
{
	int	count;

	count = 0;
	while (lines[start + count])
	{
		if (ft_strlen(lines[start + count]) > 0)
			count++;
		else
			break ;
	}
	return (count);
}

static int	get_max_width(char **lines, int start, int height)
{
	int	max_width;
	int	current_width;
	int	i;

	max_width = 0;
	i = 0;
	while (i < height)
	{
		current_width = ft_strlen(lines[start + i]);
		if (current_width > max_width)
			max_width = current_width;
		i++;
	}
	return (max_width);
}

static char	*normalize_map_line(char *line, int target_width)
{
	char	*normalized;
	int		line_len;
	int		i;

	line_len = ft_strlen(line);
	normalized = malloc(sizeof(char) * (target_width + 1));
	if (!normalized)
		return (NULL);
	i = 0;
	while (i < target_width)
	{
		if (i < line_len && line[i] != '\n')
			normalized[i] = line[i];
		else
			normalized[i] = ' ';
		i++;
	}
	normalized[target_width] = '\0';
	return (normalized);
}

static int	validate_player_position(t_game *game, char **map_grid, 
		int height, int width)
{
	int		player_count;
	int		i;
	int		j;
	char	player_char;

	player_count = 0;
	i = 0;
	while (i < height)
	{
		j = 0;
		while (j < width)
		{
			if (map_grid[i][j] == 'N' || map_grid[i][j] == 'S'
				|| map_grid[i][j] == 'E' || map_grid[i][j] == 'W')
			{
				player_count++;
				player_char = map_grid[i][j];
				init_player(game, player_char, j, i);
			}
			j++;
		}
		i++;
	}
	return (player_count == 1);
}

int	parse_map(t_game *game, char **lines, int start_line)
{
	int		height;
	int		width;
	int		i;

	height = count_map_lines(lines, start_line);
	if (height == 0)
		return (0);
	width = get_max_width(lines, start_line, height);
	if (width == 0)
		return (0);
	game->map.grid = malloc(sizeof(char *) * (height + 1));
	if (!game->map.grid)
		return (0);
	i = 0;
	while (i < height)
	{
		game->map.grid[i] = normalize_map_line(lines[start_line + i], width);
		if (!game->map.grid[i])
			return (0);
		i++;
	}
	game->map.grid[height] = NULL;
	game->map.height = height;
	game->map.width = width;
	if (!validate_player_position(game, game->map.grid, height, width))
		return (0);
	return (1);
}