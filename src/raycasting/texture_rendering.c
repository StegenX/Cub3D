/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_rendering.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static t_texture	*get_wall_texture(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->dir_x > 0)
			return (&game->textures[3]);
		else
			return (&game->textures[2]);
	}
	else
	{
		if (ray->dir_y > 0)
			return (&game->textures[1]);
		else
			return (&game->textures[0]);
	}
}

static void	calculate_wall_x(t_game *game, t_ray *ray, t_draw *draw)
{
	if (ray->side == 0)
		draw->wall_x = game->player.y + ray->perp_wall_dist * ray->dir_y;
	else
		draw->wall_x = game->player.x + ray->perp_wall_dist * ray->dir_x;
	draw->wall_x -= floor(draw->wall_x);
}

static void	calculate_texture_x(t_ray *ray, t_draw *draw, t_texture *texture)
{
	draw->tex_x = (int)(draw->wall_x * (double)texture->width);
	if (ray->side == 0 && ray->dir_x > 0)
		draw->tex_x = texture->width - draw->tex_x - 1;
	if (ray->side == 1 && ray->dir_y < 0)
		draw->tex_x = texture->width - draw->tex_x - 1;
}

static void	draw_textured_line(t_game *game, t_draw *draw, 
		t_texture *texture, int x)
{
	int		y;
	int		color;

	draw->step = 1.0 * texture->height / draw->line_height;
	draw->tex_pos = (draw->draw_start - SCREEN_HEIGHT / 2 
			+ draw->line_height / 2) * draw->step;
	y = draw->draw_start;
	while (y < draw->draw_end)
	{
		draw->tex_y = (int)draw->tex_pos & (texture->height - 1);
		draw->tex_pos += draw->step;
		color = get_texture_color(texture, draw->tex_x, draw->tex_y);
		my_mlx_pixel_put(game, x, y, color);
		y++;
	}
}

void	render_texture(t_game *game, t_ray *ray, int x)
{
	t_draw		draw_info;
	t_texture	*texture;

	texture = get_wall_texture(game, ray);
	draw_info.line_height = (int)(SCREEN_HEIGHT / ray->perp_wall_dist);
	draw_info.draw_start = -draw_info.line_height / 2 + SCREEN_HEIGHT / 2;
	if (draw_info.draw_start < 0)
		draw_info.draw_start = 0;
	draw_info.draw_end = draw_info.line_height / 2 + SCREEN_HEIGHT / 2;
	if (draw_info.draw_end >= SCREEN_HEIGHT)
		draw_info.draw_end = SCREEN_HEIGHT - 1;
	calculate_wall_x(game, ray, &draw_info);
	calculate_texture_x(ray, &draw_info, texture);
	draw_textured_line(game, &draw_info, texture, x);
}