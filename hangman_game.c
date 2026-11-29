#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WRONG 6
#define WORD_COUNT 20
#define POINTS_PER_LETTER 10

void show_banner(void);
void show_rules(void);
void show_stage(int wrong);
void play_game(void);
void clear_buffer(void);

int main(void) {
    srand((unsigned int)time(NULL));

    int choice = 0;

    while (1) {
        show_banner();
        printf("  [1] Start Game\n");
        printf("  [2] How to Play\n");
        printf("  [3] Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice (1-3): ");

        if (scanf("%d", &choice) != 1) {
            clear_buffer();
            printf("[!] Please enter a valid number (1, 2, or 3).\n\n");
            continue;
        }
        clear_buffer();

        if (choice == 1) {
            play_game();
        } else if (choice == 2) {
            show_rules();
        } else if (choice == 3) {
            printf("\n* Thanks for playing Hollywood Hangman! See you next time! *\n\n");
            break;
        } else {
            printf("[!] Invalid option! Choose between 1 and 3.\n\n");
        }
    }

    return 0;
}

void show_banner(void) {
    printf("\n*======================================*\n");
    printf("       HOLLYWOOD HANGMAN CHALLENGE\n");
    printf("*======================================*\n");
}

void show_rules(void) {
    printf("\n--- HOW TO PLAY ---\n");
    printf("* Guess the secret Hollywood movie one letter at a time.\n");
    printf("* You have %d wrong attempts.\n", MAX_WRONG);
    printf("* Scoring pattern: every revealed letter gives +%d points\n", POINTS_PER_LETTER);
    printf("  (1st letter = 10, 2nd = 20, 3rd = 30, and so on).\n");
    printf("* Type '?' for a hint (-10 points).\n");
    printf("-------------------\n\n");
}

void show_stage(int wrong) {
    printf("\n   +---+\n");
    printf("   |   |\n");
    printf("   |   %s\n", (wrong >= 1) ? "O" : " ");
    printf("   |  %s%s%s\n",
           (wrong >= 3) ? "/" : " ",
           (wrong >= 2) ? "|" : " ",
           (wrong >= 4) ? "\\" : " ");
    printf("   |  %s %s\n",
           (wrong >= 5) ? "/" : " ",
           (wrong >= 6) ? "\\" : " ");
    printf("   |\n");
    printf(" =======\n");
}

void play_game(void) {
    const char *movies[WORD_COUNT] = {
        "OPPENHEIMER",
        "BARBIE",
        "DUNE",
        "WICKED",
        "TWISTERS",
        "SPIDERMAN",
        "DOOMSDAY",
        "PRINCESSDIARIES",
        "INCEPTION",
        "TITANIC",
        "AVATAR",
        "JOKER",
        "MATRIX",
        "FROZEN",
        "AQUAMAN",
        "SKYFALL",
        "MEMENTO",
        "ZOOLANDER",
        "GODZILLA",
        "FALLEN"
    };

    const char *hints[WORD_COUNT] = {
        "Hollywood biopic about the atomic bomb scientist",
        "Bright pink Hollywood comedy-fantasy hit",
        "Desert planet Arrakis Hollywood sci-fi epic",
        "Hollywood musical story of the witches of Oz",
        "Storm-chasing tornado Hollywood action film",
        "Web-slinging New York superhero film",
        "Apocalyptic showdown movie title",
        "Teen discovers she is heir to a royal throne",
        "Hollywood sci-fi thriller about dreams inside dreams",
        "Famous ship romance and disaster drama",
        "Blue alien world called Pandora",
        "DC comic villain origin drama",
        "Simulated reality and red pill sci-fi",
        "Disney snow and ice musical adventure",
        "DC underwater superhero adventure",
        "James Bond action thriller",
        "Memory-loss mystery thriller with instant photos",
        "Comedy about a famous male model",
        "Giant monster roaring through city streets",
        "Single-word drama title"
    };

    int index = rand() % WORD_COUNT;
    const char *secret = movies[index];
    const char *hint = hints[index];
    int length = (int)strlen(secret);

    char display[30];
    int used_letters[26] = {0};
    int wrong = 0;
    int revealed_count = 0;
    int hint_used = 0;

    for (int i = 0; i < length; i++) {
        display[i] = '_';
    }
    display[length] = '\0';

    printf("\n>> Game Started! Movie title has %d letters.\n", length);

    while (wrong < MAX_WRONG) {
        int current_score = revealed_count * POINTS_PER_LETTER - (hint_used ? 10 : 0);
        if (current_score < 0) {
            current_score = 0;
        }

        show_stage(wrong);

        printf("Lives left: %d/%d  |  Score: %d pts\n", MAX_WRONG - wrong, MAX_WRONG, current_score);

        printf("Movie: ");
        for (int i = 0; i < length; i++) {
            printf("%c ", display[i]);
        }
        printf("\n");

        if (strcmp(display, secret) == 0) {
            printf("\n*======================================*\n");
            printf("   YOU WON! Movie: %s\n", secret);
            printf("   Final Score: %d points\n", current_score);
            printf("*======================================*\n\n");
            return;
        }

        printf("Guessed: ");
        int any_guess = 0;
        for (int i = 0; i < 26; i++) {
            if (used_letters[i]) {
                printf("%c ", 'A' + i);
                any_guess = 1;
            }
        }
        if (!any_guess) {
            printf("None yet");
        }
        printf("\n");

        char input;
        printf("Enter a letter (A-Z) or '?' for hint: ");
        if (scanf(" %c", &input) != 1) {
            clear_buffer();
            printf("[!] Invalid input. Try again.\n");
            continue;
        }
        clear_buffer();

        if (input == '?') {
            printf("[HINT] %s\n", hint);
            hint_used = 1;
            continue;
        }

        if (!isalpha((unsigned char)input)) {
            printf("[!] Please enter a letter from A to Z (or '?').\n");
            continue;
        }

        char guess = (char)toupper((unsigned char)input);
        int letter_pos = guess - 'A';

        if (used_letters[letter_pos]) {
            printf("[!] You already guessed '%c'!\n", guess);
            continue;
        }

        used_letters[letter_pos] = 1;

        int newly_revealed = 0;
        for (int i = 0; i < length; i++) {
            if (secret[i] == guess && display[i] == '_') {
                display[i] = guess;
                revealed_count++;
                newly_revealed++;
            }
        }

        if (newly_revealed > 0) {
            printf("[OK] Nice! '%c' revealed %d letter(s) (+%d pts).\n",
                   guess, newly_revealed, newly_revealed * POINTS_PER_LETTER);
        } else {
            wrong++;
            printf("[X] Wrong guess! '%c' is not in the movie name.\n", guess);
        }
    }

    int final_score = revealed_count * POINTS_PER_LETTER - (hint_used ? 10 : 0);
    if (final_score < 0) {
        final_score = 0;
    }

    show_stage(MAX_WRONG);
    printf("\n*======================================*\n");
    printf("   GAME OVER! Movie was: %s\n", secret);
    printf("   Final Score: %d points\n", final_score);
    printf("*======================================*\n\n");
}

void clear_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}