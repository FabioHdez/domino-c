#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <domino.h>
#include <menu.h>

int main(void) {
    Player players[MAX_PLAYERS];

    // Get player names
    printf("Please enter the name of the players:\n");
    for (uint8_t i = 0; i < MAX_PLAYERS; i++){
        printf("Player %i: ", i + 1);

        fgets(players[i].name, MAX_PLAYER_NAME, stdin);
        size_t newline_index = strcspn(players[i].name,"\n");

        if(players[i].name[newline_index] == '\n'){
            players[i].name[newline_index] = '\0'; //this is meant for strings shorter than the max 
        }else {
            int c;
            //Cleanup the input buffer
            do{
                c = getchar();
            }while(c != '\n' && c != EOF);
        }

        if(players[i].name[0] == ' ' || players[i].name[0] == '\n' || players[i].name[0] == '\0'){
            printf("Error: Names cannot start with a space or be blank.\n");
            return 1;
        }
    }

    // Show teams based on the order of player names inserted
    clearConsole();
    printf("Team 1:\n");
    printf("Player 1: %s\n", players[0].name);
    printf("Player 3: %s\n", players[2].name);

    printf("\nTeam 2:\n"); 
    printf("Player 2: %s\n", players[1].name);
    printf("Player 4: %s\n", players[3].name);

    // create and shuffle pieces
    Piece * pieces = malloc(sizeof(Piece) * MAX_DOMINOES);
    create_pieces(pieces);
    shuffle_pieces(pieces);
    /*
        Player 1: 10 -> 19
        Player 2: 20 -> 29
        Player 3: 30 -> 39
        Player 4: 40 -> 49
    */
    for (uint8_t i = 0; i < MAX_PLAYERS; i++){
        memcpy(players[i].hand, &pieces[(i+1)*MAX_HAND],sizeof(Piece)*MAX_HAND);
        players[i].hand_size = MAX_HAND;
    }
    free(pieces);
    
    // init board with sentinel values
    Board board = {
        .left = SENTINEL_PIECE_VALUE,
        .right = SENTINEL_PIECE_VALUE,
        .leftmost_piece = NULL,
        .rightmost_piece = NULL,
        .last_index_played = -1
    };
    // max pieces on the board = number of players (4) * Hand(10) - the min number of pieces each loosing player will keep(3)
    const uint8_t max_board_pieces = MAX_PLAYERS * MAX_HAND - 3;
    // set all board pieces to a sentinel value
    for(uint8_t i = 0; i < max_board_pieces; i++){
        board.board_pieces[i] = (Piece){SENTINEL_PIECE_VALUE,SENTINEL_PIECE_VALUE, NULL};
    }
    
    // prompt to start game
    printf("\nStarting game. Press enter to start...");
    int c;
    do{
        c = getchar();
    }while(c != '\n' && c != EOF);

    // start the game
    int game_in_progress = 1;
    // Game logic

    uint8_t player_turn = 0;
    uint8_t block_sequence = 0;

    while (game_in_progress){
        clearConsole();

        // PRINT BOARD
        printf("==========================Board==========================");
        printf("\n");
        print_board(&board);

        // PRINT ALL PLAYER'S HAND COUNTS
        printf("\n");
        printf("===================Player's hand count===================");
        printf("\n");
        print_player_hand_count(players);

        // PRINT PLAYER HAND WITH AVAILABLE PIECES
        printf("\n");
        printf("======================Player's hand======================");
        printf("\n");
        uint8_t max_playeable = 0;
        // force all pieces to be playeable 
       	if(board.last_index_played == -1){
	    	max_playeable = 10;
	    }
        //get playeable indexes and print the hand & playeable pieces
       	uint8_t * playeable_indexes = playeable_pieces(board, players[player_turn], &max_playeable);
        print_hand(players[player_turn], playeable_indexes, max_playeable);

        if(max_playeable == 0){
            printf("\nPress enter to pass turn...");
            int c;
            do{
                c = getchar();
            }while(c != '\n' && c != EOF);

            // finish turn early
            free(playeable_indexes);

            player_turn++;
            player_turn = (player_turn >= MAX_PLAYERS) ? 0:player_turn;

            block_sequence++;
            if (block_sequence >= MAX_PLAYERS){
                end_game(NULL);
                break;
            } 
            continue;
        }else{
            block_sequence = 0;
        }

        // GAME LOGIC
        //wait for index input
        printf("\n");
        uint8_t selected_index = input_index(max_playeable);
        
        //insert into board
        uint8_t player_hand_index = playeable_indexes[selected_index];
        Piece piece_played = players[player_turn].hand[player_hand_index];

        // choose side automatically, prompt user on conflicts
        char side = smart_side_picker(board, piece_played);

        //insert piece on the board
        board_insert(&board,piece_played,side);
        
        //remove piece from the hand
        remove_piece_hand(&players[player_turn], player_hand_index);

        // finish turn
        free(playeable_indexes);
        //check for win
        if(players[player_turn].hand_size == 0){
            end_game(players[player_turn].name);
            break;
        }

        player_turn++;
        player_turn = (player_turn >= MAX_PLAYERS) ? 0:player_turn;
    }

    printf("\n\nTo play again. Rerun the program.");
    
    return 0;
}
