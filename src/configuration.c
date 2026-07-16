#include <stdio.h>
#include <stdlib.h>
#include "../include/configuration.h"

/**
* Funcao que trata dos dados recebidos num ficheiro.
* Em cada linha deste ficheiro é listado um dos argumentos iniciais de hOSpital.
*/
void get_args(char* filename, struct data_container* data) {
    char path_name[256];

    snprintf(path_name, sizeof(path_name), "../%s", filename);

    FILE *ficheiro = fopen(path_name, "r");
    
    if (ficheiro == NULL) {
        perror("[Main] Ficheiro invalido");
        exit(1);
    }

    if (fscanf(ficheiro, "%d", &data->max_ads) != 1 ||
        fscanf(ficheiro, "%d", &data->buffers_size) != 1 ||
        fscanf(ficheiro, "%d", &data->n_patients) != 1 ||
        fscanf(ficheiro, "%d", &data->n_receptionists) != 1 ||
        fscanf(ficheiro, "%d", &data->n_doctors) != 1 ||
        fscanf(ficheiro, "%s", data->log_filename) != 1 ||
        fscanf(ficheiro, "%s", data->statistics_filename) != 1 ||
        fscanf(ficheiro, "%d", &data->alarm_time) != 1) {

        perror("[Main] Erro de leitura");
        fclose(ficheiro);
        exit(1);
    }

    fclose(ficheiro);
}