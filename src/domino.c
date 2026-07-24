#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <domino.h>
#include <menu.h>

/// @brief Generates all the pieces for the game and save them on the `pieces` arr.
/// @param pieces array that holds all the initial pieces.
void create_pieces(Piece pieces[]){
	uint8_t piece_count = 0;
	for(uint8_t i = 0; i <= MAX_VALUE; i++){
		for(uint8_t j = i; j <= MAX_VALUE; j++){
			pieces[piece_count] = (Piece) {.left = i, .right = j, .right_piece = NULL};
			piece_count++;
		}
	}
}

/// @brief Randomly shuffle the pieces for the game by changing around the indexes on the array.
/// @param pieces array that holds all the initial pieces. Will turn into a shuffled array. 
void shuffle_pieces(Piece pieces[]){
	srand(time(NULL)); // seed with time

	for(uint8_t i = 0; i < MAX_DOMINOES; i++){
		uint8_t r = rand() % MAX_DOMINOES; // gen random index between 0 and 54

		// switch pieces
		Piece temp = pieces[i];
		pieces[i] = pieces[r];
		pieces[r] = temp;
	}
}

/// @brief Handles the logic of inserting a piece into the `board`. 
/// @param board Pointer to the game's board object.
/// @param piece Piece object that will be inserted on the board.
/// @param side On which side the piece is being played.
void board_insert(Board * board, Piece piece, const char side){
	//check if table is empty for initial 
	if(board->last_index_played == -1){
		initial_insert(board,piece);
		return;
	}

	//inserting the piece into the board memory
	board->last_index_played += 1;
	board->board_pieces[board->last_index_played] = piece; //inserting in next index
	Piece * board_piece = &board->board_pieces[board->last_index_played];
	
	switch (side){
		case LEFT:
			//check if the piece needs a flip
			if(board_piece->right != board->left){
				piece_flip(board_piece);
			}
			board->left = board_piece->left;
			board_piece->right_piece = board->leftmost_piece;
			board->leftmost_piece = board_piece;
			break;
		case RIGHT:
			//check if the piece needs a flip
			if(board_piece->left != board->right){
				piece_flip(board_piece);
			}
			board->right = board_piece->right;
			board_piece->right_piece = NULL;
			board->rightmost_piece->right_piece = board_piece;
			board->rightmost_piece = board_piece;
			break;
		default:
			board->left = board_piece->left;
			board->right = board_piece->right;
			board_piece->right_piece = NULL;
			board->rightmost_piece = board_piece;
			board->leftmost_piece = board_piece;
			break;
	}
}
/// @brief Initial insert on an empty board. Separated this logic into its own function to reduce complexity of `board_insert()`
/// @param board 
/// @param piece 
void initial_insert(Board * board, Piece piece){
	// inserting into board memory
	board->last_index_played += 1;
	board->board_pieces[board->last_index_played] = piece; //inserting in index 0 always
	Piece * board_piece = &board->board_pieces[board->last_index_played];
	// update board properties
	board->left = piece.left;
	board->right = piece.right;
	board_piece->right_piece = NULL;
	board->leftmost_piece = board_piece;
	board->rightmost_piece = board_piece;
}
/// @brief Small helper function to flip the piece. 9|1 -> 1|9
/// @param piece Piece that will be flipped.
void piece_flip(Piece * piece){
	int temp_left = piece->left;
	piece->left = piece->right;
	piece->right = temp_left;
}

/// @brief Returns a list of indexes for playeable pieces. The max_playeable pointer is also updated with the lenght of the list of the indexes
/// @param board The current board.
/// @param player Player that is currently playing now.
/// @param max_playeable 
/// @return 
uint8_t * playeable_pieces(Board board, Player player, uint8_t * max_playeable){
	uint8_t playeables[MAX_HAND];
	// if max_playeable <> 0 then put all the indexes
	if(*max_playeable != 0){
		for (uint8_t i = 0; i < *max_playeable; i++){
			playeables[i] = i;
		}	
	}

	for(uint8_t i = 0; i < player.hand_size; i++){
		if( // if the piece can be played
			(player.hand[i].left == board.left || player.hand[i].left == board.right) ||
			(player.hand[i].right == board.left || player.hand[i].right == board.right)
		){
			playeables[*max_playeable] = i;
			*max_playeable += 1;
		}
	}
	
	if(*max_playeable == 0){
		return NULL;
	}
	
	uint8_t * playeable_indexes = malloc(sizeof(uint8_t) * (*max_playeable));
	//mem copy to the malloc'd address
	memcpy(playeable_indexes, playeables, sizeof(uint8_t) * (*max_playeable));

	return playeable_indexes;
}

char smart_side_picker(Board board, Piece piece)
{
	char side = ANY;
	// if playeable on both sides
	if ((board.left == piece.left || board.left == piece.right) &&
		(board.right == piece.left || board.right == piece.right))
	{
		side = input_side();
	}else if(board.left == piece.left || board.left == piece.right){
		side = LEFT;
	}else if (board.right == piece.left || board.right == piece.right){
		side = RIGHT;
	}

	//one of the if statement must be true unless there was a bug beforehand that brought a bad piece into the function
	return side;
}

void remove_piece_hand(Player * player, uint8_t piece_index){
	if(piece_index == player->hand_size - 1){
		player->hand_size--;
		return;
	}
	player->hand_size--;
	memmove(&player->hand[piece_index], &player->hand[piece_index + 1], sizeof(Piece)*(player->hand_size - piece_index));
}

void end_game(char winner[]){
	if(winner == NULL){
		printf("The game is over.");
		return;
	}
	printf("The game is over.\nWinner: %s", winner);
}