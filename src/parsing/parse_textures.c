/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stegen <stegen@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2025/09/09 02:54:40 by stegen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static char	*extract_path(char *line)
{
	int		i;
	int		start;
	int		end;
	char	*path;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	while (line[i] && line[i] != ' ' && line[i] != '\t')
		i++;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	start = i;
	while (line[i] && line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
		i++;
	end = i;
	if (end == start)
		return (NULL);
	path = malloc(sizeof(char) * (end - start + 1));
	if (!path)
		return (NULL);
	i = 0;
	while (start + i < end)
	{
		path[i] = line[start + i];
		i++;
	}
	path[i] = '\0';
	return (path);
}

static int	set_texture_path(t_game *game, char *identifier, char *path)
{
	if (ft_strcmp(identifier, "NO") == 0)
	{
		if (game->north_texture_path)
			return (0);
		game->north_texture_path = ft_strdup(path);
	}
	else if (ft_strcmp(identifier, "SO") == 0)
	{
		if (game->south_texture_path)
			return (0);
		game->south_texture_path = ft_strdup(path);
	}
	else if (ft_strcmp(identifier, "WE") == 0)
	{
		if (game->west_texture_path)
			return (0);
		game->west_texture_path = ft_strdup(path);
	}
	else if (ft_strcmp(identifier, "EA") == 0)
	{
		if (game->east_texture_path)
			return (0);
		game->east_texture_path = ft_strdup(path);
	}
	else
		return (0);
	return (1);
}

int	check_texture_file(char *path)
{
	int	fd;

	if (!validate_image_format(path))
		return (0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	close(fd);
	return (1);
}

int	parse_textures(t_game *game, char *line)
{
	char	identifier[3];
	char	*path;

	if (!line || ft_strlen(line) < 2)
		return (0);
	identifier[0] = line[0];
	identifier[1] = line[1];
	identifier[2] = '\0';
	if (ft_strcmp(identifier, "NO") != 0 && ft_strcmp(identifier, "SO") != 0
		&& ft_strcmp(identifier, "WE") != 0 && ft_strcmp(identifier, "EA") != 0)
		return (0);
	path = extract_path(line);
	if (!path)
		return (0);
	if (!check_texture_file(path))
	{
		free(path);
		return (0);
	}
	if (!set_texture_path(game, identifier, path))
	{
		free(path);
		return (0);
	}
	free(path);
	return (1);
}