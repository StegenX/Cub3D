/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stegen <stegen@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/01 10:00:00 by user              #+#    #+#             */
/*   Updated: 2025/09/09 02:58:45 by stegen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <math.h>
# include <fcntl.h>
# include <string.h>
# include "/usr/local/minilibx-linux/mlx.h"

/* Constants */
# define SCREEN_WIDTH 1024
# define SCREEN_HEIGHT 768
# define TEXTURE_SIZE 64
# define FOV 60
# define PLAYER_SPEED 0.05
# define ROTATION_SPEED 0.03
# define ESC_KEY 65307
# define W_KEY 119
# define A_KEY 97
# define S_KEY 115
# define D_KEY 100
# define LEFT_ARROW 65361
# define RIGHT_ARROW 65363
# define NORTH 'N'
# define SOUTH 'S'
# define EAST 'E'
# define WEST 'W'
# define WALL '1'
# define EMPTY '0'
# define SPACE ' '

/* Error messages */
# define ERR_MALLOC "Error: Memory allocation failed"
# define ERR_FILE_NOT_FOUND "Error: File not found"
# define ERR_INVALID_MAP "Error: Invalid map"
# define ERR_INVALID_TEXTURE "Error: Invalid texture"
# define ERR_INVALID_COLOR "Error: Invalid color"
# define ERR_MLX_INIT "Error: MLX initialization failed"

/* Structures */
typedef struct s_point
{
	double	x;
	double	y;
}	t_point;

typedef struct s_color
{
	int	r;
	int	g;
	int	b;
	int	rgb;
}	t_color;

typedef struct s_texture
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}	t_texture;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	side_dist_x;
	double	side_dist_y;
	double	perp_wall_dist;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
}	t_ray;

typedef struct s_draw
{
	int		line_height;
	int		draw_start;
	int		draw_end;
	double	wall_x;
	int		tex_x;
	int		tex_y;
	double	step;
	double	tex_pos;
}	t_draw;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*img_addr;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
	t_player	player;
	t_map		map;
	t_texture	textures[4];
	t_color		floor_color;
	t_color		ceiling_color;
	char		*north_texture_path;
	char		*south_texture_path;
	char		*west_texture_path;
	char		*east_texture_path;
}	t_game;

/* Function prototypes */

/* Main */
int		main(int argc, char **argv);

/* Parsing */
int		parse_file(t_game *game, char *filename);
int		parse_textures(t_game *game, char *line);
int		parse_colors(t_game *game, char *line);
int		parse_map(t_game *game, char **lines, int start_line);
int		validate_map(t_game *game);

/* Raycasting */
void	perform_raycasting(t_game *game);
void	init_ray(t_game *game, t_ray *ray, int x);
void	calculate_dda(t_game *game, t_ray *ray);
void	render_texture(t_game *game, t_ray *ray, int x);

/* Rendering */
int		create_rgb(int r, int g, int b);
void	my_mlx_pixel_put(t_game *game, int x, int y, int color);
int		get_texture_color(t_texture *texture, int x, int y);
void	draw_vertical_line(t_game *game, int x, int start, int end, int color);

/* Image Utils */
void	clear_image(t_game *game);
void	render_background(t_game *game);
int		validate_image_format(char *path);
void	destroy_images(t_game *game);

/* Player */
void	init_player(t_game *game, char direction, int x, int y);
void	move_player(t_game *game, double move_x, double move_y);
void	rotate_player(t_game *game, double angle);
void	rotate_left(t_game *game);
void	rotate_right(t_game *game);
void	set_player_direction(t_game *game, char direction);

/* MLX Utils */
int		init_mlx(t_game *game);
int		load_texture(t_game *game, t_texture *texture, char *path);
int		close_game(t_game *game);
int		key_handler(int key, t_game *game);

/* Utils */
char	*get_next_line(int fd);
char	**ft_split(char const *s, char c);
char	*ft_strdup(const char *s1);
// char	*ft_strndup(const char *s, int n);
int		ft_strlen(const char *s);
char	*ft_strtrim(char const *s1, char const *set);
int		ft_strcmp(const char *s1, const char *s2);
int		ft_atoi(const char *str);

/* Error handling */
void	error_exit(char *message);
void	cleanup_game(t_game *game);
void	free_string_array(char **array);

#endif