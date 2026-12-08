#include <stdio.h>
#include <stdlib.h>

int grid[5][5];

// create structs with typedefs for player
int main(void){
	
	int user_inp;
	while ((user_inp = getchar()) != EOF && user_inp != 'q') {
		if(user_inp == '\n') continue;
		printf("%c was received\n", user_inp);
	}
	return EXIT_SUCCESS;
}

