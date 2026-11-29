
#include <stdio.h>
#include <string.h>

struct band {
    char name[10];
    int digit;
    double multiplier;
    double tolerance;
    int tcr;
};

struct resistor {
    double resistance;
    double tolerance;
    int tcr;
};

int main() {

    /* Color reference table */

    struct band colors[12] = {
        {"black",  0, 1,           -1, 250},
        {"brown",  1, 10,          1,  100},
        {"red",    2, 100,         2,  50},
        {"orange", 3, 1000,        -1, 15},
        {"yellow", 4, 10000,       -1, 25},
        {"green",  5, 100000,      0.5, 20},
        {"blue",   6, 1000000,     0.25, 10},
        {"violet", 7, 10000000,    0.1, 5},
        {"grey",   8, 100000000,   0.05, 1},
        {"white",  9, 1000000000,  -1, -1},
        {"gold",  -1, 0.1,         5,  -1},
        {"silver",-1, 0.01,        10, -1}
    };

    struct resistor r;

    char input[100];
    char word[10];

    int bandIndex[6];

    int i, j = 0, k;
    int count = 0;
    int found;
    int tooLong = 0;

    /* Read input */

    printf("Input Color String: ");
    fgets(input, sizeof(input), stdin);

    /* Separate individual color names */

    for (i = 0; ; i++) {

        if (input[i] != ' ' && input[i] != '\n' &&
            input[i] != '\t' && input[i] != '\0' &&
            input[i] != '\r') {

            if (j < 9)
                word[j++] = input[i];
            else
                tooLong = 1;
        }

        else if (j > 0) {

            word[j] = '\0';

            if (tooLong) {
                printf("Invalid color name.\n");
                return 1;
            }

            /* Search for the color */

            found = -1;

            for (k = 0; k < 12; k++) {

                if (strcmp(word, colors[k].name) == 0) {
                    found = k;
                    break;
                }
            }

            if (found == -1) {
                printf("Invalid color: %s\n", word);
                return 1;
            }

            /* Check maximum number of bands */

            if (count == 6) {
                printf("Too many bands!\n");
                return 1;
            }

            bandIndex[count] = found;
            count++;

            j = 0;
            tooLong = 0;
        }

        if (input[i] == '\0')
            break;
    }

    /* Validate number of bands */

    if (count != 3 && count != 4 &&
        count != 5 && count != 6) {

        printf("Invalid number of bands!\n");
        return 1;
    }

    /* Validate significant digits */

    if (colors[bandIndex[0]].digit == -1 ||
        colors[bandIndex[1]].digit == -1) {

        printf("Invalid significant digit color!\n");
        return 1;
    }

    if ((count == 5 || count == 6) &&
        colors[bandIndex[2]].digit == -1) {

        printf("Invalid significant digit color!\n");
        return 1;
    }

    /* Calculate resistance */

    if (count == 3 || count == 4) {

        r.resistance =
            (colors[bandIndex[0]].digit * 10 +
             colors[bandIndex[1]].digit)
            * colors[bandIndex[2]].multiplier;
    }

    else {

        r.resistance =
            (colors[bandIndex[0]].digit * 100 +
             colors[bandIndex[1]].digit * 10 +
             colors[bandIndex[2]].digit)
            * colors[bandIndex[3]].multiplier;
    }

    /* Calculate tolerance */

    if (count == 3)
        r.tolerance = 20;

    else if (count == 4)
        r.tolerance = colors[bandIndex[3]].tolerance;

    else
        r.tolerance = colors[bandIndex[4]].tolerance;

    if (r.tolerance == -1) {
        printf("Invalid tolerance band!\n");
        return 1;
    }

    /* Calculate temperature coefficient */

    if (count == 6) {

        r.tcr = colors[bandIndex[5]].tcr;

        if (r.tcr == -1) {
            printf("Invalid TCR band!\n");
            return 1;
        }
    }

    /* Display output */

    printf("\nOutput: %.0f ohm with +/- %.2f%% tolerance",
           r.resistance, r.tolerance);

    if (count == 6)
        printf(" and %d ppm/K temperature coefficient", r.tcr);

    printf("\n");

    return 0;
}
