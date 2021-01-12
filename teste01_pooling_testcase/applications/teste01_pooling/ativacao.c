#include <api.h>
#include <stdlib.h>

const int IDENTIFICADOR = 1 ;
const int NUM_ATIVACOES = 9 ;

void main() {

	Message msg;	
	
	msg.length = NUM_ATIVACOES + 2;  // number of activations, plus an Identifier and an extra position.
	msg.msg[0] = IDENTIFICADOR;  // an Identifier
	
	for (int msg_number = 0; msg_number < NUM_ATIVACOES; msg_number++) {

		msg.msg[msg_number + 1] = IDENTIFICADOR * 10 + msg_number; // populating the msg array  TODO: fake values, here!

	}	

	Send(&msg, pooling);

	exit();

}
