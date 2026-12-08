#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5

// Field the agents will play on
char grid[GRID_SIZE][GRID_SIZE];

// create structs with typedefs for player
typedef struct agent {
	int x_pos;
	int y_pos;
	int hp;
	char label;
} Agent;

void init_agents(Agent *, Agent *);
void print_grid(Agent *, Agent *);

int main(void){
	// populate grid with 0 chars
	for(int i = 0; i < GRID_SIZE; i++){
		for(int j = 0; j < GRID_SIZE; j++){
			grid[i][j] = '-';
		}
	}

	// create Agents
	Agent player;
	Agent enemy;
	
	init_agents(&player, &enemy);
	print_grid(&player, &enemy);

	int user_inp;
	while ((user_inp = getchar()) != EOF && user_inp != 'q') {
		if(user_inp == '\n') continue;
		printf("%c was received\n", user_inp);
		print_grid(&player, &enemy);
	}
	return EXIT_SUCCESS;
}

void init_agents(Agent *p, Agent *e){
	srand(time(NULL));
	int px, py, ex, ey;
	px = rand() % GRID_SIZE;
	py = rand() % GRID_SIZE;

	ey = rand() % GRID_SIZE;
	while (ey == py) {
		ey = rand() % GRID_SIZE;
	}
	ex = rand() % GRID_SIZE;

	p->x_pos = px;
	p->y_pos = py;
	p->hp = 100;
	p->label = 'P';

	e->x_pos = ex;
	e->y_pos = ey;
	e->hp = 100;
	e->label = 'E';
}

void print_grid(Agent *p, Agent *e) {
	grid[p->y_pos][p->x_pos] = p->label;
	grid[e->y_pos][e->x_pos] = e->label;
	for (int i = 0; i < GRID_SIZE; i++) {
		for (int j = 0; j < GRID_SIZE; j++) {
			printf("%c", grid[i][j]);
		}
		printf("\n");
	}
}
// TODO's 
// * Print grid to cosole
// * Init player and enemy to randomized points on the grid
// * Implement move functions, w a s d 
// * Implement attack function, f
