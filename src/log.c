#include "log.h"
#include <time.h>

/*
* Função que abre o ficheiro de log onde será escrito as operações solicitadas pelo utilizador.
*/
FILE *open_log_file(struct data_container* data){
    FILE *log_file = fopen(data->log_filename, "w");

    if (log_file == NULL) {
        perror("Erro ao abrir o ficheiro de log");
        exit(1);
    }
    
    return log_file;
}

/*
* Função que escreve no ficheiro de log as operações solicitadas pelo utilizador.
*/
void write_log_operation(FILE *log_file, char *operation, char *arguments){
    struct timespec timestamp;
    if(clock_gettime(CLOCK_REALTIME, &timestamp) == -1){
        perror( "clock gettime" );
        exit( EXIT_FAILURE );
    }
    struct tm *local_time = localtime(&timestamp.tv_sec);
    int milliseconds = timestamp.tv_nsec / 1000000;
    fprintf(log_file, "%d/%d/%d_%d:%d:%d.%03ld %s %s\n", local_time->tm_mday, 1 + local_time-> tm_mon, 1900 +  local_time-> tm_year, local_time-> tm_hour, local_time-> tm_min, local_time-> tm_sec, (long)milliseconds, operation, arguments);


}

/*
* Função que fecha o ficheiro de log onde será escrito as operações solicitadas pelo utilizador.
*/
void close_log_file(FILE *log_file){
    fclose(log_file);
}