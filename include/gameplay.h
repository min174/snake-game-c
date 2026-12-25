#ifndef SNAKE_GAMEPLAY_H
#define SNAKE_GAMEPLAY_H

void setup();
void game_loop();
void draw_board();
void userinput();
void update_logic();
void check_collision();
int is_game_over();
int get_score();
int game_speed();


#endif //SNAKE_GAMEPLAY_H