// Max Pooling

#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = 4 ;
const int DIM_SQUARE_KERNEL = 3 ;

Message msg;


int main() {
	
	// TODO: melhorar isso! :-b

	int max = 0;

    Receive(&msg, ativacao_4);
	
	for (int msg_index = 1; msg_index < DIM_SQUARE_KERNEL; msg_index++) {
		if (max < msg.msg[msg_index + 1]) max = msg.msg[msg_index + 1];
    }

	// echo the max value
	Echo("Max Pooling #num#, valor:");
	Echo(itoa(max));

	return 0;

}
