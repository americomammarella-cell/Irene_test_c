
#include <stdio.h>
#include <string.h>

int main(void) {

    int numeri = {0, 111, 222, 333, 444, 555, 666};
    int num_nl, numero, i, j;
    int *punt_array;

    num_nl = 0;
    punt_array = numeri;
    
    printf("Elenco delle lettere e numerosita' nella stringa inserita:\n");
    for (j = 0; j < num_nl; j++) {
        printf("Lettera '%c': %d volte\n", lettere[j], num_lettere[j]);
    }

    return 0;
}
