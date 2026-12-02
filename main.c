#include "cub3d.h"

void error_exit(const char *message, t_game *game, char *line)
{
	printf("Error\n%s\n", message);
	if (line)
		free(line);
	if (game->tex.no_path)
		free(game->tex.no_path);
	if (game->tex.so_path)
		free(game->tex.so_path);
	if (game->tex.we_path)
		free(game->tex.we_path);
	if (game->tex.ea_path)
		free(game->tex.ea_path);
	if (game->map.raw_data)
		free(game->map.raw_data);
	if (game->map.grid)
		free_matrix(game->map.grid);
	exit(1);
}

static void	free_game(t_game *game)
{
	if (game->tex.no_path)
		free(game->tex.no_path);
	if (game->tex.so_path)
		free(game->tex.so_path);
	if (game->tex.we_path)
		free(game->tex.we_path);
	if (game->tex.ea_path)
		free(game->tex.ea_path);
	if (game->map.raw_data)
		free(game->map.raw_data);
	if (game->map.grid)
		free_matrix(game->map.grid);
}

static void init_struct(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	game->tex.floor_color = -1;  
	game->tex.ceiling_color = -1;
	game->map.raw_data = NULL;
	game->map.grid = NULL;
}

static void	print_debug_info(t_game *game)
{
	int	i;

	printf("=== PARSEO OK ===\n");
	printf("NO: %s\nSO: %s\nWE: %s\nEA: %s\n",
		game->tex.no_path, game->tex.so_path,
		game->tex.we_path, game->tex.ea_path);
	printf("Floor: 0x%06X | Ceiling: 0x%06X\n",
		game->tex.floor_color, game->tex.ceiling_color);
	printf("Player: (x=%.0f, y=%.0f) dir='%c'\n",
		game->player.pos_x, game->player.pos_y, game->map.p_dir);
	printf("Map (%d rows):\n", game->map.height);
	i = 0;
	while (game->map.grid && game->map.grid[i])
	{
		printf("%s\n", game->map.grid[i]);
		i++;
	}
}

int	main (int argc, char **argv)
{
	if(argc != 2)
	{
		printf("Error\nInvalid number of arguments.\n");
		return 1;
	}
	t_game game;
	init_struct(&game);
	parse_cub(&game, argv[1]);
	//init_mlx(&game);
	//start_game(&game);
	print_debug_info(&game);
	free_game(&game);
	return 0;
}
