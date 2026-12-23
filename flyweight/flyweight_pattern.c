#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORLD_SIZE 1000
#define WINDOW_DIM 20
#define WINDOW_R WINDOW_DIM / 2

typedef struct {
	char name[32];
	char glyph;
	char color_code[16];
	int movement_cost;
	int is_passable;
	double foliage_density;
	char description[128];
} TileModel;

typedef struct {
	int x, y;
	const TileModel *model;
} Tile;

typedef struct Agent {
	int x_pos;
	int y_pos;
	char glyph;
} Agent;

typedef struct Command Command;

struct Command {
	void (*execute)(Command *self);
	void (*undo)(Command *self);

	Agent *agent;
	int dx;
	int dy;
};


const TileModel GRASS_TILE = { .name="grass", .glyph='G', .color_code="\e[1;92m", .movement_cost=1,
	.is_passable=1, .foliage_density=0.5, .description="short green spiky stuff"};

const TileModel DIRT_TILE = { .name="dirt", .glyph='D', .color_code="\e[1;33m", .movement_cost=2,
	.is_passable=1, .foliage_density=0.1, .description="brown flat stuff"}; 

const TileModel FLOWER_TILE = { .name="flower", .glyph='F', .color_code="\e[1;35m", .movement_cost=1,
	.is_passable=0, .foliage_density=1.0, .description="pretty petaly stuff"};

const TileModel WATER_TILE = { .name="water", .glyph='W', .color_code="\e[1;36m", .movement_cost=4,
	.is_passable=0, .foliage_density=0.0, .description="blue wet liquidy stuff" };


void populate_world(Tile *);
void stamp_blob(Tile *, int, int, int, const TileModel*);
void print_window(int, int, Tile *, Agent *);
void init_agent(Agent *);
Command handle_input(char, Agent *);
Command make_move_command(char, Agent *);
void make_move(Command *);
void clear_screen(void);

int main(void){

	srand(42);
	Tile *world = malloc(sizeof(Tile) * WORLD_SIZE * WORLD_SIZE);

	populate_world(world);
	Agent player;
	init_agent(&player);

	char user_input;
	Command cmd;

	print_window(player.x_pos, player.y_pos, world, &player);
	while ((user_input = getchar()) != EOF && user_input != 'q') {
		
		cmd = handle_input(user_input, &player);
		if(cmd.execute != NULL){
			cmd.execute(&cmd);
		}
		print_window(player.x_pos, player.y_pos, world, &player);
	}

	float memusage = (sizeof(Tile) * WORLD_SIZE * WORLD_SIZE / (1024.0 * 1024.0));
	printf("Mem used: %.2f MB\n", memusage);
	free(world);
	return EXIT_SUCCESS;
}

void populate_world(Tile *world){

	int lim = WORLD_SIZE * WORLD_SIZE;
	for(int i = 0; i < lim; i++){
		int x = i % WORLD_SIZE;
		int y = i / WORLD_SIZE; 
		world[i] = (Tile){.x = x, .y = y, .model = &GRASS_TILE};
	}

	// Stamp blobs around
	int num_blobs = 15000;
	for(int i = 0; i < num_blobs; i++){
		int cx = rand()	% WORLD_SIZE;
		int cy = rand() % WORLD_SIZE;
		int r = 2 + (rand() % 8); 

		int roll = rand() % 10; 
		if(roll < 4){
			stamp_blob(world, cx, cy, r, &DIRT_TILE);
		}
		else if (roll < 7) {
			stamp_blob(world, cx, cy, r, &WATER_TILE);
		}
		else {
			stamp_blob(world, cx, cy, r, &FLOWER_TILE);
		}
	}
}

void print_window(int x, int y, Tile *world, Agent *player){
	// print a 20 x 20 grid of tiles from world
	// int i;
	//
	// i = y * WORLD_SIZE + (x);

	Tile print_tile;

	clear_screen();
	if(y > WINDOW_R && x > WINDOW_R){
		for(int j = (y - WINDOW_R); j < (y + WINDOW_R); j++){
			for (int k = (x - WINDOW_R); k < (x + WINDOW_R); k++) {
				if (j == y && k == x) {
					printf("%s%c", "\e[1;31m", player->glyph);
				}
				else {
					int out = j * WORLD_SIZE + k;
					print_tile = world[out];
					printf("%s%c", print_tile.model->color_code, print_tile.model->glyph);
				
				}
						
			}
			printf("\e[0m\n");

		}
		printf("\e[0m\n");
	}
	else {
		printf("-");
	}
	
	printf("X: %d Y: %d\n", player->x_pos, player->y_pos);
	
}

void stamp_blob(Tile *world, int cx, int cy, int radius, const TileModel *tile_model){
	int r2 = radius * radius;

	for(int dy = -radius; dy <= radius; dy++){
		for(int dx = -radius; dx <= radius; dx++){
			int x = cx + dx;
			int y = cy + dy;

			//Skip boundaries
			if(x < 0 || x >= WORLD_SIZE || y < 0 || y >= WORLD_SIZE) continue;
			if(dx * dx + dy * dy > r2 - (rand() % (radius + 1))) continue;

			int idx = y * WORLD_SIZE + x;
			world[idx] = (Tile){.x = x, .y = y, .model = tile_model};
			//world[idx].x = x;
			//world[idx].y = y;
		}
	}
}

void init_agent(Agent *a){
	int x, y;
	x = rand() % WORLD_SIZE;
	y = rand() % WORLD_SIZE;
	a->x_pos = x;
	a->y_pos = y;
	a->glyph = 'X';
}

Command handle_input(char move, Agent *a){
	Command out_cmd = {0};

	switch (move) {
		case 'w':
		case 's':
		case 'a':
		case 'd':
			out_cmd = make_move_command(move, a);
			break;
		default:
			out_cmd.execute = NULL;

	}
	return out_cmd;
}

Command make_move_command(char move, Agent *a){
	Command out_cmd = {0};

	out_cmd.agent = a;
	out_cmd.execute = make_move;

	switch (move) {
		case 'w':
			if(a->y_pos > 0){
				out_cmd.dy = -1;
			}
			break;
		case 's':
			if(a->y_pos < WORLD_SIZE - 1){
				out_cmd.dy = 1;
			}
			break;
		case 'a':
			if(a->x_pos > 0){
				out_cmd.dx = -1;
			}
			break;
		case 'd':
			if(a->x_pos < WORLD_SIZE - 1){
				out_cmd.dx = 1;
			}
			break;
		default:
			out_cmd.execute = NULL;
	}

	return out_cmd;
}

void make_move(Command *cmd){
	cmd->agent->x_pos += cmd->dx;
	cmd->agent->y_pos += cmd->dy;
}

void clear_screen(void){
	printf("\033[2J\033[1;1H");
	fflush(stdout);
}
// Todo
// Struct for a terrain tile
// * needs fields: name, glyph, colorcode, description, x, y, 
// Create function to print a 20 x 20 grid of a given point in the world
