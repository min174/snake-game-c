#include "../include/gameplay.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>

static struct settings {
    int speed;
    int quit;
    int score;
}s;



static int direction;
static int last_direction;

//preset directions
enum D {
    STOP = 0,
    UP,
    RIGHT,
    LEFT,
    DOWN
};

static struct fruit_position{
    int x;
    int y;
}snake, apple, grapes, banana;
//apple=@ (1 point), grapes=8 (2 points), banana=J (5 points)

static void fruit_position(struct fruit_position *fruit);
static void remove_fruit(struct fruit_position *fruit);
static void special_fruit();

static struct tail_position {
    int x[100];
    int y[100];
    int length;
}tail;

//board will always stay the same
static const int HEIGHT=15;
static const int WIDTH=50;

//this function will do the initial setup of the program
void setup() {
    srand(time(NULL));

    //the program will not quit and the score is 0
    s.quit=0;
    s.score=0;
    s.speed=150;
    tail.length=0;
    direction=STOP;

    //places snakes head in the centre of the board
    snake.x = WIDTH/2;
    snake.y = HEIGHT/2;

    //special fruits from the last game shouldn't still be there
    remove_fruit(&grapes);
    remove_fruit(&banana);

    //generates the first position for the apple
    fruit_position(&apple);
}

void game_loop() {
    //if the program has not quit, perform the loop
    while (!is_game_over()) {
        draw_board();
        printf("Use WASD to move the snake\nP to pause\nQ to quit\n");
        printf("Score: %d\n", s.score);
        fflush(stdout);
        userinput();
        update_logic();
        Sleep(s.speed);
    }
}

//takes a fruit off the board, -1 is a place that the snake can never reach
static void remove_fruit(struct fruit_position *fruit) {
    fruit->x = -1;
    fruit->y = -1;
}

//returns 1 if both are in the same place
static int same_position(struct fruit_position a, struct fruit_position b) {
    return a.x == b.x && a.y == b.y;
}

//gives each special fruit a chance to appear, if it's not already on the board
static void special_fruit() {

    //grapes have a 1 in 5 chance
    if (grapes.x == -1 && rand()%5 == 0) {
        fruit_position(&grapes);
    }

    //banana has a 1 in 10 chance
    if (banana.x == -1 && rand()%10 == 0) {
        fruit_position(&banana);
    }
}

//this function will randomise a location to put the given fruit on the board
static void fruit_position(struct fruit_position *fruit) {

    int valid_position=0;

    while (!valid_position) {

        //assume it's a valid position
        valid_position = 1;

        //generates random coordinates, doesn't allow zero or on the walls of the board
        fruit->x = 1 + rand()%(WIDTH-2);
        fruit->y = rand()%HEIGHT;

        //if the fruit is on the snakes head it's an invalid position
        if (same_position(*fruit, snake)) {
            valid_position = 0;
        }

        //if the fruit is on one of the other fruits it's an invalid position
        //(fruit != &apple stops the apple from being compared with itself)
        if ((fruit != &apple && same_position(*fruit, apple)) ||
            (fruit != &grapes && same_position(*fruit, grapes)) ||
            (fruit != &banana && same_position(*fruit, banana))) {
            valid_position = 0;
        }

        //if the position is still valid, we check if the fruit is on the tail
        if (valid_position == 1) {

            //if the fruit is on the tail, it's an invalid position and we leave the loop
            for (int i=0; i<tail.length; i++) {
                if (fruit->x == tail.x[i] && fruit->y == tail.y[i]) {
                    valid_position=0;
                    break;
                }
            }

        }

    }
}

//draws the actual board that the user will see
void draw_board() {

    //clears screen
    system("cls");

    int i, j;

    printf("\n");

    //draws the top wall of board
    for (i = 0; i < WIDTH; i++) {
        printf("#");
    }

    printf("\n");

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {

            //draws the left and right walls of the board
            if (j==0||j==WIDTH-1) {
                printf("#");
            }

            //draws the fruits
            else if (i==apple.y && j==apple.x) {
                printf("@");
            }
            else if (i==grapes.y && j==grapes.x) {
                printf("8");
            }
            else if (i==banana.y && j==banana.x) {
                printf("J");
            }

            //draws the snakes head
            else if (i==snake.y && j==snake.x) {
                printf("Q");
            }

            //will draw either tail part or white space
            else {
                int tail_found = 0;

                for (int k=0; k<tail.length; k++) {
                    if (i==tail.y[k] && j==tail.x[k] ) {
                        printf("o");
                        tail_found = 1;
                        break;
                    }
                }
                if (!tail_found) {
                    printf(" ");
                }

            }
        }
        printf("\n");
    }

    //draws the bottom wall of the board
    for (i = 0; i < WIDTH; i++) {
        printf("#");
    }

    printf("\n");
}

//takes user input and makes the snake move on the board
void userinput() {

    //if a key is pressed perform the loop
    if (_kbhit()){

        //puts the character into lower case, so the user can use both lower and upper case
        switch (tolower(_getch())) {
            case 'w':
                if (direction!=DOWN)
                    direction=UP;
                    break;
            case 'a':
                if (direction!=RIGHT)
                    direction=LEFT;
                    break;
            case 's':
                if (direction!=UP)
                    direction=DOWN;
                    break;
            case 'd':
                if (direction!=LEFT)
                    direction=RIGHT;
                    break;
            case 'p':
                if (direction!=STOP) {
                    last_direction=direction;
                    direction=STOP;
                    break;
                }
                else {
                    direction=last_direction;
                    break;
                }
            case 'q':
                s.quit = 1;
                break;
            default:
                printf("\n !!!!!!!!!!!!!!!invalid input!!!!!!!!!!!!!!!");
                break;
        }

    }
}

void update_logic() {

    //if the user did not pause the program, update the tail logic
    if (direction!=STOP) {
        int tempX1 = tail.x[0];
        int tempY1 = tail.y[0];

        tail.x[0] = snake.x;
        tail.y[0] = snake.y;

        int tempX2, tempY2;

        for (int i=1; i<tail.length; i++) {
            tempX2 = tail.x[i];
            tempY2 = tail.y[i];

            tail.x[i] = tempX1;
            tail.y[i] = tempY1;

            tempX1 = tempX2;
            tempY1 = tempY2;
        }
    }

    //moves the snake
    switch (direction) {
        case UP:
            snake.y--;
            break;
        case LEFT:
            snake.x--;
            break;
        case DOWN:
            snake.y++;
            break;
        case RIGHT:
            snake.x++;
            break;
    }

    check_collision();
}

//what happens when the snake collides with something
void check_collision() {

    //how many points the snake gets this turn, stays 0 if she didn't eat anything
    int points = 0;

    //if the snakes head touches a fruit
    if (same_position(snake, apple)) {
        points = 1;
        fruit_position(&apple);
        special_fruit();
    }
    else if (same_position(snake, grapes)) {
        points = 2;
        remove_fruit(&grapes);
    }
    else if (same_position(snake, banana)) {
        points = 5;
        remove_fruit(&banana);
    }

    if (points > 0) {
        s.score += points;
        tail.length++;

        //the more fruit she eats, the faster the snake moves
        //uses the length instead of the score, so special fruits don't speed her up more than an apple
        s.speed = s.speed-(tail.length*5);
        if (s.speed<50) {
            s.speed = 50;
        }

        return;
    }

    //if the snakes head hits the wall
    if (snake.x <= 0 || snake.x >= WIDTH-1 || snake.y < 0 || snake.y >= HEIGHT) {
        s.quit=1;
    }

    //if the snakes head touches her tail
    for (int i=0; i<tail.length; i++) {
        if (snake.x == tail.x[i] && snake.y == tail.y[i]) {
            s.quit=1;
        }
    }

}

int is_game_over() {
    return s.quit;
}

int get_score() {
    return s.score;
}

int game_speed() {
    return s.speed;
}