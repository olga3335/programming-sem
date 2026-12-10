#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int capacity = 8;
    int count = 0;

    printf("--- Laboratorna robota #6, Zavdannya 2 (Variant 6) ---\n");
    printf("Vvedit tsili chysla (-1 dlya zavershennya):\n");

    int *buf = (int *)malloc((size_t)capacity * sizeof(int));
    if (buf == NULL) {
        printf("Pomylka: nedostatno RAM dlya pochatkovoho bufera!\n");
        return 1;
    }

    while (1) {
        int val;
        if (scanf("%d", &val) != 1) {
            printf("Pomylka vvodu!\n");
            free(buf);
            buf = NULL;
            return 1;
        }

        if (val == -1) {
            break;
        }

        if (count == capacity) {
            int new_capacity = capacity + (capacity / 2);
            if (new_capacity <= capacity) {
                new_capacity = capacity + 1;
            }

            int *tmp = (int *)realloc(buf, (size_t)new_capacity * sizeof(int));
            if (tmp == NULL) {
                printf("Pomylka: nedostatno RAM pry rozshyrenni bufera!\n");
                free(buf);
                buf = NULL;
                return 1;
            }

            buf = tmp;
            capacity = new_capacity;
        }

        buf[count] = val;
        count++;
    }

    printf("\nFinalna kilkist elementiv: %d (mistkist bufera: %d)\n", count, capacity);
    printf("Nakopycheni elementy:\n");
    for (int i = 0; i < count; i++) {
        printf("  [%d] = %d\n", i, buf[i]);
    }

    free(buf);
    buf = NULL;

    return 0;
}