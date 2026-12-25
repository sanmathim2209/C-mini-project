/*
 * ============================================================
 *  HANGMAN WORD GAME  (using Strings and Arrays)
 * ============================================================
 *  Concepts used (Module 1 and Module 2):
 *    - Variables, data types, operators
 *    - Decision making (if / else, switch)
 *    - Loops (while, do-while, for)
 *    - 1-D arrays (guessed letters, word state)
 *    - 2-D array of strings (word bank)
 *    - String handling (strlen, strcpy, toupper, etc.)
 *    - Functions (modular design, pass arrays to functions)
 *
 *  How to play:
 *    The computer picks a secret word. You guess one letter
 *    at a time. Each wrong guess draws part of the hangman.
 *    You lose after 6 wrong guesses. Guess all the letters
 *    before that to win.
 * ============================================================
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

/* ---------- Constants ---------- */
#define MAX_WORDS    10     /* number of words in the word bank   */
#define MAX_LEN      20     /* max length of a word (with '\0')   */
#define MAX_WRONG     6     /* wrong guesses allowed              */
#define ALPHABET     26     /* letters A-Z                        */

/* ---------- Word bank: 2-D array of strings ---------- */
const char wordBank[MAX_WORDS][MAX_LEN] = {
    "RESISTOR", "CAPACITOR", "TRANSISTOR", "DIODE", "INDUCTOR",
    "VOLTAGE",  "CURRENT",   "CIRCUIT",    "SIGNAL", "ANTENNA"
};

/* ---------- Function prototypes ---------- */
void selectWord(char secret[]);
void initGame(const char secret[], char display[], int used[]);
void drawHangman(int wrong);
void showStatus(const char display[], const int used[], int wrong);
char getGuess(const int used[]);
int  updateDisplay(const char secret[], char display[], char guess);
int  isWordComplete(const char display[]);
void playGame(void);
int  askPlayAgain(void);

/* ============================================================
 *  main : entry point, repeats the game while player wants
 * ============================================================ */
int main(void)
{
    srand((unsigned int)time(NULL));   /* seed random generator */

    printf("=====================================\n");
    printf("      WELCOME TO HANGMAN (ECE EDITION)\n");
    printf("=====================================\n");
    printf("Theme: Electronics words\n");

    do {
        playGame();
    } while (askPlayAgain());

    printf("\nThanks for playing. Goodbye!\n");
    return 0;
}

/* ============================================================
 *  selectWord : copies a random word from the word bank
 *  into 'secret'.
 * ============================================================ */
void selectWord(char secret[])
{
    int index = rand() % MAX_WORDS;    /* random index 0..9 */
    strcpy(secret, wordBank[index]);   /* copy string       */
}

/* ============================================================
 *  initGame : prepares the display string (all underscores)
 *  and clears the array of used letters.
 * ============================================================ */
void initGame(const char secret[], char display[], int used[])
{
    int i;
    int len = (int)strlen(secret);

    for (i = 0; i < len; i++) {
        display[i] = '_';              /* hidden letter */
    }
    display[len] = '\0';               /* terminate string */

    for (i = 0; i < ALPHABET; i++) {
        used[i] = 0;                   /* no letter guessed yet */
    }
}

/* ============================================================
 *  drawHangman : prints ASCII art based on wrong guesses
 * ============================================================ */
void drawHangman(int wrong)
{
    printf("\n  +---+\n");
    printf("  |   |\n");

    /* Head */
    printf("  %c   |\n", (wrong >= 1) ? 'O' : ' ');

    /* Arms and body */
    switch (wrong) {
        case 0:
        case 1:  printf("      |\n"); break;
        case 2:  printf("  |   |\n"); break;
        case 3:  printf(" /|   |\n"); break;
        default: printf(" /|\\  |\n"); break;   /* 4, 5, 6 */
    }

    /* Legs */
    switch (wrong) {
        case 5:  printf(" /    |\n"); break;
        case 6:  printf(" / \\  |\n"); break;
        default: printf("      |\n"); break;
    }

    printf("      |\n");
    printf("=========\n");
}

/* ============================================================
 *  showStatus : displays the hangman, current word state,
 *  letters already guessed, and remaining chances.
 * ============================================================ */
void showStatus(const char display[], const int used[], int wrong)
{
    int i;

    drawHangman(wrong);

    /* Print word with spaces between characters */
    printf("\nWord : ");
    for (i = 0; display[i] != '\0'; i++) {
        printf("%c ", display[i]);
    }

    /* Print letters already guessed */
    printf("\nUsed : ");
    for (i = 0; i < ALPHABET; i++) {
        if (used[i]) {
            printf("%c ", 'A' + i);
        }
    }

    printf("\nChances left: %d\n", MAX_WRONG - wrong);
}

/* ============================================================
 *  getGuess : reads a valid, unused letter from the player.
 *  Keeps asking until input is valid. Returns uppercase letter.
 * ============================================================ */
char getGuess(const int used[])
{
    char input[100];
    char ch;

    while (1) {
        printf("\nEnter a letter: ");

        /* Read a whole line so extra characters don't cause problems */
        if (fgets(input, sizeof(input), stdin) == NULL) {
            exit(0);                   /* input closed, quit safely */
        }

        ch = input[0];

        if (!isalpha((unsigned char)ch)) {
            printf("Invalid input. Please enter a letter (A-Z).\n");
        } else if (input[1] != '\n' && input[1] != '\0') {
            printf("Please enter only ONE letter.\n");
        } else {
            ch = (char)toupper((unsigned char)ch);
            if (used[ch - 'A']) {
                printf("You already guessed '%c'. Try another.\n", ch);
            } else {
                return ch;             /* valid guess */
            }
        }
    }
}

/* ============================================================
 *  updateDisplay : reveals every occurrence of 'guess' in
 *  the secret word. Returns number of letters revealed
 *  (0 means the guess was wrong).
 * ============================================================ */
int updateDisplay(const char secret[], char display[], char guess)
{
    int i, count = 0;

    for (i = 0; secret[i] != '\0'; i++) {
        if (secret[i] == guess) {
            display[i] = guess;
            count++;
        }
    }
    return count;
}

/* ============================================================
 *  isWordComplete : returns 1 if no underscores remain
 * ============================================================ */
int isWordComplete(const char display[])
{
    int i;
    for (i = 0; display[i] != '\0'; i++) {
        if (display[i] == '_') {
            return 0;                  /* still hidden letters */
        }
    }
    return 1;
}

/* ============================================================
 *  playGame : controls one full round of Hangman
 * ============================================================ */
void playGame(void)
{
    char secret[MAX_LEN];              /* the hidden word        */
    char display[MAX_LEN];             /* what the player sees   */
    int  used[ALPHABET];               /* 1 if letter guessed    */
    int  wrong = 0;                    /* wrong guess counter    */
    char guess;

    selectWord(secret);
    initGame(secret, display, used);

    printf("\n--- New Game --- (word has %d letters)\n", (int)strlen(secret));

    /* Main game loop: runs until win or loss */
    while (wrong < MAX_WRONG && !isWordComplete(display)) {
        showStatus(display, used, wrong);

        guess = getGuess(used);
        used[guess - 'A'] = 1;         /* mark letter as used */

        if (updateDisplay(secret, display, guess) > 0) {
            printf("\nGood guess! '%c' is in the word.\n", guess);
        } else {
            wrong++;
            printf("\nSorry, '%c' is not in the word.\n", guess);
        }
    }

    /* Final result */
    showStatus(display, used, wrong);
    if (isWordComplete(display)) {
        printf("\nCONGRATULATIONS! You guessed the word: %s\n", secret);
    } else {
        printf("\nGAME OVER! The word was: %s\n", secret);
    }
}

/* ============================================================
 *  askPlayAgain : returns 1 for yes, 0 for no
 * ============================================================ */
int askPlayAgain(void)
{
    char input[100];

    while (1) {
        printf("\nPlay again? (y/n): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 0;
        }
        if (tolower((unsigned char)input[0]) == 'y') return 1;
        if (tolower((unsigned char)input[0]) == 'n') return 0;
        printf("Please type y or n.\n");
    }
}
