void return_old_term(struct termios*);
void game_over(struct winsize*, struct termios*);
void get_term(struct termios*);
void setup_term(struct termios*);
void get_term_size(struct winsize*, struct termios*);
void handle_action(char, int*, const char**, struct termios*);
