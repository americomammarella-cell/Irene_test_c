
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(void) {

    int numeri[] = {0, 111, 222, 333, 444, 555, 666};
    int i;
    int *punt_array;
    int *punt_malloc;
    int *temp;

    punt_array = numeri;

    printf("numeri[1]=%d:\n", numeri[1]);
    printf("punt_array = %p, elem 2 = %d:\n", punt_array, *(punt_array+2));
    printf("punt_array = %p, elem 2 = %d:\n", numeri, *(numeri+4));

    punt_malloc = malloc(sizeof(int) * 10);
    if (punt_malloc == NULL) {
        fprintf(stderr, "Errore di allocazione dinamica\n");
        return 1;
    }

    memcpy(punt_malloc, numeri, 7 * sizeof(int));

    for (i = 0; i < 10; i++) {
        printf("punt_malloc = %p, elem %d = %d:\n", punt_malloc, i, *(punt_malloc+i));
    }

    temp = realloc(punt_malloc, sizeof(int) * 20);
    if (temp == NULL) {
        fprintf(stderr, "Errore di allocazione dinamica\n");
        return 1;
    }
    punt_malloc = temp;

    for (i = 0; i < 20; i++) {
        printf("punt_malloc = %p, elem %d = %d:\n", punt_malloc, i, *(punt_malloc+i));
    }

    return 0;
}
