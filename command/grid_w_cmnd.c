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
	int dx;
	int dy;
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

void fire_command(Command *);
void undo_fire_command(Command *);
void store_move(Agent *, char, Agent *);
void undo_last(Agent *, Agent *);
Command handle_input(char, Agent *, Agent *);
Command enemy_action(Agent *, Agent *);
int check_winner(Agent *, Agent *);

// Make Command functions
Command make_move_command(char, Agent *);
Command make_fire_command(Agent *, Agent *);

void make_move(Command *);
void undo_move(Command *);


int main(void){
	// FOR DEBUGGING
	int debug = 1;
	// while (debug) {
	//
	// }
	// create Agents
	Agent player;
	Agent enemy;
	
	init_agents(&player, &enemy);
	print_grid(&player, &enemy);

	int user_inp;
	Command cmd;
	while ((user_inp = getchar()) != EOF && user_inp != 'q') {

		cmd = handle_input(user_inp, &player, &enemy);
		if(cmd.execute != NULL){
			cmd.execute(&cmd);
		}
		else{
			continue;
		}

		print_grid(&player, &enemy);
		if (check_winner(&player, &enemy)) {
			break;
		}

		// Enemy turn
		cmd = enemy_action(&enemy, &player);
		if (cmd.execute != NULL) {
			cmd.execute(&cmd);
		}
		else {
			continue;
		}
		print_grid(&player, &enemy);

		if (check_winner(&player, &enemy)) {
			break;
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

void fire_command(Command *self){
	// if(s->label == 'P'){
	// 	if(t->y_pos == s->y_pos && t->x_pos == s->x_pos + 1){
	// 		t->hp -= HIT_DMG;
	// 	}
	// }
	// if(s->label == 'E'){
	// 	if(t->y_pos == s->y_pos && t->x_pos == s->x_pos - 1){
	// 		t->hp -= HIT_DMG;
	// 	}
	// }
	// // How much do we decrement if they are hit
	self->target->hp -= self->target_damage;	
}

void undo_fire_command(Command *self){
	self->target->hp += self->target_damage;
}

Command enemy_action(Agent *e, Agent *p){

	Command out_cmd = {0};
	int move;
	move = rand() % 5; // there are 5 different moves that can be made
	switch (move) {
		case 0:
			out_cmd = make_move_command('w', e);
			break;
		case 1:
			out_cmd = make_move_command('s', e);
			break;
		case 2:
			out_cmd = make_move_command('a', e);
			break;
		case 3:
			out_cmd = make_move_command('d', e);
			break;
		case 4:
			out_cmd = make_fire_command(e, p);
			break;
		default:
			//out_cmd = make_move_command('z', e);
			out_cmd.execute = NULL;
			break;
	}
	return out_cmd;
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

Command make_fire_command(Agent *s, Agent *t){
	Command out_cmd = {0};

	out_cmd.shooter = s;
	out_cmd.target = t;
	out_cmd.target_damage = 0;
	out_cmd.execute = fire_command;
	out_cmd.undo = undo_fire_command;

	if(s->label == 'P'){
		if(t->y_pos == s->y_pos && t->x_pos == s->x_pos + 1){
			//t->hp -= HIT_DMG;
			out_cmd.target_damage = HIT_DMG;
		}
	}
	if(s->label == 'E'){
		if(t->y_pos == s->y_pos && t->x_pos == s->x_pos - 1){
			//t->hp -= HIT_DMG;
			out_cmd.target_damage = HIT_DMG;
			
		}
	}
	return out_cmd;
	
}

Command make_move_command(char move, Agent *a){
	Command out_cmd = {0};

	out_cmd.shooter = a;
	out_cmd.execute = make_move;
	out_cmd.undo = undo_move;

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
			out_cmd.execute = NULL;
			break;
	}
	return out_cmd;
}

void clear_screen(void){
	printf("\033[2J\033[1;1H");
	fflush(stdout);
}

Command handle_input(char move, Agent *player, Agent *enemy){
	Command out_cmd = {0};

	switch (move) {
		case 'w':
		case 's':
		case 'a':
		case 'd':
			out_cmd = make_move_command(move, player);
			break;
		case 'f':
			out_cmd = make_fire_command(player, enemy);
			break;
		default:
			out_cmd.execute = NULL;
			break;
	}

	return out_cmd;
}

int check_winner(Agent *p, Agent *e){
	if(p->hp <= 0 || e->hp <= 0){
		if(p->hp <= 0){
			printf("Enemy Wins!\n");
			return 1;
		}
		else{
			printf("Player Wins!\n");
			return 1;
		}
	}
	return 0;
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
