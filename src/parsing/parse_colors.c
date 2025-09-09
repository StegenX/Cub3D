/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors_fixed.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static char	*ft_strndup(const char *s, int n)
{
	char	*dup;
	int		i;

	if (!s)
		return (NULL);
	dup = malloc(sizeof(char) * (n + 1));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < n && s[i])
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

static int	parse_rgb_values(char *color_str, t_color *color)
{
	char	**rgb_parts;
	int		i;

	rgb_parts = ft_split(color_str, ',');
	if (!rgb_parts)
		return (0);
	i = 0;
	while (rgb_parts[i])
		i++;
	if (i != 3)
	{
		free_string_array(rgb_parts);
		return (0);
	}
	color->r = ft_atoi(rgb_parts[0]);
	color->g = ft_atoi(rgb_parts[1]);
	color->b = ft_atoi(rgb_parts[2]);
	free_string_array(rgb_parts);
	if (color->r < 0 || color->r > 255 || color->g < 0 || color->g > 255
		|| color->b < 0 || color->b > 255)
		return (0);
	color->rgb = create_rgb(color->r, color->g, color->b);
	return (1);
}

static char	*extract_color_values(char *line)
{
	int		i;
	int		start;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	while (line[i] && line[i] != ' ' && line[i] != '\t')
		i++;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	start = i;
	while (line[i] && line[i] != '\n')
		i++;
	if (i == start)
		return (NULL);
	return (ft_strndup(line + start, i - start));
}

int	parse_colors(t_game *game, char *line)
{
	char	*color_values;

	if (!line || ft_strlen(line) < 2)
		return (0);
	color_values = extract_color_values(line);
	if (!color_values)
		return (0);
	if (line[0] == 'F')
	{
		if (game->floor_color.rgb != -1)
		{
			free(color_values);
			return (0);
		}
		if (!parse_rgb_values(color_values, &game->floor_color))
		{
			free(color_values);
			return (0);
		}
	}
	else if (line[0] == 'C')
	{
		if (game->ceiling_color.rgb != -1)
		{
			free(color_values);
			return (0);
		}
		if (!parse_rgb_values(color_values, &game->ceiling_color))
		{
			free(color_values);
			return (0);
		}
	}
	else
	{
		free(color_values);
		return (0);
	}
	free(color_values);
	return (1);
}