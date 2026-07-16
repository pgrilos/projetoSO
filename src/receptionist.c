/*
*Grupo 011
*fc59835 Eduardo Marques
*fc59835 Ravi Abreu
*fc59870 Pedro Silva
*/

#include <stdio.h>
#include "../include/receptionist.h"


/* Função principal de um Rececionista. Deve executar um ciclo infinito onde em 
* cada iteração lê uma admissão dos pacientes e se a mesma tiver id 
* diferente de -1 e se data->terminate ainda for igual a 0, processa-a e
* a encaminha para os médicos. Admissões com id igual a -1 são 
* ignoradas (ad inválida) e se data->terminate for igual a 1 é porque foi 
* dada ordem de terminação do programa, portanto deve-se fazer return do
* número de admissões realizadas. Para efetuar estes passos, pode usar os
* outros métodos auxiliares definidos em receptionist.h.
*/
int execute_receptionist(int receptionist_id, struct data_container* data, struct communication* comm, struct semaphores* sems) {

    struct admission temporary_ad;

    while(*(data->terminate) == 0) {
        receptionist_receive_admission(&temporary_ad, data, comm, sems);
        if(*(data->terminate) == 1){
            return data->receptionist_stats[receptionist_id];
        }else if (temporary_ad.id != -1) {
            receptionist_process_admission(&temporary_ad, receptionist_id, data, sems);
            printf("[Receptionist %d] Recebi a admissão %d!\n", receptionist_id, temporary_ad.id);
            receptionist_send_admission(&temporary_ad, data, comm, sems);
        }
    }
    return 0;
}

/* Função que lê uma admissão do buffer de memória partilhada entre os pacientes e os rececionistas.
* Antes de tentar ler a admissão, deve verificar se data->terminate tem valor 1.
* Em caso afirmativo, retorna imediatamente da função.
*/
void receptionist_receive_admission(struct admission* ad, struct data_container* data, struct communication* comm, struct semaphores* sems) {
    if(*(data->terminate) == 0) {
        consume_begin(sems->patient_receptionist);
        read_patient_receptionist_buffer(comm->patient_receptionist, data->buffers_size, ad);
        consume_end(sems->patient_receptionist);
    }
}

/* Função que realiza uma admissão, alterando o seu campo receiving_receptionist para o id
* passado como argumento, alterando o estado da mesma para 'R' (receptionist), e 
* incrementando o contador de admissões realizadas por este rececionista no data_container. 
* Atualiza também a admissão na estrutura data.
*/
void receptionist_process_admission(struct admission* ad, int receptionist_id, struct data_container* data, struct semaphores* sems) {
    store_receptionist_received_time(ad); 
    ad->receiving_receptionist = receptionist_id;
    ad->status = 'R';
    semaphore_lock(sems->receptionist_stats_mutex);
    semaphore_lock(sems->results_mutex);
    (data->receptionist_stats[receptionist_id])++;
    data->results[ad->id] = *ad;
    semaphore_unlock(sems->results_mutex);
    semaphore_unlock(sems->receptionist_stats_mutex);
}

/* Função que escreve uma admissão no buffer de memória partilhada entre
* os rececionistas e os médicos.
*/
void receptionist_send_admission(struct admission* ad, struct data_container* data, struct communication* comm, struct semaphores* sems) {
    produce_begin(sems->receptionist_doctor);
    write_receptionist_doctor_buffer(comm->receptionist_doctor, data->buffers_size, ad);
    produce_end(sems->receptionist_doctor);
}


