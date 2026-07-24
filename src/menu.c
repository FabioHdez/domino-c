#include <stdio.h>
#include <domino.h> 
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


void clearConsole() {
	#ifdef _WIN32
	    system("cls");
	#else
	    system("clear");
	#endif
}

void print_hand(Player player, uint8_t * playeable_indexes, uint8_t max_playeable){
	// print full hand
	printf("%s:\n", player.name);
	for (uint8_t i = 0; i < player.hand_size; i++){
		printf("%d|%d",player.hand[i].left, player.hand[i].right);
		if (i != (player.hand_size - 1)){
			printf(" - ");	
		}
	}

	// print playeables values
	printf("\n");
	printf("Playeable pieces:\n");

	if (max_playeable == 0) {
		printf("No playeable piece. Passing turn...");
	    return;
	}

	for(uint8_t i = 0; i < max_playeable; i++){
		uint8_t hand_index = playeable_indexes[i];
		printf("%d|%d",player.hand[hand_index].left, player.hand[hand_index].right);
		if (i != (max_playeable - 1)){
			printf(" - ");	
		}
	}
	printf("\n");
	//print indexes
	for (uint8_t i = 0; i < max_playeable; i++){
		printf("[%d]",i);
		if (i != (player.hand_size)){
			printf("   ");
		}
	}

}

void print_player_hand_count(Player players[]){
    printf("Team 1:\n");
	printf("%s hand count: %d\n",players[0].name, players[0].hand_size);
	printf("%s hand count: %d\n",players[2].name, players[2].hand_size);

    printf("Team 2:\n"); 
	printf("%s hand count: %d\n",players[1].name, players[1].hand_size);
	printf("%s hand count: %d\n",players[3].name, players[3].hand_size);

}

/// @brief Prints the board on the output.
/// @param board Pointer to the board object that will be printed.
void print_board(Board * board){
	int pieces_placed = 0;
	if(board->leftmost_piece == NULL){
		printf("Empty board.\n");
		return;
	}

	Piece * next_piece = board->leftmost_piece;
	do{
		printf("%d|%d", next_piece->left,next_piece->right);
		//remove trailing "-"
		if(pieces_placed != board->last_index_played){
			printf(" - ");
		}
		next_piece = next_piece->right_piece;
		pieces_placed += 1;
	} while (pieces_placed <= board->last_index_played);
}

uint8_t input_index(uint8_t max_playeable) {
    char buf[256];

    do {
      	printf("Enter index number: %d - %d: ", 0, max_playeable-1);
		fgets(buf, sizeof(buf), stdin);
		size_t newline_index = strcspn(buf,"\n");

		if(newline_index > 1){
			printf("Input should be a single character\n");
			continue;
		}

        if(buf[0] == ' ' || buf[0] == '\n' || buf[0] == '\0'){
            printf("Error: Names cannot start with a space or be blank.\n");
            continue;
        }

		if (!isdigit(buf[0])) {
    		printf("Input must be a number\n");
    		continue;
		}
		
		uint8_t index_selected = (uint8_t)atoi(&buf[0]);
		if(index_selected >= max_playeable){
      		printf("Input not within range [%d - %d]\n", 0, max_playeable-1);
			continue;
		}
        return atoi(&buf[0]);
    }while(1);
}

char input_side() {
    char buf[256];

    do {
        printf("Enter direction (l = left, r = right): ");

        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("Error reading input\n");
            continue;
        }

        size_t newline_index = strcspn(buf, "\n");

        if (newline_index > 1) {
            printf("Input should be a single character\n");
            continue;
        }

        if (buf[0] == ' ' || buf[0] == '\n' || buf[0] == '\0') {
            printf("Input cannot be blank\n");
            continue;
        }
		
		buf[0] = (char)tolower((unsigned char)buf[0]);
        if (buf[0] != LEFT && buf[0] != RIGHT) {
            printf("Input must be 'l' for left or 'r' for right\n");
            continue;
        }

        return buf[0];

    } while (1);
}