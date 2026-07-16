#include "../include/hospsignal.h"
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <stdlib.h>

extern struct data_container *data;
extern struct communication *comm;
extern struct semaphores *sems;

/**
 * Termina a execução do programa ao receber o comando ctrl-C
*/
void ctrlC() {
    printf("\nTerminar a execução de hOSpital\n");
    end_execution(data, comm, sems);
    exit(0);
}

/**
 * Captura o sinal de fim do programa e liberta todos os recursos reservados
*/
void capture_signal() {
    signal(SIGINT, ctrlC);
}

/**
 * Imprime para o ecrã o estado atual de todas as admissões
*/
void print_informations() {
    for(int i = 0; i < data->max_ads; i++) {
        if (data->results[i].id == i) {
            struct admission admission_temp;
            admission_temp = data->results[i];
            if(admission_temp.status == 'A') {
                printf("ad:%d status:%c start_time: %ld patient:%d patient_time: %ld receptionist:%d \n", i, admission_temp.status, admission_temp.create_time.tv_sec, admission_temp.receiving_patient,
                    admission_temp.patient_time.tv_sec, admission_temp.receiving_receptionist);
                printf("receptionist_time: %ld doctor:%d doctor_time: %ld \n", admission_temp.receptionist_time.tv_sec, admission_temp.receiving_doctor,
                    admission_temp.doctor_time.tv_sec); 
            } else if (admission_temp.status == 'P') {
                printf("ad:%d status:%c start_time: %ld patient:%d patient_time: %ld \n", i, admission_temp.status, admission_temp.create_time.tv_sec,
                admission_temp.receiving_patient, admission_temp.patient_time.tv_sec);

            } else {
                printf("ad:%d status:%c start_time: %ld \n", i, admission_temp.status, admission_temp.create_time.tv_sec);
            }
        } else {    
            break;
        }
        
    }
}

/**
 * Define o alarme e chama a função que imprime as informações no fim do tempo definido no ficheiro
*/
void set_time_alarm(int alarm_signal_time) {
    struct itimerval val;
    signal(SIGALRM, print_informations);
    val.it_value.tv_sec = alarm_signal_time;
    val.it_value.tv_usec = 0;
    val.it_interval.tv_sec = alarm_signal_time;
    val.it_interval.tv_usec = 0;
    setitimer(ITIMER_REAL, &val, 0);
}