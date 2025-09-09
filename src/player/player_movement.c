/* ************************************************************************** */
/*                                                                            */
/*   player_movement_updated.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2023/12/01 10:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	init_player(t_game *game, char direction, int x, int y)
{
	game->player.x = (double)x + 0.5;
	game->player.y = (double)y + 0.5;
	set_player_direction(game, direction);
}

static int	is_valid_move(t_game *game, double new_x, double new_y)
{
	int	map_x;
	int	map_y;

	map_x = (int)new_x;
	map_y = (int)new_y;
	if (map_x < 0 || map_x >= game->map.width 
		|| map_y < 0 || map_y >= game->map.height)
		return (0);
	if (game->map.grid[map_y][map_x] == '1')
		return (0);
	return (1);
}

void	move_player(t_game *game, double move_x, double move_y)
{
	double	new_x;
	double	new_y;

	new_x = game->player.x + move_x;
	new_y = game->player.y + move_y;
	if (is_valid_move(game, new_x, game->player.y))
		game->player.x = new_x;
	if (is_valid_move(game, game->player.x, new_y))
		game->player.y = new_y;
}

void	move_forward(t_game *game)
{
	move_player(game, game->player.dir_x * PLAYER_SPEED, 
		game->player.dir_y * PLAYER_SPEED);
}

void	move_backward(t_game *game)
{
	move_player(game, -game->player.dir_x * PLAYER_SPEED, 
		-game->player.dir_y * PLAYER_SPEED);
}

void	move_left(t_game *game)
{
	move_player(game, game->player.dir_y * PLAYER_SPEED, 
		-game->player.dir_x * PLAYER_SPEED);
}

void	move_right(t_game *game)
{
	move_player(game, -game->player.dir_y * PLAYER_SPEED, 
		game->player.dir_x * PLAYER_SPEED);
}