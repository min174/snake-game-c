#ifndef SNAKE_MENU_H
#define SNAKE_MENU_H

void title_screen();
void leaderboard();
int quit_menu(int final_score);
void new_highscore(int score);
int is_highscore(int score);

#endif //SNAKE_MENU_H