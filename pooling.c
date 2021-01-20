// Max Pooling

#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = #identificador# ;
const int NUM_ACTIVATIONS = 9 ;

void main() {

	Message msg;
	
	// TODO: melhorar isso! :-b

	int max = 0;

    Receive(&msg, ativacao_#identificador#);
	
	for (int msg_index = 0; msg_index < NUM_ACTIVATIONS; msg_index++) {
		if (max < msg.msg[msg_index + 1]) max = msg.msg[msg_index + 1];
    }

	// echo the max value
	Echo("Max Pooling #num#, valor:");
	Echo(itoa(max));

	exit();

}
