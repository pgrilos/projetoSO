#ifndef LOG_H_GUARD
#define LOG_H_GUARD

#include <stdlib.h>
#include <stdio.h>
#include "main.h"

/**
 * Função que abre o ficheiro de log onde será escrito as operações solicitadas pelo utilizador.
*/
FILE *open_log_file(struct data_container* data);

/**
 * Função que escreve no ficheiro de log as operações solicitadas pelo utilizador.
*/
void write_log_operation(FILE *log_file, char *operation, char *arguments);

/**
 * Função que fecha o ficheiro de log onde será escrito as operações solicitadas pelo utilizador.
*/
void close_log_file(FILE *log_file);

#endif