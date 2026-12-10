#include <stdio.h>
#include <stdlib.h>

// Прототип функції підрахунку локальних мінімумів
int count_local_minima(const short *arr, int n);

int main(void) {
    int n;

    printf("--- Laboratorna robota #6, Zavdannya 1 (Variant 6) ---\n");
    printf("Vvedit kilkist elementiv masyvu N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Pomylka: nepravylnyi rozmir masyvu!\n");
        return 1;
    }

    // Динамічне виділення пам'яті під N елементів типу short через calloc
    short *arr = (short *)calloc((size_t)n, sizeof(short));
    if (arr == NULL) {
        printf("Pomylka: nedostatno RAM dlya vydilennya masyvu!\n");
        return 1;
    }

    printf("Vvedit %d tsilykh chysel (typ short):\n", n);
    for (int i = 0; i < n; i++) {
        int val;
        printf("  arr[%d] = ", i);
        if (scanf("%d", &val) != 1) {
            printf("Pomylka vvodu elementa!\n");
            free(arr);
            arr = NULL;
            return 1;
        }
        arr[i] = (short)val;
    }

    int local_mins = count_local_minima(arr, n);
    printf("\nKilkist lokalnykh minimumiv: %d\n", local_mins);

    // Звільнення пам'яті та обов'язкове занулення покажчика
    free(arr);
    arr = NULL;

    return 0;
}

int count_local_minima(const short *arr, int n) {
    if (arr == NULL || n < 3) {
        return 0;
    }

    int count = 0;
    for (int i = 1; i < n - 1; i++) {
        if (arr[i] < arr[i - 1] && arr[i] < arr[i + 1]) {
            count++;
        }
    }

    return count;
}