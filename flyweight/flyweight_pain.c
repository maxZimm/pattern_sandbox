#include <stdlib.h>

#define WORLD_SIZE 1000

typedef struct {
	int x, y;

	char name[32];
	char glyph;
	char color_code[16];
	int movement_cost;
	int is_passable;
	double foliage_density;
	char description[128];
} Tile;

const Tile GRASS_TILE = {.x=0, .y=0, .name="grass", .glyph='G', .color_code="\e[1;92m", .movement_cost=1,
	.is_passable=1, .foliage_density=0.5, .description="short green spiky stuff"};

const Tile DIRT_TILE = {.x=0, .y=0, .name="dirt", .glyph='D', .color_code="\e[1;33m", .movement_cost=2,
	.is_passable=1, .foliage_density=0.1, .description="brown flat stuff"}; 

const Tile FLOWER_TILE = {.x=0, .y=0, .name="flower", .glyph='F', .color_code="\e[1;35m", .movement_cost=1,
	.is_passable=0, .foliage_density=1.0, .description="pretty petaly stuff"};

const Tile WATER_TILE = {.x=0, .y=0, .name="water", .glyph='W', .color_code="\e[1;36m", .movement_cost=4,
	.is_passable=0, .foliage_density=0.0, .description="blue wet liquidy stuff" };


void populate_world(Tile *);
void print_window(int, int);

int main(void){

	Tile *world = malloc(sizeof(Tile) * WORLD_SIZE * WORLD_SIZE);

	populate_world(world);

	return EXIT_SUCCESS;
}

void populate_world(Tile *world){

	int lim = WORLD_SIZE * WORLD_SIZE;
	for(int i = 0; i < lim; i++){
		int x = i % WORLD_SIZE;
		int y = i / WORLD_SIZE; 
		if(rand() == 0){
			world[i] = DIRT_TILE;
			world[i].x = x;
			world[i].y = y;
		}
		else {
			world[i] = GRASS_TILE;
			world[i].x = x;
			world[i].y = y;
		}
	}
}

void print_windwo(int x, int y){
	// print a 20 x 20 grid of tiles from world
	
}
// Todo
// Struct for a terrain tile
// * needs fields: name, glyph, colorcode, description, x, y, 
// Create function to print a 20 x 20 grid of a given point in the world
