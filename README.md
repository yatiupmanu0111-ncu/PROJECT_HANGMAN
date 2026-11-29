# PROJECT_HANGMAN

FOCP-I C mini-project: Hollywood Hangman word game with 20 movies, hints, and +10 scoring per revealed letter.

## Team Members
- Yati Upmanu
- Shreya Tewatia

## What This Game Does
- Shows a simple menu to start the game, read the rules, or exit
- Picks from 20 Hollywood movie names and gives a hint if the player types `?`
- Tracks remaining lives and draws the hangman stage step by step as wrong guesses happen
- Checks input so invalid keys, non-letters, or repeated guesses don't break the game
- Gives +10 points for every revealed letter (10, 20, 30...), takes away 10 points if a hint is used, and keeps the score at 0 or above

## How to Compile and Run
Open the terminal in the project folder and run:

```bash
gcc -Wall hangman_game.c -o hangman_game
./hangman_game
