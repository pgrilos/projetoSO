#include <stdlib.h>
#include <time.h>
#include "../include/main.h"


/*
* Função que escreve todas as informacoes relevantes no ficheiro stats
*/
void write_stats(struct data_container* data);

/**
 * Funcao para formatar o tempo de acordo com ex: 14/04/2024_14:53:19.806
*/
char* format_time(struct timespec time, char* string_time );

/**
 * Funcao para subtrair dois valores timespec
*/
struct timespec subtract_timespec(struct timespec t1, struct timespec t2);