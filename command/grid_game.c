#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define BUFFER 100
// Field the agents will play on
char grid[GRID_SIZE][GRID_SIZE];

// create structs with typedefs for player
typedef struct agent {
	int x_pos;
	int y_pos;
	int hp;
	char label;
} Agent;

// This is the state of Player before action attribute was processed 
typedef struct move {
	int x_cord;
	int y_cord;
	int hp_level;
	char action;
} Move;

Move moves_buffer[BUFFER];
int mbuf_idx = 0;

// Function Signatures
void init_agents(Agent *, Agent *);
void print_grid(Agent *, Agent *);
void fire_command(Agent *, Agent *);
void clear_screen(void);
void enemy_action(Agent *, Agent *);
void store_move(Agent *, char, Agent *);
void undo_last(Agent *);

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
		if(user_inp == 'w' || user_inp == 's' || user_inp == 'a' ||
		user_inp == 'd' || user_inp == 'f'){

		}
		switch (user_inp) {
			case 'w':
				if (player.y_pos > 0){
					grid[player.y_pos][player.x_pos] = '-';
					--player.y_pos;
				}
				break;
			case 's':
				if (player.y_pos < 4) {
					grid[player.y_pos][player.x_pos] = '-';
					player.y_pos++ ;
				}
				break;
			case 'a':
				if (player.x_pos > 0){
					grid[player.y_pos][player.x_pos] = '-';
					--player.x_pos;
				}
				break;
			case 'd':
				if (player.x_pos < 4){
					grid[player.y_pos][player.x_pos] = '-';
					player.x_pos++;
				}
				break;
			case 'f':
				// implement a fire that appears +1 on the x_pos
				fire_command(&player, &enemy);
				break;
			case '\n':
				continue;
			default:
				continue;
		}

		// Store user move
		moves_buffer[mbuf_idx++] = user_inp;
		clear_screen(); 
		printf("P hp: %d E hp: %d\n", player.hp, enemy.hp);
		print_grid(&player, &enemy);
		if (player.hp <= 0 || enemy.hp <= 0) {
			if (player.hp <= 0) {
				printf("Enemy Wins\n");
				break;
			}
			else{
				printf("You Win!\n");
				break;
			}
		}

		// Enemy turn
		enemy_action(&enemy, &player);
		clear_screen(); 
		// temp move to show list of moves made 
		for(int k = 0; k < mbuf_idx; k++){
			printf("%d: %c ", k + 1, moves_buffer[k]);
		}
		printf("\n");
		// end of temp
		printf("P hp: %d E hp: %d\n", player.hp, enemy.hp);
		print_grid(&player, &enemy);

		if (player.hp <= 0 || enemy.hp <= 0) {
			if (player.hp <= 0) {
				printf("Enemy Wins\n");
				break;
			}
			else{
				printf("You Win!\n");
				break;
			}
		}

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

void fire_command(Agent *s, Agent *t){
	// Do both agents shoot in the same direction? Maybe no
	if(s->label == 'P'){
		if(s->x_pos < 4){
			grid[s->y_pos][s->x_pos + 1] = '*';
		}
		if(t->y_pos == s->y_pos && t->x_pos == s->x_pos + 1){
			t->hp -= 10;
		}
	}
	if(s->label == 'E'){
		if(s->x_pos > 0){
			grid[s->y_pos][s->x_pos - 1] = '*';
		}
		if(t->y_pos == s->y_pos && t->x_pos == s->x_pos - 1){
			t->hp -= 10;
		}
	}
	// How much do we decrement if they are hit
}

void enemy_action(Agent *e, Agent *p){
	int move;
	move = rand() % 5; // there are 5 different moves that can be made
	switch (move) {
		case 0:
			if (e->y_pos > 0){
				grid[e->y_pos][e->x_pos] = '-';
				--e->y_pos;
			}
			break;
		case 1:
			if (e->y_pos < 4) {
				grid[e->y_pos][e->x_pos] = '-';
				e->y_pos++ ;
			}
			break;
		case 2:
			if (e->x_pos > 0){
				grid[e->y_pos][e->x_pos] = '-';
				--e->x_pos;
			}
			break;
		case 3:
			if (e->x_pos < 4){
				grid[e->y_pos][e->x_pos] = '-';
				e->x_pos++;
			}
			break;
		case 4:
			// implement a fire that appears +1 on the x_pos
			fire_command(e, p);
			break;
		default:
			break;
	}
}

void undo_last(Agent *player){

	// we need more player info in move_buffer
	// specifically what player position was at time of move
	// do we save that before doing the move? Makes sense but we don't want to
	// save junk moves, like keys that arent used for an action
	char last_inp = moves_buffer[--mbuf_idx];
	switch (last_inp) {
		case 'w':
			if (player->y_pos > 0){
				grid[player->y_pos][player->x_pos] = '-';
				--player->y_pos;
			}
			break;
		case 's':
			if (player->y_pos < 4) {
				grid[player->y_pos][player->x_pos] = '-';
				player->y_pos++ ;
			}
			break;
		case 'a':
			if (player->x_pos > 0){
				grid[player->y_pos][player->x_pos] = '-';
				--player->x_pos;
			}
			break;
		case 'd':
			if (player->x_pos < 4){
				grid[player->y_pos][player->x_pos] = '-';
				player->x_pos++;
			}
			break;
		case 'f':
			// implement a fire that appears +1 on the x_pos 
			//fire_command(&player, &enemy); // not sure what to do about enemy
			break;
		default:
			return;
	}
}

void store_move(Agent *p, char m, Agent *e){

}

void clear_screen(void){
	printf("\033[2J\033[1;1H");
	fflush(stdout);
}

// TODO's 
// * Print grid to cosole DONE
// * Init player and enemy to randomized points on the grid DONE
// * Implement move functions, w a s d DONE 
// * Implement attack function, f DONE
// * Enemy auotmated movements DONE
// * Enemy automated attack DONE
// * Decrement health when hit for any agent DONE
// * undo command
// 	a buffer of recorded actions, so an array of chars essentially
// * Define winner and end game DONE
