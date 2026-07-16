/*
*Grupo 011
*fc59835 Eduardo Marques
*fc59835 Ravi Abreu
*fc59870 Pedro Silva
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "../include/main.h"
#include "../include/configuration.h"
#include "../include/main-private.h"
#include "../include/process.h"
#include "../include/log.h"
#include "../include/hospsignal.h"
#include "../include/hosptime.h"
#include "../include/stats.h"
#include "../include/memory.h"
#include "../include/synchronization.h"




struct data_container* data;
struct communication* comm;
struct semaphores* sems;

FILE *flog;

void main_args(int argc, char* argv[], struct data_container* data){

    if(argc == 2){
        get_args(argv[1], data);
		flog = open_log_file(data); //abre ficheiro log
        

		set_time_alarm(data->alarm_time); // temporização para o alarme
        capture_signal();

    }else{
        printf("[Main] Uso: ./hOSpital ficheiro\n");
        printf("[Main] Exemplo: ./bin/hOSpital config.txt\n");
        exit(1); 
    }
}

/* Função que reserva a memória dinâmica necessária para a execução
* do hOSpital, nomeadamente para os arrays *_pids e *_stats da estrutura 
* data_container. Para tal, pode ser usada a função allocate_dynamic_memory.
*/
void allocate_dynamic_memory_buffers(struct data_container* data){
    data -> patient_pids = allocate_dynamic_memory(data -> n_patients * sizeof (int));
    data -> receptionist_pids = allocate_dynamic_memory(data -> n_receptionists * sizeof(int));
    data -> doctor_pids = allocate_dynamic_memory (data -> n_doctors * sizeof(int));
}

/* Função que reserva a memória partilhada necessária para a execução do
* hOSpital. É necessário reservar memória partilhada para todos os buffers da
* estrutura communication, incluindo os buffers em si e respetivos
* pointers, assim como para o array data->results e variável data->terminate.
* Para tal, pode ser usada a função create_shared_memory.
*/
void create_shared_memory_buffers(struct data_container* data, struct communication* comm){
    comm -> main_patient -> ptrs = create_shared_memory(STR_SHM_MAIN_PATIENT_PTR, (data -> buffers_size) * sizeof(struct pointers));
    comm -> patient_receptionist -> ptrs = create_shared_memory(STR_SHM_PATIENT_RECEPT_PTR, (data -> buffers_size) * sizeof (int));
    comm -> receptionist_doctor -> ptrs = create_shared_memory(STR_SHM_RECEPT_DOCTOR_PTR, (data-> buffers_size) * sizeof(struct pointers));
    
    comm -> main_patient -> buffer = create_shared_memory(STR_SHM_MAIN_PATIENT_BUFFER, (data -> buffers_size) * sizeof(struct admission));
    comm -> patient_receptionist -> buffer= create_shared_memory(STR_SHM_PATIENT_RECEPT_BUFFER, (data -> buffers_size) * sizeof(struct admission));
    comm -> receptionist_doctor -> buffer = create_shared_memory(STR_SHM_RECEPT_DOCTOR_BUFFER, (data -> buffers_size) * sizeof(struct admission));

    data -> patient_stats = create_shared_memory(STR_SHM_PATIENT_STATS, data -> n_patients * sizeof(int));
    data -> receptionist_stats = create_shared_memory(STR_SHM_RECEPT_STATS, data -> n_receptionists * sizeof(int));
    data -> doctor_stats = create_shared_memory(STR_SHM_DOCTOR_STATS, data -> n_doctors * sizeof(int));
    data -> results = create_shared_memory(STR_SHM_RESULTS, data -> max_ads * sizeof(struct admission));
    data -> terminate = create_shared_memory(STR_SHM_TERMINATE, sizeof(int));
}

/* Função que inicia os processos dos pacientes, rececionistas e
* médicos. Para tal, pode usar as funções launch_*,
* guardando os pids resultantes nos arrays respetivos
* da estrutura data.
*/
void launch_processes(struct data_container* data, struct communication* comm, struct semaphores* sems){
    for(int i = 0; i < data -> n_patients; i++) {
        data -> patient_pids[i] = launch_patient(i, data, comm, sems);
    }

    for(int i = 0; i < data -> n_receptionists; i++){
        data -> receptionist_pids[i] = launch_receptionist(i, data, comm, sems);
    }
    
    for(int i = 0; i < data -> n_doctors; i++){
        data -> doctor_pids[i] = launch_doctor(i, data, comm, sems);
    }
}

/* Função que faz a interação do utilizador, podendo receber 4 comandos:
* ad paciente médico - cria uma nova admissão, através da função create_request
* info - verifica o estado de uma admissão através da função read_info
* help - imprime informação sobre os comandos disponiveis
* end - termina o execução do hOSpital através da função stop_execution
*/
void user_interaction(struct data_container* data, struct communication* comm, struct semaphores* sems) {
    print_Menu();
      
    char action[20];
    int counter = 0;
    while(*(data -> terminate) == 0) {
        printf("[Main] Introduzir ação: ");
        scanf("%s", action);

        if(strcmp(action, "ad") == 0) {
            create_request(&counter, data, comm, sems);
        }else if(strcmp(action, "info") == 0) {
            read_info(data, sems);
        } else if(strcmp(action, "help") == 0) {

            write_log_operation(flog, "help", "");

            print_Menu();
        } else if(strcmp(action, "status") == 0){

            write_log_operation(flog, "status", "");

            print_status(data, sems);
        } else if(strcmp(action, "end") == 0) {

            write_log_operation(flog, "end", "");
            close_log_file(flog);

            end_execution(data, comm, sems);
            break;
        } else {
            printf("[Main] Ação não reconhecida, insira 'help' para assistência.\n \n");
        }
        sleep(1);
    }
}

void print_Menu (){
    printf("[Main] Ações disponíveis:\n");
    printf("[Main]	ad paciente empresa - criar uma nova admissão.\n");
    printf("[Main]	info id - consultar o estado de uma admissão.\n");
    printf("[Main]	help - imprime informação sobre as ações disponíveis.\n");   
    printf("[Main]  status - apresenta o estado atual das variáveis\n");
    printf("[Main]	end - termina a execução do hOSpital.\n \n");
}

/* Cria uma nova admissão identificada pelo valor atual de ad_counter e com os 
* dados introduzidos pelo utilizador na linha de comandos, escrevendo a mesma 
* no buffer de memória partilhada entre a main e os pacientes. Imprime o id da 
* admissão e incrementa o contador de admissões ad_counter.
*/
void create_request(int* ad_counter, struct data_container* data, struct communication* comm, struct semaphores* sems){
    int pat;
    int doc;
    struct admission ad;      
    scanf("%d",&pat);
    scanf("%d",&doc);
    
    //registar no ficheiro log
    char str_args[5];
    sprintf(str_args, "%d %d", pat , doc);
    write_log_operation(flog,"ad", str_args);


    if(*ad_counter >= data->max_ads) {
        printf("[Main] O número máximo de admissões foi alcançado!\n \n");
        return;
    }
    store_admission_created_time(&ad);
    ad.id = *ad_counter;
    ad.requesting_patient = pat;
    ad.requested_doctor = doc;
    ad.receiving_doctor = -1;
    ad.receiving_patient = -1,
    ad.status = 'M';

    semaphore_lock(sems->results_mutex);
    data -> results[*ad_counter] = ad;
    semaphore_unlock(sems->results_mutex);

    produce_begin(sems->main_patient);
    write_main_patient_buffer(comm->main_patient, data->buffers_size, &ad);
    produce_end(sems->main_patient);

    printf("[Main] A criar a admissão %d para o paciente %d destinada ao médico %d!\n", ad.id, ad.requesting_patient, ad.requested_doctor);
    printf("[Main] A admissão %d foi criada!\n", ad.id);
    (*ad_counter)++;        
}

/* Função que lê um id de admissão do utilizador e verifica se a mesma é valida.
* Em caso afirmativo imprime a informação da mesma, nomeadamente o seu estado, o 
* id do paciente que fez o pedido, o id do médico requisitado, e os ids do paciente,
* rececionista, e médico que a receberam e processaram.
*/
void read_info(struct data_container* data, struct semaphores* sems){
    int id_admissao;
    scanf("%d", &id_admissao);
                                        
    //registar no ficheiro log
    char str_args[5];
    sprintf(str_args, "%d", id_admissao);
    write_log_operation(flog, "info", str_args);


    semaphore_lock(sems->results_mutex);
    struct admission info_admissao = data -> results[id_admissao];
    semaphore_unlock(sems->results_mutex);
    
    if(id_admissao >= 0 && id_admissao < data -> max_ads && info_admissao.status != '\0' ) {
        printf("[Main] A admissão %d com estado %c requisitada pelo paciente %d ao médico %d, foi ",  id_admissao, info_admissao.status, info_admissao.requesting_patient, info_admissao.requested_doctor);
        if (info_admissao.status == 'M') {
            printf("enviada ao paciente!\n \n");
        }
        else if(info_admissao.status == 'P'){
            printf("recebida pelo paciente %d! \n \n", info_admissao.receiving_patient);
        }
        else if(info_admissao.status == 'R'){
            printf("recebida pelo paciente %d e admitida pelo rececionista %d! \n \n", info_admissao.receiving_patient, info_admissao.receiving_receptionist);
        }
        else if(info_admissao.status == 'A'){
            printf("recebida pelo paciente %d , admitida pelo rececionista %d e concluída pelo médico %d! \n \n", info_admissao.receiving_patient, info_admissao.receiving_receptionist, info_admissao.receiving_doctor);
        }
        else {
            printf("desmarcada, uma nova consulta tem de ser agendada! \n \n");
        }

    }
    else{
        if(id_admissao < 0){
            printf("[Main] O id de admissão %d fornecido é inválido!\n \n", id_admissao);
        }
        else if(id_admissao < data -> max_ads){
            printf("[Main] A admissão %d ainda não existe!\n \n", id_admissao);
        }else {
            printf("[Main] A admissão %d possui um id maior ou igual ao máximo de atendimentos previstos para execução (%d)!\n \n", id_admissao, data->max_ads);
        }
    }

}

void print_array(int array[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", array[i]);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void print_results(struct data_container* data, int max_ads) {
    printf("[");
    for (int i = 0; i < max_ads; i++) {
        printf("%d", data -> results[i].id);
        if (i < max_ads - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

/* Função que imprime o estado do data_container, nomeadamente todos os seus campos.
* No caso dos arrays, deve-se imprimir no formato [0, 1, 2, ..., N], onde N é o último elemento do array.
*/
void print_status(struct data_container* data, struct semaphores* sems) {
    printf("[Main] max_ads: %d\n", data -> max_ads);
    printf("[Main] buffers_size: %d\n", data -> buffers_size);
    printf("[Main] n_patients: %d\n", data -> n_patients);
    printf("[Main] n_receptionists: %d\n", data -> n_receptionists);
    printf("[Main] n_doctors: %d\n", data -> n_doctors);
    printf("[Main] patient_pids: ");
    print_array(data -> patient_pids, data -> n_patients);
    printf("[Main] receptonist_pids: ");
    print_array(data -> receptionist_pids, data -> n_receptionists);
    printf("[Main] doctor_pids: ");
    print_array(data -> doctor_pids, data -> n_doctors);

    semaphore_lock(sems->patient_stats_mutex);
    printf("[Main] patient_stats: ");
    print_array(data -> patient_stats, data -> n_patients);
    semaphore_unlock(sems->patient_stats_mutex);

    semaphore_lock(sems->receptionist_stats_mutex);
    printf("[Main] receptionist_stats: ");
    print_array(data -> receptionist_stats, data -> n_receptionists);
    semaphore_unlock(sems->receptionist_stats_mutex);

    semaphore_lock(sems->doctor_stats_mutex);
    printf("[Main] doctor_stats: ");
    print_array(data -> doctor_stats, data -> n_doctors);
    semaphore_unlock(sems->doctor_stats_mutex);

    semaphore_lock(sems->results_mutex);
    printf("[Main] results: ");
    print_results(data, data -> max_ads);
    semaphore_unlock(sems->results_mutex);

    semaphore_lock(sems->terminate_mutex);
    printf("[Main] terminate: %d\n \n", *(data -> terminate));
    semaphore_unlock(sems->terminate_mutex);
}

/* Função que termina a execução do programa hOSpital. Deve começar por 
* afetar a flag data->terminate com o valor 1. De seguida, e por esta
* ordem, deve esperar que os processos filho terminem, deve escrever as
* estatisticas finais do programa, e por fim libertar
* as zonas de memória partilhada e dinâmica previamente 
* reservadas. Para tal, pode usar as outras funções auxiliares do main.h.
*/
void end_execution(struct data_container* data, struct communication* comm, struct semaphores* sems){
    *(data->terminate) = 1;
    wakeup_processes(data, sems);
    wait_processes(data);
    write_statistics(data);
    destroy_semaphores(sems);
    destroy_memory_buffers(data,comm);
}

/* Função que espera que todos os processos previamente iniciados terminem,
* incluindo pacientes, rececionistas e médicos. Para tal, pode usar a função 
* wait_process do process.h.
*/
void wait_processes(struct data_container* data) {
    for(int i = 0; i < data -> n_patients; i++) {
        data -> patient_stats[i] = wait_process(data->patient_pids[i]);
        if(data -> patient_stats[i] == -1) {
            perror("Error on patient process");
            exit(1);
        }
    }

    for(int i = 0; i < data -> n_receptionists; i++) {
        data -> receptionist_stats[i] = wait_process(data -> receptionist_pids[i]);
        if(data -> receptionist_stats[i] == -1) {
            perror("Error on receptionist process");
            exit(1);
        }
    }

    for(int i = 0; i < data -> n_doctors; i++) {
        data -> doctor_stats[i] = wait_process(data -> doctor_pids[i]);
        if(data -> doctor_stats[i] == -1) {
            perror("Error on doctor process");
            exit(1);
        }
    }
}

/* Função que imprime as estatisticas finais do hOSpital, nomeadamente quantas
* admissões foram solicitadas por cada paciente, realizadas por cada rececionista
* e atendidas por cada médico.
*/
void write_statistics(struct data_container* data){
    printf("\n[Main] A encerrar a execução do hOSpital! As estatísticas da execução são:\n");
    for(int i = 0; i < data -> n_patients; i++) {
        printf("[Main] O paciente %d requeriu %d admissões!\n", i, data -> patient_stats[i]);
    }
    for(int i = 0; i < data -> n_receptionists; i++) {
        printf("[Main] O rececionista %d realizou %d admissões!\n", i, data -> receptionist_stats[i]);
    }
    for(int i = 0; i < data -> n_doctors; i++) {
        printf("[Main] O médico %d atendeu a %d admissões!\n", i, data -> doctor_stats[i]);
    }
    write_stats(data);
}

/* Função que liberta todos os buffers de memória dinâmica e partilhada previamente
* reservados na estrutura data.
*/
void destroy_memory_buffers(struct data_container* data, struct communication* comm) {
    deallocate_dynamic_memory(data -> patient_pids);
    deallocate_dynamic_memory(data -> receptionist_pids);
    deallocate_dynamic_memory(data -> doctor_pids);
    
    destroy_shared_memory(STR_SHM_MAIN_PATIENT_PTR, comm -> main_patient -> ptrs,  data -> buffers_size * sizeof(struct pointers));
    destroy_shared_memory(STR_SHM_MAIN_PATIENT_BUFFER, comm -> main_patient -> buffer, data -> buffers_size * sizeof(struct admission));
    destroy_shared_memory(STR_SHM_PATIENT_RECEPT_PTR, comm -> patient_receptionist -> ptrs, data -> buffers_size * sizeof(int));
    destroy_shared_memory(STR_SHM_PATIENT_RECEPT_BUFFER, comm -> patient_receptionist -> buffer, data -> buffers_size * sizeof(struct admission));
    destroy_shared_memory(STR_SHM_RECEPT_DOCTOR_PTR, comm -> receptionist_doctor -> ptrs, data -> buffers_size * sizeof(struct pointers));
    destroy_shared_memory(STR_SHM_RECEPT_DOCTOR_BUFFER, comm -> receptionist_doctor -> buffer, data -> buffers_size * sizeof(struct admission));
    destroy_shared_memory(STR_SHM_PATIENT_STATS, data -> patient_stats, data -> n_patients * sizeof(int));
    destroy_shared_memory(STR_SHM_RECEPT_STATS, data -> receptionist_stats, data -> n_receptionists * sizeof(int));
    destroy_shared_memory(STR_SHM_DOCTOR_STATS, data -> doctor_stats, data -> n_doctors * sizeof(int));
    destroy_shared_memory(STR_SHM_RESULTS, data -> results, data -> buffers_size * sizeof(struct admission));
    destroy_shared_memory(STR_SHM_TERMINATE, data -> terminate, sizeof(int));
}

/* Função que inicializa os semáforos da estrutura semaphores. Semáforos
* *_full devem ser inicializados com valor 0, semáforos *_empty com valor
* igual ao tamanho dos buffers de memória partilhada, e os *_mutex com
* valor igual a 1. Para tal pode ser usada a função semaphore_create.*/
void create_semaphores(struct data_container* data, struct semaphores* sems){
    sems -> main_patient -> full = semaphore_create(STR_SEM_MAIN_PATIENT_FULL, 0);
    sems -> main_patient -> empty = semaphore_create(STR_SEM_MAIN_PATIENT_EMPTY, data -> buffers_size);
    sems -> main_patient -> mutex = semaphore_create(STR_SEM_MAIN_PATIENT_MUTEX, 1);

    sems -> patient_receptionist -> full = semaphore_create(STR_SEM_PATIENT_RECEPT_FULL, 0);
    sems -> patient_receptionist -> empty = semaphore_create(STR_SEM_PATIENT_RECEPT_EMPTY, data -> buffers_size);
    sems -> patient_receptionist -> mutex = semaphore_create(STR_SEM_PATIENT_RECEPT_MUTEX, 1);

    sems -> receptionist_doctor -> full = semaphore_create(STR_SEM_RECEPT_DOCTOR_FULL, 0);
    sems -> receptionist_doctor -> empty = semaphore_create(STR_SEM_RECEPT_DOCTOR_EMPTY, data -> buffers_size);
    sems -> receptionist_doctor -> mutex = semaphore_create(STR_SEM_RECEPT_DOCTOR_MUTEX, 1);

    sems -> patient_stats_mutex = semaphore_create(STR_SEM_PATIENT_STATS_MUTEX, 1);
    sems -> receptionist_stats_mutex = semaphore_create(STR_SEM_RECEPT_STATS_MUTEX, 1);
    sems -> doctor_stats_mutex = semaphore_create(STR_SEM_DOCTOR_STATS_MUTEX, 1);

    sems -> results_mutex = semaphore_create(STR_SEM_RESULTS_MUTEX, 1);

    sems -> terminate_mutex = semaphore_create(STR_SEM_TERMINATE_MUTEX, 1);
}

/* Função que acorda todos os processos adormecidos em semáforos, para que
* estes percebam que foi dada ordem de terminação do programa. Para tal,
* pode ser usada a função produce_end sobre todos os conjuntos de semáforos
* onde possam estar processos adormecidos e um número de vezes igual ao
* máximo de processos que possam lá estar.*/
void wakeup_processes(struct data_container* data, struct semaphores* sems){
    for(int i = 0; i < data -> n_patients; i++) {
        produce_end(sems -> main_patient);
    }

    for(int i = 0; i < data -> n_receptionists; i++) {
        produce_end(sems -> patient_receptionist);
    }

    for(int i = 0; i < data -> n_doctors; i++) {
        produce_end(sems -> receptionist_doctor);
    }
}

/* Função que liberta todos os semáforos da estrutura semaphores. */
void destroy_semaphores(struct semaphores* sems){
    semaphore_destroy(STR_SEM_MAIN_PATIENT_FULL, sems -> main_patient -> full);
    semaphore_destroy(STR_SEM_MAIN_PATIENT_EMPTY, sems -> main_patient -> empty);
    semaphore_destroy(STR_SEM_MAIN_PATIENT_MUTEX, sems -> main_patient -> mutex);

    semaphore_destroy(STR_SEM_PATIENT_RECEPT_FULL, sems -> patient_receptionist -> full);
    semaphore_destroy(STR_SEM_PATIENT_RECEPT_EMPTY, sems -> patient_receptionist -> empty);
    semaphore_destroy(STR_SEM_PATIENT_RECEPT_MUTEX, sems -> patient_receptionist -> mutex);

    semaphore_destroy(STR_SEM_RECEPT_DOCTOR_FULL, sems -> receptionist_doctor -> full);
    semaphore_destroy(STR_SEM_RECEPT_DOCTOR_EMPTY, sems -> receptionist_doctor -> empty);
    semaphore_destroy(STR_SEM_RECEPT_DOCTOR_MUTEX, sems -> receptionist_doctor -> mutex);

    semaphore_destroy(STR_SEM_PATIENT_STATS_MUTEX, sems -> patient_stats_mutex);
    semaphore_destroy(STR_SEM_RECEPT_STATS_MUTEX, sems -> receptionist_stats_mutex);
    semaphore_destroy(STR_SEM_DOCTOR_STATS_MUTEX, sems -> doctor_stats_mutex);
    semaphore_destroy(STR_SEM_RESULTS_MUTEX, sems -> results_mutex);
    semaphore_destroy(STR_SEM_TERMINATE_MUTEX, sems -> terminate_mutex);
}

int main(int argc, char *argv[]) {
    //init data structures
data = allocate_dynamic_memory(sizeof(struct data_container));
comm = allocate_dynamic_memory(sizeof(struct communication));
comm->main_patient = allocate_dynamic_memory(sizeof(struct circular_buffer));
comm->patient_receptionist = allocate_dynamic_memory(sizeof(struct
rnd_access_buffer));
comm->receptionist_doctor = allocate_dynamic_memory(sizeof(struct circular_buffer));
// init semaphore data structure
sems = allocate_dynamic_memory(sizeof(struct semaphores));
sems->main_patient = allocate_dynamic_memory(sizeof(struct prodcons));
sems-> patient_receptionist = allocate_dynamic_memory(sizeof(struct prodcons));
sems-> receptionist_doctor = allocate_dynamic_memory(sizeof(struct prodcons));
//execute main code
main_args(argc, argv, data);
allocate_dynamic_memory_buffers(data);
create_shared_memory_buffers(data, comm);
create_semaphores(data, sems);
launch_processes(data, comm, sems);
user_interaction(data, comm, sems);
//release memory before terminating
deallocate_dynamic_memory(data);
deallocate_dynamic_memory(comm->main_patient);
deallocate_dynamic_memory(comm->patient_receptionist);
deallocate_dynamic_memory(comm->receptionist_doctor);
deallocate_dynamic_memory(comm);
deallocate_dynamic_memory(sems->main_patient);
deallocate_dynamic_memory(sems-> patient_receptionist);
deallocate_dynamic_memory(sems-> receptionist_doctor);
deallocate_dynamic_memory(sems);
}