#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>
#define FILEPATH "words.txt"

void printArrayHead(char *array[], int n);
int binarySearch(int array[], int left, int right, int target);

int main() {
    // declare variables
    srand(time(NULL));
    FILE *words = fopen(FILEPATH, "r");
    char *wordsArray[500], again = 'y';
    int wordIndex, score = 0, usedWords[500], gameNum = 0;

    // validate file opening
    if (words == NULL) {
        printf("Error: Unable to open file");
        return 1;
    }

    // populate wordsArray with values from words.txt
    for (int i = 0; i < 500; i++) {
        wordsArray[i] = malloc(64);
        fscanf(words, "%63s", wordsArray[i]);
    }

    // main loop that iterates through all 500 words
    while (1) {
        if (gameNum == 499) {
            for (int i = 0; i < 500; i++)
                usedWords[i] = -1;
        }
        // declare and initialize random word chooser and prevent repeat words
        wordIndex = (int) rand() % 500;
        while (binarySearch(usedWords, 0, 499, wordIndex) != -1)
            wordIndex = (int) rand() % 500;

        char *word = wordsArray[wordIndex];
        usedWords[gameNum] = wordIndex;

        // begins the game and prints empty dashes
        printf("\n\nGame %d\n\n", gameNum + 1);
        for (int j = 0; j < strlen(word); j++)
            printf("_ ");

        // creates an array of zeros of as size corresponding to the number of letters in the word
        int letters[strlen(word)];
        for (int l = 0; l < strlen(word); l++)
            letters[l] = 0;

        // an array of letters the user has guessed in a game
        char usedLetters[26] = {'_'};
        int count = 0, letterUsed = 0;

        // count how many letters are filled and how many guesses are left
        int filledLetters = 0, guesses = 7, temp;
        char guess;

        // loop while the user still has guesses and not all letters are filled
        while (filledLetters < strlen(word) && guesses > 0 && again == 'y') {
            // prompt user for letter
            printf("\n\nGuess?: ");
            scanf(" %c", &guess);
            guess = tolower(guess);

            // check if the letter is alpha
            if (!isalpha(guess)) {
                printf("Invalid Input: Please enter a letter");
                continue;
            }

            // check if the letter is used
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

            // add each uniquely guessed letter to an array of guessed letters
            if (count < 26 && letterUsed == 0) {
                usedLetters[count] = guess;
                count++;
            } else if (letterUsed == 1) {
                letterUsed = 0;
                continue;
            }

            // check if the guessed letter is in the word
            temp = filledLetters;
            for (int j = 0; j < strlen(word); j++) {
                if (guess == word[j]) {
                    letters[j] = 1;
                    filledLetters++;
                } else if (letters[j] != 1) letters[j] = 0;
            }

            // if the letter was incorrect then remove a guess
            if (temp == filledLetters) guesses--;

            printf("\n\nGuesses Left: %d\n\n", guesses);

            // print dashes with filled letters
            for (int k = 0; k < strlen(word); k++) {
                if (letters[k] == 1) printf("%c ", word[k]);
                else printf("_ ");
            }

            // print win or loss and update overall score
            if (filledLetters < strlen(word) && guesses == 0) printf("\nYou Lose!\nWord: %s", word);
            else if (filledLetters >= strlen(word)) {
                score++;
                printf("\nYou win!");
            }

            // print score and prompt to play another round
            if (filledLetters >= strlen(word) || guesses <= 0) {
                printf("\nCurrent Score: %d/%d", score, gameNum + 1);

                printf("\n\nAgain? (y/n): ");
                scanf(" %c", &again);

                again = tolower(again);
            }
        }

        if (again == 'n') break;

        gameNum++;
    }
    
    fclose(words);
    // printArrayHead(wordsArray, 500);

    for (int i = 0; i < 500; i++)
        free(wordsArray[i]);

    return 0;
}

// print array head for debugging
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
