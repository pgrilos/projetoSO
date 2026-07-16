/*
*Grupo 011
*fc59835 Eduardo Marques
*fc59835 Ravi Abreu
*fc59870 Pedro Silva
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>
#include "../include/process.h"
#include "../include/patient.h"
#include "../include/receptionist.h"
#include "../include/doctor.h"
#include "../include/process-private.h"

/* Função que inicia um novo processo Paciente através da função fork do SO. O novo
* processo irá executar a função execute_patient respetiva, fazendo exit do retorno.
* O processo pai devolve o pid do processo criado.
*/
int launch_patient(int patient_id, struct data_container* data, struct communication* comm, struct semaphores* sems) {
    int pid = fork();

    if(pid == -1) {
        perror("fork patient");
        exit(1);
    }

    if(pid == 0) {
        signal(SIGINT, ctrlC_process);
        int result;
        result = execute_patient(patient_id, data, comm, sems);
        data->patient_stats[patient_id] = result;
        exit(result);
    } else {
        return pid;
    }
    return 0;
}

/* Função que inicia um novo processo Rececionista através da função fork do SO. O novo
* processo irá executar a função execute_receptionist, fazendo exit do retorno.
* O processo pai devolve o pid do processo criado.
*/
int launch_receptionist(int receptionist_id, struct data_container* data, struct communication* comm, struct semaphores* sems) {
    int pid = fork();
    
    if(pid == -1) {
        perror("fork receptionist");
        exit(1);
    }

    if(pid == 0) {
        signal(SIGINT, ctrlC_process);
        int result;
        result = execute_receptionist(receptionist_id, data, comm, sems);
        data->receptionist_stats[receptionist_id] = result;
        exit(result);
    } else {    
        return pid;
    }
    return 0;
}

/* Função que inicia um novo processo Médico através da função fork do SO. O novo
* processo irá executar a função execute_doctor, fazendo exit do retorno.
* O processo pai devolve o pid do processo criado.
*/
int launch_doctor(int doctor_id, struct data_container* data, struct communication* comm, struct semaphores* sems) {
    int pid = fork();

    if(pid == -1) {
        perror("fork doctor");
        exit(1);
    }

    if(pid == 0) {
        signal(SIGINT, ctrlC_process);
        int result;
        result = execute_doctor(doctor_id, data, comm, sems);
        data->doctor_stats[doctor_id] = result;
        exit(result);
    } else {
        return pid;
    }
    return 0;
}

/* Função que espera que um processo termine através da função waitpid. 
* Devolve o retorno do processo, se este tiver terminado normalmente.
*/
int wait_process(int process_id){
    int status;

    waitpid(process_id, &status, 0);

    if(WIFEXITED(status)){
        return WEXITSTATUS(status);
    }
    return -1;
}


/**
 * Ignora o sinal de CTRL-C deixando apenas o processo pai finalizar o resto dos processos
*/
void ctrlC_process(int num_signal) {
    signal(SIGINT, SIG_IGN);
}