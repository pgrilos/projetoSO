/*
*Grupo 011
*fc59835 Eduardo Marques
*fc59835 Ravi Abreu
*fc59870 Pedro Silva
*/

#include <stdio.h>
#include "../include/patient.h"

/* Função principal de um Paciente. Deve executar um ciclo infinito onde em 
* cada iteração lê uma admissão da main e se data->terminate ainda 
* for igual a 0, processa-a. Admissões com id igual a -1 são ignoradas
* (ad inválida) e se data->terminate for igual a 1 é porque foi dada ordem
* de terminação do programa, portanto deve-se fazer return do número de 
* admissões pedidas. Para efetuar estes passos, pode usar os outros
* métodos auxiliares definidos em patient.h.
*/
int execute_patient(int patient_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    
    struct admission admissao_atual;

    while(*(data -> terminate) == 0) {
                    
        patient_receive_admission(&admissao_atual, patient_id, data, comm, sems);

        if(*(data -> terminate) == 1){
            return data-> patient_stats[patient_id];
        } else if(admissao_atual.id != -1){
            patient_process_admission(&admissao_atual, patient_id, data, sems);
            printf("[Patient %d] Recebi a admissão %d!\n", patient_id, admissao_atual.id);
            patient_send_admission(&admissao_atual, data, comm, sems);
        }       
    }
    return 0;
}

/* Função que lê uma admissão (do buffer de memória partilhada entre a main
* e os pacientes) que seja direcionada a patient_id. Antes de tentar ler a admissão, deve
* verificar se data->terminate tem valor 1. Em caso afirmativo, retorna imediatamente da função.
*/
void patient_receive_admission(struct admission* ad, int patient_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    if(*(data -> terminate) == 0){  
        consume_begin(sems -> main_patient);
        read_main_patient_buffer(comm -> main_patient, patient_id, data->buffers_size, ad);

        if(ad->id == -1) {
            //se o id da admissão for -1 volta com os valores dos semaforos, deixando que o proximo paciente consiga ler a admissão
            sem_wait(sems->main_patient->empty);
            sem_post(sems->main_patient->full);
        }
        consume_end(sems -> main_patient);
    }
}

/* Função que valida uma admissão, alterando o seu campo receiving_patient para o patient_id
* passado como argumento, alterando o estado da mesma para 'P' (patient), e 
* incrementando o contador de admissões solicitadas por este paciente no data_container. 
* Atualiza também a admissão na estrutura data.
*/
void patient_process_admission(struct admission* ad, int patient_id, struct data_container* data, struct semaphores* sems){
    store_patient_received_time(ad);  
    ad -> receiving_patient = patient_id;
    ad-> status = 'P';
    semaphore_lock(sems->patient_stats_mutex);
    semaphore_lock(sems->results_mutex);
    (data -> patient_stats[patient_id])++;
    data->results[ad->id] = *ad;
    semaphore_unlock(sems->results_mutex);
    semaphore_unlock(sems->patient_stats_mutex);
}


/* Função que escreve uma admissão no buffer de memória partilhada entre os
* pacientes e os rececionistas.
*/
void patient_send_admission(struct admission* ad, struct data_container* data, struct communication* comm, struct semaphores* sems){
    produce_begin(sems->patient_receptionist);
    write_patient_receptionist_buffer (comm->patient_receptionist, data->buffers_size, ad);
    produce_end(sems->patient_receptionist);
}    