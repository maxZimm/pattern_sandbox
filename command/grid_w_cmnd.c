#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define BUFFER 100
#define HIT_DMG 10

// create structs with typedefs for player
typedef struct agent {
	int x_pos;
	int y_pos;
	int hp;
	char label;
} Agent;

// Command structure
typedef struct Command Command;

struct Command {
	void (*execute)(Command *self);
	void (*undo)(Command *self);

	Agent *shooter;
	int dx, dy;
	Agent *target;
	int target_damage;
};


Command moves_buffer[BUFFER];
int mbuf_idx = 0;

// Function Signatures
//===========================
void init_agents(Agent *, Agent *);

// Display functions
void print_grid(Agent *, Agent *);
void clear_screen(void);

void fire_command(Agent *, Agent *);
void store_move(Agent *, char, Agent *);
void undo_last(Agent *, Agent *);
Command handle_input(char, Agent *, Agent *);
Command enemy_action(Agent *, Agent *);

// Make Command functions
Command make_move_command(char, Agent *);
Command make_fire_command(char, Agent *, Agent *);

// Agent movement commands TO BE DELETED
void move_up(Agent *);
void move_down(Agent *);
void move_left(Agent *);
void move_right(Agent *);
// End TO BE DELETED
void make_move(Command *);
void undo_move(Command *);


int main(void){
	// create Agents
	Agent player;
	Agent enemy;
	
	init_agents(&player, &enemy);
	print_grid(&player, &enemy);

	int user_inp;
	Command cmd;
	while ((user_inp = getchar()) != EOF && user_inp != 'q') {

		cmd = handle_input(user_inp, &player, &enemy);
		if(cmd.execute){
			cmd.execute(&cmd);
		}
		else{
			continue;
		}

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
		cmd = enemy_action(&enemy, &player);
		if (cmd.execute) {
			cmd.execute(&cmd);
		}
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

	clear_screen(); 
	printf("Px: %d Py: %d Ex: %d Ey: %d\n", p->x_pos, p->y_pos, e->x_pos, e->y_pos);
	printf("P hp: %d E hp: %d\n", p->hp, e->hp);
	for (int i = 0; i < GRID_SIZE; i++) {
		for (int j = 0; j < GRID_SIZE; j++) {
			if(i == p->y_pos && j == p->x_pos){
				printf("%c", p->label);
			}
			else if(i == e->y_pos && j == e->x_pos){
				printf("%c", e->label);
			}
			else{
				printf("-");
			}
		}
		printf("\n");
	}
}

void fire_command(Agent *s, Agent *t){
	// Do both agents shoot in the same direction? Maybe no
	if(s->label == 'P'){
		if(t->y_pos == s->y_pos && t->x_pos == s->x_pos + 1){
			t->hp -= HIT_DMG;
		}
	}
	if(s->label == 'E'){
		if(t->y_pos == s->y_pos && t->x_pos == s->x_pos - 1){
			t->hp -= HIT_DMG;
		}
	}
	// How much do we decrement if they are hit
}

Command enemy_action(Agent *e, Agent *p){
	int move;
	move = rand() % 5; // there are 5 different moves that can be made
	switch (move) {
		case 0:
			return make_move_command('w', e);
		case 1:
			return make_move_command('s', e);
		case 2:
			return make_move_command('a', e);
		case 3:
			return make_move_command('d', e);
		case 4:
			printf("pew pew!\n");
			break;
		default:
			break;
	}
}

// void undo_last(Agent *player, Agent *enemy){
//
// 	// we need more player info in move_buffer
// 	// specifically what player position was at time of move
// 	// do we save that before doing the move? Makes sense but we don't want to
// 	// save junk moves, like keys that arent used for an action
// 	Move last_inp = moves_buffer[--mbuf_idx];
// 	switch (last_inp.action) {
// 		case 'w':
// 			// undo move up (y_cord - 1) so y_pos += 1
// 			if (last_inp.y_cord > 0){
// 				player->y_pos++;
// 			}
// 			break;
// 		case 's':
// 			if (last_inp.y_cord < 4) {
// 				--player->y_pos;
// 			}
// 			break;
// 		case 'a':
// 			if (last_inp.x_cord > 0){
// 				player->x_pos++;
// 			}
// 			break;
// 		case 'd':
// 			if (last_inp.x_cord < 4){
// 				--player->x_pos;
// 			}
// 			break;
// 		case 'f':
// 			// implement a fire that appears +1 on the x_pos 
// 			if(enemy->hp < last_inp.enemy_hp_level){
// 				enemy->hp += HIT_DMG; 
// 			}
// 			break;
// 		default:
// 			return;
// 	}
// }
//
void make_move(Command *self){
	self->shooter->x_pos += self->dx;
	self->shooter->y_pos += self->dy;
}

void undo_move(Command *self){
	self->shooter->x_pos -= self->dx;
	self->shooter->y_pos -= self->dy;
}

Command make_move_command(char move, Agent *a){
	Command out_cmd = {0};

	switch (move) {
		case 'w':
			if(a->y_pos > 0){
				out_cmd.dy = -1;
			}
			else {
				out_cmd.dy = 0;
			}
			out_cmd.dx = 0;
			break;
		case 's':
			if(a->y_pos < (GRID_SIZE - 1)){
				out_cmd.dy = 1;
			}
			else {
				out_cmd.dy = 0;
			}
			out_cmd.dx = 0;
			break;
		case 'a':
			if(a->x_pos > 0){
				out_cmd.dx = -1;
			}
			else {
				out_cmd.dx = 0;
			}
			out_cmd.dy = 0;
			break;
		case 'd':
			if (a->x_pos < (GRID_SIZE - 1)) {
				out_cmd.dx = 1;
			}
			else {
				out_cmd.dx = 0;
			}
			out_cmd.dy = 0;
			break;
		default:
			out_cmd.dx = 0;
			out_cmd.dy = 0;
			break;
	}
	out_cmd.shooter = a;
	out_cmd.execute = make_move;
	out_cmd.undo = undo_move;
	return out_cmd;
}

void clear_screen(void){
	printf("\033[2J\033[1;1H");
	fflush(stdout);
}

Command handle_input(char move, Agent *player, Agent *enemy){
	switch (move) {
		case 'w':
		case 's':
		case 'a':
		case 'd':
			return make_move_command(move, player);
		case 'f':
			printf("pew pew!\n");

		default:

	}
}

// TODO's 
// Define a struct for holding commands
// * It will have 2 function pointers that return void and take a Command struct pointer as an arguement
// * It will have fields for Agent shooter and Agent target
// * Fields for deltaX and deltaY and damage_to_target
// Define a move_command, takes a Command struct pointer as an arguement and uses the Agent field and dx dy fields to update Agents x_pos and y_pos fields
// Define a fire_command, takes a Command struct pointer as a arguement and uses the Agent shooter and target fields to determine if shooter dealt damage
// Define a make_move_command-> returns a Command struct 
// Define a make_fire_command-> returns a Command struct
