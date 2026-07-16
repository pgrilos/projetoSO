#include "../include/hosptime.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>


/*
* Função que guarda na estrutura admission a hora que a admissao foi criada.
*/
void store_admission_created_time(struct admission *ad){
    if( clock_gettime( CLOCK_REALTIME,&(ad->create_time)) == -1 ){
        perror( "clock gettime" );
        exit( EXIT_FAILURE );
    }
}

/*
* Função que guarda na estrutura admission a hora que o paciente recebeu a admissão.
*/
void store_patient_received_time(struct admission *ad){
    if( clock_gettime( CLOCK_REALTIME,&(ad->patient_time)) == -1 ){
        perror( "clock gettime" );
        exit( EXIT_FAILURE );
    }
}

/*
* Função que guarda na estrutura admission a hora que o rececionista recebeu a admissão.
*/
void store_receptionist_received_time(struct admission *ad){
    if( clock_gettime( CLOCK_REALTIME,&(ad->receptionist_time)) == -1 ){
        perror( "clock gettime" );
        exit( EXIT_FAILURE );
    }
}

/*
* Função que guarda na estrutura admission a hora que o médico recebeu a admissão.
*/
void store_doctor_received_time(struct admission *ad){
    if( clock_gettime( CLOCK_REALTIME,&(ad->doctor_time)) == -1 ){
        perror( "clock gettime" );
        exit( EXIT_FAILURE );
    }
}
