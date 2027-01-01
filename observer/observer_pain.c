#include "raylib.h"
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 450
#define PLAYER_HW 30
#define MOVE_DELTA 5
#define JUMP_DELTA 0.55
#define DAMAGE 10

typedef struct Player {
	//Rectangle rect;
	float pos_x;
	float pos_y;
	float velocity;
	float gravity;
	bool is_grounded;
	bool is_jumping;
	int hp;
	int direction;
} Player;

struct input {
	bool move_left;
	bool move_right;
	bool jumping;
};

// Global Vars
Player player = {0};
Rectangle platform = {((float) WIDTH / 4) - (((float)WIDTH / 4) / 2 ), HEIGHT - (2 * PLAYER_HW), WIDTH - ((float) WIDTH / 4), PLAYER_HW};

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

	// Draw Player
	DrawRectangle(player.pos_x, player.pos_y, PLAYER_HW, PLAYER_HW, BLUE);
	DrawRectangle(platform.x, platform.y, platform.width, platform.height, GRAY);
}

void update_game(void){
	if(IsKeyDown(KEY_A) && !player.is_jumping){
		player.direction = -1;
		player.pos_x -= MOVE_DELTA;
	}
	if(IsKeyDown(KEY_D) && !player.is_jumping){
		player.direction = 1;
		player.pos_x += MOVE_DELTA;
	}
	if(IsKeyPressed(KEY_SPACE) && player.is_grounded){

		player.is_grounded = false;
		player.is_jumping = true;
		player.velocity = -450.0;
		player.pos_y -= 25;
	}

	// Some way to check that we are on the platform
	if(player.pos_y + PLAYER_HW < platform.y + PLAYER_HW &&
	   player.pos_y + PLAYER_HW > platform.y - 1 &&
	   player.pos_x + PLAYER_HW > platform.x &&
	   player.pos_x < platform.x + platform.width ){
		player.is_grounded = true;
		player.is_jumping = false;

		player.velocity = 0;
		player.direction = 0;

	}
	else {
		player.is_grounded = false;
	}

	if(player.is_jumping || !player.is_grounded){

		float dt = GetFrameTime();	
		player.velocity += dt * player.gravity;
		player.pos_y += player.velocity * dt;
		if(player.direction < 0){
			player.pos_x -= MOVE_DELTA * JUMP_DELTA;
		}
		else if (player.direction > 0) {
			player.pos_x += MOVE_DELTA * JUMP_DELTA;
		}
	}
	
	if(player.pos_y > HEIGHT){
		player.hp -= DAMAGE;
		player.pos_x =  WIDTH * 0.5;
		player.pos_y =  HEIGHT * 0.5;
	}
}

void init_player(void){

	player.pos_x =  WIDTH * 0.5;
	player.pos_y =  HEIGHT * 0.5;
	player.velocity = 0;
	player.gravity = 1000;
	player.is_grounded = false;
	player.direction = 0;

	player.hp = 100;
}

// TODO
// basic game window
// 	background color
// 	player
// 	ledge
// 	redspike
// 	gold box
