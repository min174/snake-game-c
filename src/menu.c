#include "../include/menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>
#include <string.h>

static const char* title_art[] = {
    "####################################################",
    "#  _____   ___     _   ______   _   __  _____   _  #",
    "# |  ___| |   \\   | | |  __  | | | / / |  ___| | | #",
    "# | |___  | |\\ \\  | | | |__| | | |/ /  | |_    | | #",
    "# |___  | | | \\ \\ | | |  __  | |   <   |  _|   |_| #",
    "#  ___| | | |  \\ \\| | | |  | | | |\\ \\  | |___   _  #",
    "# |_____| |_|   \\___| |_|  |_| |_| \\_\\ |_____| |_| #",
    "#                                                  #",
    "#                 [P] Play                         #",
    "#                 [L] Leaderboard                  #",
    "#                 [Q] Quit                         #",
    "#                                                  #",
    "####################################################"
};

#define LEADERBOARD_FILE "leaderboard.txt"
#define MAX_ENTRIES 5
//longest name allowed, if you change this, change the 15 in the scan formats too
#define NAME_LENGTH 15

struct entry {
    int score;
    char name[NAME_LENGTH+1]; //+1 for the '\0' at the end of the string
};

//reads the leaderboard file into entries and returns how many were read
//a missing file just means that nobody is on the leaderboard yet
static int load_leaderboard(struct entry entries[]) {
    FILE* fptr = fopen(LEADERBOARD_FILE, "r");
    int count = 0;

    if (fptr == NULL) {
        return 0;
    }

    //%15[^\n] reads up to 15 characters until the end of the line, so names can have spaces
    while (count<MAX_ENTRIES && fscanf(fptr, "%d %15[^\n]", &entries[count].score, entries[count].name) == 2) {
        count++;
    }

    fclose(fptr);
    return count;
}

//writes all the entries to the leaderboard file, returns 1 if it worked and 0 if not
static int save_leaderboard(const struct entry entries[], int count) {
    FILE* fptr = fopen(LEADERBOARD_FILE, "w");

    if (fptr == NULL) {
        return 0;
    }

    for (int i=0; i<count; i++) {
        fprintf(fptr, "%d %s\n", entries[i].score, entries[i].name);
    }

    //fclose returns 0 if everything was written
    return fclose(fptr) == 0;
}

//throws away any keys that were pressed but not used yet
static void clear_keys() {
    while (_kbhit()) {
        _getch();
    }
}

void title_screen() {
    system("cls");
    char choice;

    //calculates how many lines are in the art array
    int number_lines = sizeof(title_art)/sizeof(title_art[0]);

    while (1) {

        for (int i=0; i<number_lines; i++) {
            printf("%s\n", title_art[i]);
        }

        printf("Type your choice here: ");
        scanf(" %c", &choice);

        choice = tolower(choice);

        if (choice == 'p') {
            return;
        }
        else if (choice == 'l') {
            leaderboard();
            system("cls");
        }
        else if (choice == 'q') {
            exit(0);
        }
        else {
            system("cls");
            printf("Invalid input, please try again...\n\n");
        }
    }
}

void leaderboard() {
    system("cls");

    struct entry entries[MAX_ENTRIES];
    int count = load_leaderboard(entries);

    printf("----------------LEADERBOARD----------------\n");
    printf("%-8s%-20s%s\n", "RANK", "NAME", "SCORE");

    if (count == 0) {
        printf("No scores yet, be the first!\n");
    }

    for (int i=0; i<count; i++) {
        printf("%d.%-6s%-20s%d\n", i+1, "", entries[i].name, entries[i].score);
    }

    for (int i=0; i<43;i++) {
        printf("-");
    }

    printf("\nPress any button to go back to main menu: \n");

    //breaks loop only once a button is pressed
    while (1) {
        if (_kbhit()) {
            //removes letter pressed
            _getch();
            break;
        }
    }
}

int quit_menu(int final_score) {
    system("cls");

    char answer;

    printf("Thank you for playing!\nYour final score is: %d\n\n", final_score);

    //stops leftover WASD presses from ending up in the name or the menu
    clear_keys();

    if (is_highscore(final_score)) {
        new_highscore(final_score);
    }

    while (1) {
        printf("Would you like to:\n[P] play again\n[M] go back to the menu\n[Q] quit\n");
        while (1) {
            if (_kbhit()) {
                answer = _getch();
                answer = tolower(answer);
                break;
            }
        }

        if (answer == 'q') {
            return 0;
        }
        else if (answer == 'p') {
            return 1;
        }
        else if (answer == 'm') {
            return 2;
        }
        else{
            system("cls");
            printf("Invalid input, please try again!\n");
        }

    }

}

//asks the user for their name and puts them on the leaderboard
void new_highscore(int score) {
    system("cls");

    struct entry entries[MAX_ENTRIES];
    struct entry user;
    int count = load_leaderboard(entries);

    printf("\nCONGRATULATIONS!\n\nYour score of %d made the leaderboard!\n\n", score);
    printf("Please enter your name (max %d characters): ", NAME_LENGTH);

    if (scanf(" %15[^\n]", user.name) != 1) {
        strcpy(user.name, "unknown");
    }
    user.score = score;

    //removes the rest of the line if the name was too long
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }

    //if the leaderboard is full, the last place gets replaced
    if (count < MAX_ENTRIES) {
        count++;
    }

    //moves every lower score down one place, starting from the bottom
    //on a tie, whoever got the score first stays on top
    int place = count-1;
    while (place > 0 && entries[place-1].score < user.score) {
        entries[place] = entries[place-1];
        place--;
    }
    entries[place] = user;

    if (save_leaderboard(entries, count)) {
        printf("\nYou are number %d on the leaderboard!\n\n", place+1);
    }
    else {
        printf("\nERROR: COULD NOT SAVE THE LEADERBOARD\n\n");
    }
}

//returns 1 if the score is good enough for the leaderboard
int is_highscore(int score) {
    struct entry entries[MAX_ENTRIES];
    int count = load_leaderboard(entries);

    if (score <= 0) {
        return 0;
    }

    //if there is still an empty place, any score gets on
    return count < MAX_ENTRIES || score > entries[count-1].score;
}
