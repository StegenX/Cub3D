/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stegen <stegen@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2025/09/09 03:27:28 by stegen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static char	**read_file_lines(char *filename, int *line_count)
{
	int		fd;
	char	*line;
	char	**lines;
	int		capacity;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (NULL);
	lines = malloc(sizeof(char *) * 1000);
	if (!lines)
		return (NULL);
	*line_count = 0;
	capacity = 1000;
	while ((line = get_next_line(fd)) != NULL)
	{
		if (*line_count >= capacity - 1)
		{
			capacity *= 2;
			lines = realloc(lines, sizeof(char *) * capacity);
			if (!lines)
				return (NULL);
		}
		lines[*line_count] = line;
		(*line_count)++;
	}
	lines[*line_count] = NULL;
	close(fd);
	return (lines);
}

static int	is_map_line(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i])
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != 'N'
			&& line[i] != 'S' && line[i] != 'E' && line[i] != 'W'
			&& line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

static int	find_map_start(char **lines, int line_count)
{
	int	i;

	i = 0;
	while (i < line_count)
	{
		if (is_map_line(lines[i]) && ft_strlen(lines[i]) > 0)
			return (i);
		i++;
	}
	return (-1);
}

static int	process_config_line(t_game *game, char *line)
{
	char	*trimmed;

	if (!line)
		return (1);
	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed || ft_strlen(trimmed) == 0)
	{
		free(trimmed);
		return (1);
	}
	if (parse_textures(game, trimmed) || parse_colors(game, trimmed))
	{
		free(trimmed);
		return (1);
	}
	free(trimmed);
	return (0);
}

int	parse_file(t_game *game, char *filename)
{
	char	**lines;
	int		line_count;
	int		map_start;
	int		i;

	lines = read_file_lines(filename, &line_count);
	if (!lines)
		return (0);
	map_start = find_map_start(lines, line_count);
	if (map_start == -1)
	{
		free_string_array(lines);
		return (0);
	}
	i = 0;
	while (i < map_start)
	{
		if (!process_config_line(game, lines[i]))
		{
			free_string_array(lines);
			return (0);
		}
		i++;
	}
	if (!parse_map(game, lines, map_start))
	{
		free_string_array(lines);
		return (0);
	}
	free_string_array(lines);
	return (1);
}