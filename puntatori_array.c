
#include <stdio.h>
#include <string.h>

int main(void) {

    int numeri[] = {0, 111, 222, 333, 444, 555, 666};
    int num_nl, numero, i, j;
    int *punt_array;

    num_nl = 0;
    punt_array = numeri;

    printf("numeri[1]=%d:\n", numeri[1]);
    printf("punt_array = %p, elem 2 = %d:\n", punt_array, *(punt_array+2));
    printf("punt_array = %p, elem 2 = %d:\n", numeri, *(numeri+4));

    return 0;
}
