# HANGMAN WORD GAME (ECE EDITION)

*A console-based Hangman game using Strings and Arrays in C.*

## Project Description

The **Hangman Word Game (ECE Edition)** is a single-player, console-based game developed using the C programming language. The game uses an electronics-themed word bank containing ten words. The computer randomly selects a secret word, and the player tries to reveal it by guessing one letter at a time.

For every incorrect guess, a part of the Hangman figure is displayed using text characters. The player is allowed a maximum of **six wrong guesses**. The game ends when the player guesses the complete word or uses all six chances. The player can also choose to play another round.

The project demonstrates how strings, arrays, loops, decision-making statements and user-defined functions can be combined to build an interactive C application.

## Features

- Random selection of a word from a bank of ten electronics-related words.
- One-letter-at-a-time guessing.
- Displays the guessed letters and the remaining chances.
- Draws the Hangman figure for incorrect guesses.
- Rejects non-alphabetic input and entries containing more than one character.
- Prevents repeated guesses without reducing the player's chances.
- Accepts lowercase and uppercase letters.
- Provides win and game-over messages.
- Allows the player to start another round.

## Electronics Word Bank

The game includes the following words:

`RESISTOR`, `CAPACITOR`, `TRANSISTOR`, `DIODE`, `INDUCTOR`, `VOLTAGE`, `CURRENT`, `CIRCUIT`, `SIGNAL`, `ANTENNA`.

## Concepts Used

| C concept | Application in the project |
|---|---|
| Character arrays (strings) | Stores the secret word and the displayed word |
| Two-dimensional array | Stores the word bank |
| Integer array | Tracks previously guessed letters |
| String functions | Uses `strlen()` and `strcpy()` |
| Character functions | Uses `toupper()`, `tolower()` and `isalpha()` |
| Loops | Uses `for`, `while` and `do-while` |
| Decision-making | Uses `if-else` and `switch` statements |
| User-defined functions | Divides the game into smaller functions |
| Random number generation | Selects a word using `rand()` and `srand()` |

## Software Requirements

- **Operating system:** Windows, Linux or macOS
- **Language:** C
- **Compiler:** GCC (MinGW on Windows)
- **Editor / IDE:** VS Code, Code::Blocks or any text editor
- **Online compiler (optional):** OneCompiler

## How to Compile and Run

### 1. Save the source code

Save the C source code in a file named:

```text
hangman.c
```

### 2. Compile using GCC

Open a terminal in the folder containing `hangman.c` and run:

```bash
gcc hangman.c -o hangman
```

### 3. Run the program

**Windows:**

```bash
.\hangman.exe
```

**Linux / macOS:**

```bash
./hangman
```

### 4. Run using an online compiler

1. Open [OneCompiler – C](https://onecompiler.com/c).
2. Paste the contents of `hangman.c` into the editor.
3. Click **Run**.
4. Enter one letter at a time in the console.
5. Follow the displayed messages to continue or finish the game.

## How to Play

1. Run the program. The computer randomly selects an electronics-related word.
2. The word is displayed as underscores.
3. Enter one alphabetic character when prompted.
4. If the letter is present, its matching position or positions are revealed.
5. If the letter is absent, the Hangman figure progresses and one chance is deducted.
6. Guess the complete word within six wrong guesses to win.
7. Enter `y` to play another round or `n` to exit.

## Output Screenshots

### Screenshot 1 – Game start and correct guess

The game displays the welcome message, the hidden word, the letters already used and the remaining chances. The screenshot also shows a correct letter guess.

![Game start and correct guess](screenshots/game-start-and-correct-guess.webp)

### Screenshot 2 – Incorrect guess

When the player enters an incorrect letter, the program displays a message, updates the used-letter list and reduces the remaining chances.

![Incorrect guess](screenshots/game-wrong-guess.webp)

## Team Members

**Team Number: 18**

| No. | Name | Register Number | Contribution |
|---:|---|---|---|
| 1 | Anuvarshini V | 7376261EC122 | Core Programmer |
| 2 | Shanmathi M | 7376261EC405 | GitHub Manager & Tester |
| 3 | Sanmathi M | 7376261EC389 | Game Logic Developer |

## Course Details

- **Institution:** Bannari Amman Institute of Technology, Sathyamangalam, Tamil Nadu
- **Department:** Electronics and Communication Engineering
- **Course:** 26GE005 – Problem Solving Using C
- **Project:** Mini Project – Hangman Word Game
- **Course Faculty:** Saveetha R
- **Academic Year:** 2026–27
- **Semester:** I

## Future Enhancements

- Add hints for difficult words.
- Introduce a scoring system.
- Prevent the same word from appearing again until all words have been used.
- Load words from an external file.
- Add different difficulty levels.

## References

1. Kernighan, B. W. and Ritchie, D. M., *The C Programming Language*, 2nd Edition, Prentice Hall, 1988.
2. Reema Thareja, *Programming in C*, 2nd Edition, Oxford University Press, 2016.
3. [GNU Compiler Collection (GCC) Documentation](https://gcc.gnu.org/onlinedocs/)

---

**Developed by Team 18**  
*Bannari Amman Institute of Technology*
