// Max Pooling

#include <api.h>
#include <stdlib.h>

const int IDENTIFICADOR = 3 ;
const int NUM_ATIVACOES = 9 ;

void main() {

	Message msg;
	
	// TODO: melhorar isso! :-b

	int max = 0;

    Receive(&msg, ativacao_3);
	
	for (int msg_number = 0; msg_number < NUM_ATIVACOES; msg_number++) {
		if (max < msg.msg[msg_number + 1]) max = msg.msg[msg_number + 1];
    }

	// echo the max value
	Echo("Max Pooling 3, valor:");
	Echo(itoa(max));

	exit();

}
