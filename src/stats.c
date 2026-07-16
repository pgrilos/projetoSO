#include "stats.h"
#include "main.h"
#include <stdio.h>



/*
* Função que escreve todas as informacoes relevantes no ficheiro stats
*/
void write_stats(struct data_container* data){
    FILE *stats;
    stats = fopen(data->statistics_filename, "w");
    if(stats != NULL){
        fprintf(stats, "Process Statistics: \n");
        for(int i = 0; i < data->n_patients; i++){
            fprintf(stats, "       Patient %d requested %d admissions!\n", data->patient_pids[i], data->patient_stats[i]);
        }
        for(int i = 0; i < data->n_receptionists; i++){
            fprintf(stats, "       Receptionist %d forwarded %d admissions!\n", data->receptionist_pids[i], data->receptionist_stats[i]);
        }
        for(int i = 0; i < data->n_doctors; i++){
            fprintf(stats, "       Doctor %d processed %d admissions!\n", data->doctor_pids[i], data->doctor_stats[i]);
        }

        fprintf(stats, "\n");
        fprintf(stats, "Admission Statistics: \n");
        char string_time [500];
        int i = 0;
        while (data->results[i].id == i && data->results[i].status != '\0'){
            fprintf(stats, "Admission: %d \n", data->results[i].id);
            fprintf(stats, "Status: %c \n", data->results[i].status);
            fprintf(stats, "Patient id: %d \n", data->results[i].receiving_patient);
            fprintf(stats, "Receptionist id: %d \n", data->results[i].receiving_receptionist);
            fprintf(stats, "Doctor id: %d \n", data->results[i].receiving_doctor);
            fprintf(stats, "Start time: %s \n", format_time(data->results[i].create_time, string_time));
            fprintf(stats, "Patient time: %s \n", format_time(data->results[i].patient_time, string_time));
            fprintf(stats, "Receptionist time: %s \n", format_time(data->results[i].receptionist_time, string_time));
            fprintf(stats, "Doctor time: %s \n", format_time(data->results[i].doctor_time, string_time));

            struct timespec total_time = subtract_timespec(data->results[i].doctor_time, data->results[i].create_time);
        double total_seconds = total_time.tv_sec + (double)total_time.tv_nsec / 1000000000; // Convertendo para segundos com precisão decimal
        fprintf(stats, "Total Time: %.3f\n", total_seconds);
            
            fprintf(stats, "\n");
            i++;
        }

    }else{
        printf("Erro ao abrir ficheiro");
        exit(1);
    }
    fclose(stats);
}

/**
 * Funcao para formatar o tempo de acordo com ex: 14/04/2024_14:53:19.806
*/
char* format_time(struct timespec time, char* string_time ){
    struct tm *local_time = localtime(&time.tv_sec);
    int milliseconds = time.tv_nsec / 1000000;
    sprintf(string_time,"%02d/%0d/%04d_%02d:%02d:%02d.%03d",local_time->tm_mday, 1 + local_time-> tm_mon, 1900 +  local_time-> tm_year,
            local_time-> tm_hour, local_time-> tm_min, local_time-> tm_sec, milliseconds);
    return string_time;
}

/**
 * Funcao para subtrair dois valores timespec
*/
struct timespec subtract_timespec(struct timespec t1, struct timespec t2) {
    struct timespec resultado;

    resultado.tv_sec = t1.tv_sec - t2.tv_sec;

    if (t1.tv_nsec < t2.tv_nsec) {
        resultado.tv_sec--;
        resultado.tv_nsec = t1.tv_nsec + 1000000000 - t2.tv_nsec;
    } else {
        resultado.tv_nsec = t1.tv_nsec - t2.tv_nsec;
    }

    return resultado;
}

