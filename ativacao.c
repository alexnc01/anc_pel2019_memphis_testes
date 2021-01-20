#include <api.h>
#include <stdlib.h>

const int IDENTIFICADOR = #num# ;
const int NUM_ATIVACOES = 9 ;

void main() {

	Message msg;	
	
	msg.length = NUM_ATIVACOES + 1;  // number of activations, plus an Identifier.
	msg.msg[0] = IDENTIFICADOR;  // an Identifier
	
	for (int msg_number = 0; msg_number < NUM_ATIVACOES; msg_number++) {

		msg.msg[msg_number + 1] = IDENTIFICADOR * 10 + msg_number; // populating the msg array  TODO: fake values, here!

	}	

	Send(&msg, pooling_#num#);

	exit();

}
