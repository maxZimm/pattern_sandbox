#include "raylib.h"
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 450
#define PLAYER_HW 30

typedef struct Player {
	//Rectangle rect;
	float pos_x;
	float pos_y;
	float velocity;
	bool is_grounded;
	int hp;
} Player;

struct input {
	bool move_left;
	bool move_right;
	bool jumping;
};

Player player = {0};

void draw_screen(void);
void update_game(void);
void init_player(void);



int main(void){

	InitWindow(WIDTH, HEIGHT, "Observer Pain");
	SetTargetFPS(60);

	init_player();

	while (!WindowShouldClose()) {
		
		update_game();
		BeginDrawing();
		draw_screen();
		EndDrawing();
	}

	CloseWindow();

	return 0;
}

void draw_screen(void){

	ClearBackground(BLACK);

	DrawRectangle(player.pos_x, player.pos_y, PLAYER_HW, PLAYER_HW, BLUE);
}

void update_game(void){
	if(IsKeyDown(KEY_A)){
		player.pos_x -= 10;
	}
	if(IsKeyDown(KEY_D)){
		player.pos_x += 10;
	}
	if(IsKeyPressed(KEY_SPACE)){

	}
}

void init_player(void){

	player.pos_x = (int) WIDTH * 0.5;
	player.pos_y = (int) HEIGHT * 0.5;
	player.hp = 100;
}

// TODO
// basic game window
// 	background color
// 	player
// 	ledge
// 	redspike
// 	gold box
