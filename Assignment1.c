/**
 * CET - CS Academic Level 3
 * Assignment 01 
 * Student Name: Harpreet Singh
 * Student Number: 041127993
 * Section #: 302
 * Course: C language
 * Professor: Veda Erukla
 */

#include <stdio.h>      /* For printf(), scanf() */
#include <stdlib.h>     /* For malloc(), free(), rand() */
#include <string.h>     /* For strcmp(), strncpy() */
#include <ctype.h>      /* For isalpha(), isdigit(), isupper() */

/* Constants */
#define MAX_ARTIFACTS 100   /* Maximum number of artifacts */
#define CODE_LEN 5          /* Artifact code = 4 chars + null terminator */

/**
 * Validate that a code is in the form: one letter followed by three digits.
 * Example: A123 or b456.
 */
int validate_code(const char *code) {
    return strlen(code) == 4 &&
           isalpha((unsigned char)code[0]) &&
           isdigit((unsigned char)code[1]) &&
           isdigit((unsigned char)code[2]) &&
           isdigit((unsigned char)code[3]);
}

/**
 * Check whether a code already exists in the list to avoid duplicates.
 */
int code_exists(char codes[MAX_ARTIFACTS][CODE_LEN], int count, const char *code) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(codes[i], code) == 0) {
            return 1; /* Found a duplicate */
        }
    }
    return 0; /* No duplicate found */
}

/**
 * Print the game map in grid format with coordinate headers.
 */
void draw_map(char **map, int height, int width) {
    int i, j;

    printf("Map:\n");

    /* Print horizontal axis header (row 1) */
    printf("0");
    for (i = 1; i < width; i++) {
        printf("%d", i % 10);
    }
    printf("\n");

    /* Print second axis header (row 2) */
    printf("0");
    for (i = 1; i < width; i++) {
        printf("%d", (i + 1) % 10);
    }
    printf("\n");

    /* Print horizontal separator */
    for (i = 0; i < width + 1; i++) {
        printf("-");
    }
    printf("\n");

    /* Print each row with row number and contents */
    for (i = 0; i < height; i++) {
        printf("%02d|", i);
        for (j = 0; j < width; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

/**
 * Dynamically allocate memory for a height x width map,
 * and initialize each cell with a space character.
 */
char **init_map(int height, int width) {
    char **map;
    int i, j;

    map = (char **)malloc(height * sizeof(char *));
    if (map == NULL) {
        return NULL;
    }

    for (i = 0; i < height; i++) {
        map[i] = (char *)malloc(width * sizeof(char));
        if (map[i] == NULL) {
            int k;
            for (k = 0; k < i; k++) {
                free(map[k]);
            }
            free(map);
            return NULL;
        }

        for (j = 0; j < width; j++) {
            map[i][j] = ' '; /* Empty cell */
        }
    }

    return map;
}

/**
 * Free all memory used for the map.
 */
void free_map(char **map, int height) {
    int i;
    for (i = 0; i < height; i++) {
        free(map[i]);
    }
    free(map);
}

/**
 * Update the map with symbols based on guess distance:
 * - If guess is near (within 1 unit), mark with '!'
 * - Else mark with '?'
 */
void update_map_with_distance(char **map, int height, int width,
                              int guessX, int guessY,
                              int *xCoords, int *yCoords,
                              int *found, int count) {
    int i;
    int dx, dy;

    (void)height;
    (void)width;

    for (i = 0; i < count; i++) {
        if (!found[i]) {
            dx = xCoords[i] - guessX;
            dy = yCoords[i] - guessY;
            if (abs(dx) <= 1 && abs(dy) <= 1) {
                map[guessY][guessX] = '!';
                return;
            }
        }
    }
    map[guessY][guessX] = '?';
}

/**
 * Show all artifacts on the map:
 * - '*' for found
 * - '?' for not found
 */
void activate_debug_mode(char **map, int height, int width,
                         int *xCoords, int *yCoords,
                         int *found, int count) {
    int i;
    (void)height;
    (void)width;

    for (i = 0; i < count; i++) {
        if (found[i]) {
            map[yCoords[i]][xCoords[i]] = '*';
        } else {
            map[yCoords[i]][xCoords[i]] = '?';
        }
    }
}

/**
 * Main function: controls game flow and logic
 */
int main(void) {
    int width, height, numArtifacts;
    char artifactCodes[MAX_ARTIFACTS][CODE_LEN];
    int xCoords[MAX_ARTIFACTS];
    int yCoords[MAX_ARTIFACTS];
    int found[MAX_ARTIFACTS];
    int i, valid, guessX, guessY, choice;
    char **map;
    int points = 0;
    int totalPoints = 0;

    printf("Starting game, loading data, game map display.\n");

    /* Get map size and number of artifacts */
    printf("Enter map width: ");
    scanf("%d", &width);
    printf("Enter map height: ");
    scanf("%d", &height);
    printf("Enter number of artifacts: ");
    scanf("%d", &numArtifacts);

    /* Input artifact codes */
    for (i = 0; i < numArtifacts; i++) {
        found[i] = 0;

        while (1) {
            char codeInput[100];

            printf("Enter artifact code #%d (letter, three digits): ", i + 1);
            scanf("%s", codeInput);

            valid = validate_code(codeInput);
            if (!valid) {
                printf("Incorrect entry. Codes must be a letter and three digits.\n");
                continue;
            }

            if (code_exists(artifactCodes, i, codeInput)) {
                printf("Artifact code already in use.\n");
                continue;
            }

            /* Copy validated code */
            strncpy(artifactCodes[i], codeInput, CODE_LEN - 1);
            artifactCodes[i][4] = '\0';  /* Ensure null-termination */

            /* Randomly assign artifact positions */
            xCoords[i] = rand() % width;
            yCoords[i] = rand() % height;

            /* Assign point value: uppercase = 2 points, lowercase = 1 */
            if (isupper((unsigned char)artifactCodes[i][0])) {
                totalPoints += 2;
            } else {
                totalPoints += 1;
            }

            break; /* Move to next artifact */
        }
    }

    /* Initialize the game map */
    map = init_map(height, width);
    if (map == NULL) {
        printf("Error in initializing map.\n");
        return 1;
    }

    draw_map(map, height, width);

    /* Game loop */
    while (1) {
        printf("1: Dig at a pot\n2: Exit\n3: Activate debug mode\n-> ");
        scanf("%d", &choice);

        if (choice == 2) {
            break; /* Exit game */
        } else if (choice == 3) {
            printf("Debug mode activated.\n");
            activate_debug_mode(map, height, width, xCoords, yCoords, found, numArtifacts);
            draw_map(map, height, width);
        } else if (choice == 1) {
            printf("Where would you like to dig?\n");
            printf("x = ");
            scanf("%d", &guessX);
            printf("y = ");
            scanf("%d", &guessY);

            if (guessX < 0 || guessX >= width || guessY < 0 || guessY >= height) {
                printf("Invalid coordinates.\n");
                continue;
            }

            printf("Digging is in progress...\n");

            /* Check if guess hits an artifact */
            for (i = 0; i < numArtifacts; i++) {
                if (!found[i] && guessX == xCoords[i] && guessY == yCoords[i]) {
                    found[i] = 1;
                    map[guessY][guessX] = '!';

                    printf("GREAT! You found an artifact! (Code: %s, %d points)\n",
                        artifactCodes[i],
                        isupper((unsigned char)artifactCodes[i][0]) ? 2 : 1);

                    if (isupper((unsigned char)artifactCodes[i][0])) {
                        points += 2;
                    } else {
                        points += 1;
                    }
                    break;
                }
            }

            /* If no artifact was found */
            if (i == numArtifacts) {
                update_map_with_distance(map, height, width, guessX, guessY,
                                         xCoords, yCoords, found, numArtifacts);
            }

            draw_map(map, height, width);
        } else {
            printf("Oops! Invalid choice.\n");
        }
    }

    printf("Game Over. Total Points: %d / %d\n", points, totalPoints);
    free_map(map, height);

    return 0;
}
