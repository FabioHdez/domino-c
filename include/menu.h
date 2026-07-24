void clearConsole();
void print_board(Board * board);
void print_player_hand_count(Player players[]);
void print_hand(Player player, uint8_t * playeable_indexes, uint8_t max_playeable);
uint8_t input_index(uint8_t max_playeable);
char input_side();
