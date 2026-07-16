/*
*Grupo 011
*fc59835 Eduardo Marques
*fc59835 Ravi Abreu
*fc59870 Pedro Silva
*/

#include <stdio.h>
#include "../include/doctor.h"


/* Função principal de um Médico. Deve executar um ciclo infinito onde em 
* cada iteração lê uma admissão e se data->terminate ainda for igual a 0, processa-a e
* escreve-a para os resultados. Admissões com id igual a -1 são ignoradas
* (ad inválida) e se data->terminate for igual a 1 é porque foi dada ordem
* de terminação do programa, portanto deve-se fazer return do número de 
* consultas realizadas. Para efetuar estes passos, pode usar os outros
* métodos auxiliares definidos em doctor.h.
*/
int execute_doctor(int doctor_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    struct admission admissaoAtual;
    while(*(data -> terminate) == 0){
        doctor_receive_admission(&admissaoAtual, doctor_id, data, comm, sems);
        if(*(data->terminate) == 1){
            return data->doctor_stats[doctor_id];
        }else if (admissaoAtual.id != -1){
            printf("[Doctor %d] Recebi a admissão %d!\n \n", doctor_id, admissaoAtual.id);
            doctor_process_admission(&admissaoAtual, doctor_id, data, sems);
        }
    }
    return 0;
}

/* Função que lê uma admissão (do buffer de memória partilhada entre
* os rececionistas e os médicos) que seja direcionada ao médico doctor_id.
* Antes de tentar ler a admissão, o processo deve
* verificar se data->terminate tem valor 1.
* Em caso afirmativo, retorna imediatamente da função.
*/
void doctor_receive_admission(struct admission* ad, int doctor_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    if (*(data->terminate) == 0) {
        consume_begin(sems->receptionist_doctor);
        read_receptionist_doctor_buffer(comm->receptionist_doctor, doctor_id, data->buffers_size, ad);
        
        if (ad->id == -1) {
            //se o id da admissao for -1 volta com os valores originais dos semaforos empty e full
            //deixa para que o proximo consiga utilizar aquela admissao
            sem_wait(sems->receptionist_doctor->empty);
            sem_post(sems->receptionist_doctor->full);
        }
        
        consume_end(sems->receptionist_doctor);
    }
}

/* Função que processa uma admissão, alterando o seu campo receiving_doctor para o id
* passado como argumento, alterando o estado da mesma para 'A' e 
* incrementando o contador de consultas no data_container ou para 'N'. 
* Atualiza também a admissão na estrutura data.
*/
void doctor_process_admission(struct admission* ad, int doctor_id, struct data_container* data, struct semaphores* sems){
    store_doctor_received_time(ad); 
    ad -> receiving_doctor = doctor_id;
    int cont = 0;
    
    for(int i = 0; i < data -> n_doctors; i++) {
        cont += data -> doctor_stats[i];
    }

    semaphore_lock(sems->doctor_stats_mutex);
    semaphore_lock(sems->results_mutex);
    if(cont < data -> max_ads) {
        ad -> status = 'A';
        (data -> doctor_stats[doctor_id])++;
        data -> results[ad -> id] = *ad;
    } else {
        ad -> status = 'N';
    }
    semaphore_unlock(sems->results_mutex);
    semaphore_unlock(sems->doctor_stats_mutex);
}