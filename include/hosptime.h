
#ifndef HOSPTIME_H_GUARD
#define HOSPTIME_H_GUARD

#include "memory.h"


/**
* Função que guarda na estrutura admission a hora que a admissao foi criada.
*/
void store_admission_created_time(struct admission *ad);

/**
* Função que guarda na estrutura admission a hora que o paciente recebeu a admissão.
*/
void store_patient_received_time(struct admission *ad);

/**
* Função que guarda na estrutura admission a hora que o rececionista recebeu a admissão.
*/
void store_receptionist_received_time(struct admission *ad);

/**
* Função que guarda na estrutura admission a hora que o médico recebeu a admissão.
*/
void store_doctor_received_time(struct admission *ad);

#endif



