#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

typedef struct {
    int matricola;
    char nome[31];
    char esame[31];
    int cfu;
    int voto;
} Record;

int leggi_record(const char *riga, Record *record) {
    char campo_matricola[7];
    char campo_cfu[3];
    char campo_voto[3];

    if (strlen(riga) < 70) {
        return 0;
    }

    memcpy(campo_matricola, riga, 6);
    campo_matricola[6] = '\0';

    memcpy(record->nome, riga + 6, 30);
    record->nome[30] = '\0';

    memcpy(record->esame, riga + 36, 30);
    record->esame[30] = '\0';

    memcpy(campo_cfu, riga + 66, 2);
    campo_cfu[2] = '\0';

    memcpy(campo_voto, riga + 68, 2);
    campo_voto[2] = '\0';

    if (sscanf(campo_matricola, "%d", &record->matricola) != 1 ||
        sscanf(campo_cfu, "%d", &record->cfu) != 1 ||
        sscanf(campo_voto, "%d", &record->voto) != 1) {
        return 0;
    }

    if (record->cfu < 3 || record->cfu > 12 ||
        record->voto < 18 || record->voto > 30) {
        return 0;
    }

    return 1;
}

int main(void) {
    FILE *input_file;
    FILE *output_file;
    char riga[128];
    Record record;
    int record_letti = 0;
    int numero_riga = 0;

    if (mkdir("output", 0777) != 0 && errno != EEXIST) {
        perror("Errore nella creazione della cartella output");
        return 1;
    }

    input_file = fopen("input/file_inp.txt", "r");
    if (input_file == NULL) {
        perror("Errore nell'apertura del file input");
        return 1;
    }

    output_file = fopen("output/file_out.txt", "w");
    if (output_file == NULL) {
        perror("Errore nell'apertura del file output");
        fclose(input_file);
        return 1;
    }

    while (fgets(riga, sizeof(riga), input_file) != NULL) {
        record_letti++;
        numero_riga++;

        if (!leggi_record(riga, &record)) {
            fprintf(stderr, "Record non valido alla riga %d\n", numero_riga);
            fclose(input_file);
            fclose(output_file);
            return 1;
        }

        if (fprintf(output_file, "%06d%-30s%-30s%02d%02d\n",
                    record.matricola,
                    record.nome,
                    record.esame,
                    record.cfu,
                    record.voto) < 0) {
            perror("Errore nella scrittura del file output");
            fclose(input_file);
            fclose(output_file);
            return 1;
        }
    }

    fclose(input_file);

    if (fclose(output_file) != 0) {
        perror("Errore nella chiusura del file output");
        return 1;
    }

    printf("Numero di record letti e scritti: %d\n", record_letti);

    return 0;
}
