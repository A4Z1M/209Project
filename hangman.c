#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>
#define FILEPATH "words.txt"

void printArrayHead(char *array[], int n);
int binarySearch(int array[], int left, int right, int target);

int main() {
    srand(time(NULL));
    FILE *words = fopen(FILEPATH, "r");
    char *wordsArray[500], again = 'y';
    int wordIndex, score = 0;

    if (words == NULL) {
        printf("Error: Unable to open file");
        return 1;
    }

    for (int i = 0; i < 500; i++) {
        wordsArray[i] = malloc(64);
        fscanf(words, "%63s", wordsArray[i]);
    }

    for (int i = 0; i < 500; i++) {
        wordIndex = (int) rand() % (499 - 0 + 1) - 0;
        char *word = wordsArray[wordIndex];

        printf("\n\nGame %d\n\n", i + 1);
        for (int j = 0; j < strlen(word); j++)
            printf("_ ");

        int letters[strlen(word)];
        for (int l = 0; l < strlen(word); l++)
            letters[l] = 0;

        char usedLetters[26] = {'_'};
        int count = 0, letterUsed = 0;

        int filledLetters = 0, guesses = 7, temp;
        char guess;
        while (filledLetters < strlen(word) && guesses > 0 && again == 'y') {
            printf("\n\nGuess?: ");
            scanf(" %c", &guess);
            guess = tolower(guess);

            if (!isalpha(guess)) {
                printf("Invalid Input: Please enter a letter");
                continue;
            }

            for (int l = 0; l < 26; l++) {
                if (guess == usedLetters[l]) {
                    printf("\nLetter already used\n\n");
                    letterUsed = 1;

                    for (int k = 0; k < strlen(word); k++) {
                        if (letters[k] == 1) printf("%c ", word[k]);
                        else printf("_ ");
                    }

                    break;
                }
            }

            if (count < 26 && letterUsed == 0) {
                usedLetters[count] = guess;
                count++;
            } else if (letterUsed == 1) {
                letterUsed = 0;
                continue;
            }

            temp = filledLetters;
            for (int j = 0; j < strlen(word); j++) {
                if (guess == word[j]) {
                    letters[j] = 1;
                    filledLetters++;
                } else if (letters[j] != 1) letters[j] = 0;
            }

            if (temp == filledLetters) guesses--;

            printf("\n\nGuesses Left: %d\n\n", guesses);

            for (int k = 0; k < strlen(word); k++) {
                if (letters[k] == 1) printf("%c ", word[k]);
                else printf("_ ");
            }

            if (filledLetters < strlen(word) && guesses == 0) printf("\nYou Lose!\nWord: %s", word);
            else if (filledLetters >= strlen(word)) {
                score++;
                printf("\nYou win!");
            }

            if (filledLetters >= strlen(word) || guesses <= 0) {
                printf("\nCurrent Score: %d/%d", score, i + 1);

                printf("\n\nAgain? (y/n): ");
                scanf(" %c", &again);

                again = tolower(again);
            }
        }

        if (again == 'n') break;
    }
    
    fclose(words);
    // printArrayHead(wordsArray, 500);

    for (int i = 0; i < 500; i++)
        free(wordsArray[i]);

    return 0;
}

void printArrayHead(char *array[], int n) {
    for (int i = 0; i < n; i++)
        printf("\n%s", array[i]);
}

int binarySearch(int array[], int left, int right, int target) {
    int mid;
    while (left <= right) {
        mid = left + (right - left) / 2; // mid of the search window
        if (array[mid] == target) return mid;
        else if (array[mid] < target) left = mid + 1;
        else right = mid - 1;
    }

    return -1;
}