#include <stdint.h>

#define MAX_VALUE 9 //double nines
#define MAX_DOMINOES 55
#define MAX_PLAYERS 4
#define MAX_HAND 10
#define MAX_PLAYER_NAME 10
#define SENTINEL_PIECE_VALUE 255
#define LEFT 'l'
#define RIGHT 'r'
#define ANY 'x'

typedef struct Piece
{
	uint8_t left;
	uint8_t right;
	struct Piece * right_piece;
} Piece;

typedef struct
{
	uint8_t left;
	uint8_t right;
	Piece * leftmost_piece;
	Piece * rightmost_piece;
    //max pieces on the board = number of players (4) * Hand(10) - the min number of pieces each loosing player will keep(3)
    Piece board_pieces[MAX_PLAYERS * MAX_HAND - 3];
	int8_t last_index_played; //doing this rather that loop searching every time for sentinel
}Board; 

typedef struct
{
    char name[MAX_PLAYER_NAME];
    Piece hand[MAX_HAND];
    int hand_size;
} Player;

void create_pieces(Piece pieces[]);
void shuffle_pieces(Piece pieces[]);
void board_insert(Board * board, Piece piece, char side);
void piece_flip(Piece * piece);
void initial_insert(Board * board, Piece piece);
uint8_t * playeable_pieces(Board board, Player player, uint8_t * max_playeable);
char smart_side_picker(Board board, Piece piece);
void remove_piece_hand(Player * player, uint8_t piece_index);
void end_game(char winner[]);


