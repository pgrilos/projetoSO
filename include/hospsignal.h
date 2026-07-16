#ifndef HOSPSIGNAL_H_GUARD
#define HOSPSIGNAL_H_GUARD

#include "main.h"
#include "memory.h"
#include "synchronization.h"

extern struct data_container *data;
extern struct communication *comm;
extern struct semaphores *sems;

/**
 * Termina a execução do programa ao receber o comando ctrl-C
*/
void ctrlC();

/**
 * Captura o sinal de fim do programa e chama liberta todos os recursos reservados
*/
void capture_signal();

/**
 * Imprime para o ecrã o estado atual de todas as admissões
*/
void print_informations();


/**
 * Define o alarme e chama a função que imprime as informações no fim do tempo definido no ficheiro
*/
void set_time_alarm(int alarm_signal_time);


#endif




