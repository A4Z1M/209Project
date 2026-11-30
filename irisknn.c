#include<stdio.h>
#include<math.h>
#include<string.h>
#define FILEPATH "iris.csv"

// data structure to organize flower properties
typedef struct Flower {
    float sepalLength, sepalWidth, petalLength, petalWidth, distance;
    char species[15];
} Flower;

void printFlowerHead(Flower array[], int n);
void calculateDistance(float userSL, float userSW, float userPL, float userPW, Flower flowersArray[], int n);
void swap(Flower array[], int a, int b);
float partition(Flower array[], int left, int right);
void quickSort(Flower array[], int left, int right);

int main() {
    // delcare and initialze variables
    Flower flowers[150];
    FILE *file = fopen(FILEPATH, "r");
    int k;
    char *species[3] = {"Setosa", "Versicolor", "Virginica"};
    int counts[3] = {0, 0, 0};
    int minValue[3] = {-1, -1, -1};
    float sepalLength, sepalWidth, petalLength, petalWidth;

    // validate file open
    if (file == NULL) {
        printf("Error: Cannot open file at [%s]", FILEPATH);
        return 1;
    }

    // skip csv header line
    char header[256];
    fgets(header, sizeof(header), file);

    // store csv values into flowers array
    for (int i = 0; i < 150; i++)
        fscanf(file, "%f,%f,%f,%f,%s", &flowers[i].sepalLength, &flowers[i].sepalWidth, 
            &flowers[i].petalLength, &flowers[i].petalWidth, &flowers[i].species);

    // take user K input and check for invalid entries
    printf("Enter K value (1-49): ");
    scanf("%d", &k);
    while (k < 1 || k > 49) {
        printf("Error: Invalid entry");
        printf("\nEnter K value (1-49): ");
        scanf("%d", &k);
    }

    // user inputs flower query
    printf("Enter sepal length: ");
    scanf("%f", &sepalLength);
    printf("Enter sepal width: ");
    scanf("%f", &sepalWidth);
    printf("Enter petal length: ");
    scanf("%f", &petalLength);
    printf("Enter petal width: ");
    scanf("%f", &petalWidth);
    // printf("%f %f %f %f", sepalLength, sepalWidth, petalLength, petalWidth);

    // calculate distance from user-query to actual flower values
    calculateDistance(sepalLength, sepalWidth, petalLength, petalWidth, flowers, 150);
    // sort flower array (asc)
    quickSort(flowers, 0, 149);

    // count each flower occurance within range of K
    for (int i = 0; i < k; i++) {
        int flowerIndex;
        if (strcmp(flowers[i].species, "\"Setosa\"") == 0) flowerIndex = 0;
        else if (strcmp(flowers[i].species, "\"Versicolor\"") == 0) flowerIndex = 1;
        else flowerIndex = 2;

        counts[flowerIndex]++;

        if (minValue[flowerIndex] < 0) minValue[flowerIndex] = flowers[i].distance;
    }

    // finds the highest probable flower and breaks a tie if necessary
    int best = -1;
    for (int i = 0; i < 3; i++) {
        if (counts[i] == 0) continue;
        if ((best == -1) || ((counts[best] == counts[i]) && (flowers[i].distance < flowers[best].distance)) || (counts[best] > counts[i])) {
            best = i;
        }
    }

    fclose(file);
    // printFlowerHead(flowers, 150);
    // printf("\n\nSetosas: %d\nVersicolors: %d\nVirginicas: %d", counts[0], counts[1], counts[2]);
    printf("\n\nPredicted flower: %s", species[best]);
    return 0;
}

// print flowers elements for debugging
void printFlowerHead(Flower array[], int n) {
    for (int i = 0; i < n; i++)
        printf("\n%f, %f, %f, %f, %f, %s", array[i].sepalLength, array[i].sepalWidth, 
            array[i].petalLength, array[i].petalWidth, array[i].distance, array[i].species);
}

// calculate distance from user-query to actual flower values
void calculateDistance(float userSL, float userSW, float userPL, float userPW, Flower a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i].distance = sqrt(pow(userSL - a[i].sepalLength, 2) + pow(userSW - a[i].sepalWidth, 2) 
        + pow(userPL - a[i].petalLength, 2) + pow(userPW - a[i].petalWidth, 2));
    }
}

// quicksort algorithm
void swap(Flower array[], int a, int b) {
    Flower temp = array[a];
    array[a] = array[b];
    array[b] = temp;
}

float partition(Flower array[], int left, int right) {
    float pivot = array[right].distance;
    int pivotIndex = left;
    
    for (int i = left; i < right; i++) {
        if (array[i].distance < pivot) {
            swap(array, i, pivotIndex);
            pivotIndex++;
        }
    }

    swap(array, pivotIndex, right);
    return pivotIndex;
}

void quickSort(Flower array[], int left, int right) {
    if (left < right) {
        int pivot = partition(array, left, right);
        quickSort(array, left, pivot - 1);
        quickSort(array, pivot + 1, right);
    }
}