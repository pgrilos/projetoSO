/*
*Grupo 011
*fc59835 Eduardo Marques
*fc59835 Ravi Abreu
*fc59870 Pedro Silva
*/

#include <string.h>
#include <unistd.h> 
#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "../include/memory.h"

void* create_shared_memory(char* name, int size) {
    int *ptr;
    int ret;

    char unique_name[256];
    sprintf(unique_name, "%s_%d", name, getuid());

    int fd = shm_open(unique_name, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);

    if(fd == -1) {
        perror("shm");
        exit(1);
    }

    ret = ftruncate(fd, size);
    if(ret == -1) {
        perror("shm");
        exit(2);
    }

    ptr = mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if(ptr == MAP_FAILED) {
        perror("ptr_shm");
        exit(3);
    }
    memset(ptr, 0, size);

    return ptr;
}


void* allocate_dynamic_memory(int size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        perror("malloc");
        exit(1);
    }
    memset(ptr, 0, size);
    return ptr;
}

void destroy_shared_memory(char* name, void* ptr, int size) {
    int ret;

    char unique_name[256];
    sprintf(unique_name, "%s_%d", name, getuid());


    ret = munmap(ptr, size);
    if(ret == -1) {
        perror("munmap");
        exit(7);
    }

    ret = shm_unlink(unique_name);
    if (ret == -1){
        perror("unlink");
        exit(8);
    }
}

void deallocate_dynamic_memory(void* ptr) {
    free(ptr);
}



void write_main_patient_buffer(struct circular_buffer* buffer, int buffer_size, struct admission* ad) {

    int next_position = ((buffer->ptrs->in) + 1) % buffer_size;
    
    if(next_position != (buffer->ptrs->out)) {  //verifica se o buffer está cheio
        int position = buffer->ptrs->in;  
        buffer->buffer[position] = *ad;
        buffer->ptrs->in = next_position;
    }
}


void write_patient_receptionist_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct admission* ad) {
    for (int i = 0; i < buffer_size; ++i) {
        if (buffer->ptrs[i] == 0) {   //verificar se tem uma posição livre
            buffer->buffer[i] = *ad;
            buffer->ptrs[i] = 1; //atualiza ptrs para mostrar que está ocupada
            return;
        }
    }
}


void write_receptionist_doctor_buffer(struct circular_buffer* buffer, int buffer_size, struct admission* ad) {
    
    int next_position = ((buffer->ptrs->in) + 1) % buffer_size;

    if(next_position != (buffer->ptrs->out)){   //verifica se o buffer está cheio
        int position = buffer->ptrs->in;
        buffer->buffer[position] = *ad;

        buffer->ptrs->in = next_position;
    }

}

void read_main_patient_buffer(struct circular_buffer* buffer, int patient_id, int buffer_size, struct admission* ad) {

    int position_in = buffer->ptrs->in;
    int position_out = buffer->ptrs->out;
    int front_patient = buffer->buffer[buffer->ptrs->out].requesting_patient;

    if (position_in != position_out && front_patient == patient_id) {
        // A admissão na frente é do paciente
        *ad = buffer->buffer[position_out];
        // Atualiza o ponteiro de início para apontar para a próxima admissão no buffer
        buffer->ptrs->out = (position_out + 1) % buffer_size;
    } else {
        ad->id = -1;
    }
}

void read_patient_receptionist_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct admission* ad) {
    // Verifica se o buffer está vazio
    int i;
    for (i = 0; i < buffer_size; i++) {
        if (buffer->ptrs[i] == 1) {
            // Encontrou uma admissão 
            *ad = buffer->buffer[i];  
            // Marca a posição como livre
            buffer->ptrs[i] = 0;
            return;
        }
    }
    // Se não houver nenhuma admissão disponível
    ad->id = -1;
}


void read_receptionist_doctor_buffer(struct circular_buffer* buffer, int doctor_id, int buffer_size, struct admission* ad) {

    int position_in = buffer->ptrs->in;
    int position_out = buffer->ptrs->out;
    int front_doctor = buffer->buffer[buffer->ptrs->out].requested_doctor;
   
    if (position_in != position_out && front_doctor == doctor_id) {
        // A admissão na frente do buffer é direcionada para o médico especificado
        // Copia-a para ad
        *ad = buffer->buffer[position_out];
        // Atualiza o ponteiro de início para apontar para a próxima admissão no buffer
        buffer->ptrs->out = (position_out + 1) % buffer_size;
    } else {
        // A admissão na frente do buffer não é direcionada para o médico especificado
        ad->id = -1;
    }
}



