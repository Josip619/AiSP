/*Napiši program koji generira N slučajnih brojeva i sprema ih u niz. Generirani niz treba sortirati
primjenom svih slijedećih algoritama:
a) Exchange sort
b) Selection sort
c) Insertion sort
d) Bubble sort
Za svaki algoritam potrebno je ispisati i vrijeme potrebno se sortira niz.*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*#ifdef _WIN32
#include <windows.h>

static double get_time_ms(void) {
    return (double)GetTickCount64();
}
#else
static double get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);                                             ALTERNATIVNA VERZIJA RACUNANJA VRIMENA ZA WINDOWSE
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
}
#endif*/

//Funkcija za provjeru tickratea (radin na linuxu i ne mogu koristit <windows.h>)

static double get_time_ms(void) {
     struct timespec ts;
     clock_gettime(CLOCK_MONOTONIC, &ts);
     return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
}

void zamijeni (int *a, int *b) {

     int temp = *a;
     *a = *b;
     *b = temp;
}

int sortirano(const int arr[], int n) {
     for (int i = 0; i < n - 1; i++) {
          if (arr[i] > arr[i + 1]) {
               return 0;
          }
     }
     return 1;
}

void exchangeSort(int arr[], int n) {

     for (int i = 0; i < n; i++) {
          for (int j = 1 + i; j<n; j++) {
               if (arr[j] < arr[i]) {
                    zamijeni(&arr[i], &arr[j]);
               }
          }
     }
}

void selectionSort(int arr[], int n) {
     for (int i = 0; i < n - 1; i++) {
          int temp = i;
          for (int j = i + 1; j < n; j++) {
               if (arr[j] < arr[temp]) {
                    temp = j;
               }
          }
          if (temp != i) {
               zamijeni(&arr[i], &arr[temp]);
          }
     }
}

void insertionSort(int arr[], int n) {
     for (int i = 1; i < n; i++) {
          int temp = arr[i];
          int j = i - 1;
          while (j >= 0 && arr[j] > temp) {
               arr[j + 1] = arr[j];
               j--;
          }
          arr[j + 1] = temp;
     }
}

void bubbleSort(int arr[], int n) {
     for (int i = 0; i < n - 1; i++) {
          for (int j = 0; j < n - i - 1; j++) {
               if (arr[j] > arr[j + 1]) {
                    zamijeni(&arr[j], &arr[j + 1]);

               }
          }
     }
}



int main(void) {

     int n = 0;

     printf("Unesite broj elemenata niza");
     scanf(" %d", &n);

     if ( n <= 0) {
          fprintf(stderr, " Broj elemenata treba biti veci od 0");
          return 1;
     }

     int *original = malloc(n * sizeof(int));
     int *work = malloc(n * sizeof(int));

     if (original == NULL || work == NULL) {
          printf(" Greska pri alokaciji memorije");
          free(original);
          free(work);
          return -1;
     }

     srand((unsigned int)time(NULL));
     for (int i = 0; i < n; i++) {
          original[i] = rand() % 100;
     }

     const char *imenaSortovi[] = {
          "a) Exchange Sort",
          "b) Selection sort",
          "c) Insertion sort",
          "d) bubble sort"
     };

     void (*sortovi[])(int[], int) = {
          exchangeSort,
          selectionSort,
          insertionSort,
          bubbleSort
     };

     printf("Sortiranje %d slucajnih brojeva:\n", n);

     for (int k = 0; k < 4; k++) {
          memcpy(work, original, n * sizeof(int));

          double start = get_time_ms();
          sortovi[k](work, n);
          double end = get_time_ms();

          printf("%-20s | %.4f ms | %s\n",
               imenaSortovi[k],
               end - start,
               sortirano(work, n) ? "OK" : "GRESKA");
     }

     free(original);
     free(work);
     }



