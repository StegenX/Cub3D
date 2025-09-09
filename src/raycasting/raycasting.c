/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stegen <stegen@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2025/09/09 02:41:28 by stegen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	init_ray(t_game *game, t_ray *ray, int x)
{
	double	camera_x;

	camera_x = 2 * x / (double)SCREEN_WIDTH - 1;
	ray->dir_x = game->player.dir_x + game->player.plane_x * camera_x;
	ray->dir_y = game->player.dir_y + game->player.plane_y * camera_x;
	ray->map_x = (int)game->player.x;
	ray->map_y = (int)game->player.y;
	if (ray->dir_x == 0)
		ray->delta_dist_x = 1e30;
	else
		ray->delta_dist_x = fabs(1 / ray->dir_x);
	if (ray->dir_y == 0)
		ray->delta_dist_y = 1e30;
	else
		ray->delta_dist_y = fabs(1 / ray->dir_y);
	ray->hit = 0;
}

// static void	calculate_step_and_side_dist(t_game *game, t_ray *ray)
// {
// 	if (ray->dir_x < 0)
// 	{
// 		ray->step_x = -1;
// 		ray->side_dist_x = (game->player.x - ray->map_x) * ray->delta_dist_x;
// 	}
// 	else
// 	{
// 		ray->step_x = 1;
// 		ray->side_dist_x = (ray->map_x + 1.0 - game->player.x) 
// 			* ray->delta_dist_x;
// 	}
// 	if (ray->dir_y < 0)
// 	{
// 		ray->step_y = -1;
// 		ray->side_dist_y = (game->player.y - ray->map_y) * ray->delta_dist_y;
// 	}
// 	else
// 	{
// 		ray->step_y = 1;
// 		ray->side_dist_y = (ray->map_y + 1.0 - game->player.y) 
// 			* ray->delta_dist_y;
// 	}
// }

// void	calculate_dda(t_game *game, t_ray *ray)
// {
// 	calculate_step_and_side_dist(game, ray);
// 	while (ray->hit == 0)
// 	{
// 		if (ray->side_dist_x < ray->side_dist_y)
// 		{
// 			ray->side_dist_x += ray->delta_dist_x;
// 			ray->map_x += ray->step_x;
// 			ray->side = 0;
// 		}
// 		else
// 		{
// 			ray->side_dist_y += ray->delta_dist_y;
// 			ray->map_y += ray->step_y;
// 			ray->side = 1;
// 		}
// 		if (game->map.grid[ray->map_y][ray->map_x] == '1')
// 			ray->hit = 1;
// 	}
// 	if (ray->side == 0)
// 		ray->perp_wall_dist = (ray->map_x - game->player.x 
// 				+ (1 - ray->step_x) / 2) / ray->dir_x;
// 	else
// 		ray->perp_wall_dist = (ray->map_y - game->player.y 
// 				+ (1 - ray->step_y) / 2) / ray->dir_y;
// }

static void	draw_ceiling_and_floor(t_game *game, int x, int draw_start, 
	int draw_end)
{
	int	y;

	y = 0;
	while (y < draw_start)
	{
		my_mlx_pixel_put(game, x, y, game->ceiling_color.rgb);
		y++;
	}
	y = draw_end;
	while (y < SCREEN_HEIGHT)
	{
		my_mlx_pixel_put(game, x, y, game->floor_color.rgb);
		y++;
	}
}

void	perform_raycasting(t_game *game)
{
	t_ray	ray;
	t_draw	draw_info;
	int		x;

	x = 0;
	while (x < SCREEN_WIDTH)
	{
		init_ray(game, &ray, x);
		calculate_dda(game, &ray);
		draw_info.line_height = (int)(SCREEN_HEIGHT / ray.perp_wall_dist);
		draw_info.draw_start = -draw_info.line_height / 2 + SCREEN_HEIGHT / 2;
		if (draw_info.draw_start < 0)
			draw_info.draw_start = 0;
		draw_info.draw_end = draw_info.line_height / 2 + SCREEN_HEIGHT / 2;
		if (draw_info.draw_end >= SCREEN_HEIGHT)
			draw_info.draw_end = SCREEN_HEIGHT - 1;
		draw_ceiling_and_floor(game, x, draw_info.draw_start, 
			draw_info.draw_end);
		render_texture(game, &ray, x);
		x++;
	}
}