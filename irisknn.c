#include<stdio.h>
#include<math.h>
#include<string.h>
#define FILEPATH "iris.csv"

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
    Flower flowers[150];
    FILE *file = fopen(FILEPATH, "r");
    int k, setosa = 0, versicolor = 0, virginica = 0;
    float sepalLength, sepalWidth, petalLength, petalWidth;

    if (file == NULL) {
        printf("Error: Cannot open file at [%s]", FILEPATH);
        return 1;
    }

    char header[256];
    fgets(header, sizeof(header), file);

    for (int i = 0; i < 150; i++)
        fscanf(file, "%f,%f,%f,%f,%s", &flowers[i].sepalLength, &flowers[i].sepalWidth, 
            &flowers[i].petalLength, &flowers[i].petalWidth, &flowers[i].species);

    printf("Enter K value (1-49): ");
    scanf("%d", &k);
    while (k < 1 || k > 49) {
        printf("Error: Invalid entry");
        printf("Enter K value (1-49): ");
        scanf("%d", &k);
    }

    printf("Enter sepal length: ");
    scanf("%f", &sepalLength);
    printf("Enter sepal width: ");
    scanf("%f", &sepalWidth);
    printf("Enter petal length: ");
    scanf("%f", &petalLength);
    printf("Enter petal width: ");
    scanf("%f", &petalWidth);
    // printf("%f %f %f %f", sepalLength, sepalWidth, petalLength, petalWidth);

    calculateDistance(sepalLength, sepalWidth, petalLength, petalWidth, flowers, 150);
    quickSort(flowers, 0, 149);

    for (int i = 0; i < k; i++) {
        if (strcmp(flowers[i].species, "\"Setosa\"") == 0) setosa++;
        else if (strcmp(flowers[i].species, "\"Versicolor\"") == 0) versicolor++;
        else virginica++;
    }

    if (setosa > versicolor && setosa > virginica) printf("Predicted flower: Setosa");
    else if (versicolor > setosa && versicolor > virginica) printf("Predicted flower: Versicolor");
    else printf("Predicted flower: Virginica");

    fclose(file);
    printFlowerHead(flowers, 150);
    printf("\n\nSetosa: %d\nVersicolor: %d\nVirginica: %d", setosa, versicolor, virginica);
    return 0;
}

void printFlowerHead(Flower array[], int n) {
    for (int i = 0; i < n; i++)
        printf("\n%f, %f, %f, %f, %f, %s", array[i].sepalLength, array[i].sepalWidth, 
            array[i].petalLength, array[i].petalWidth, array[i].distance, array[i].species);
}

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