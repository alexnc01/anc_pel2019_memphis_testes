// Max Pooling

#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = 1 ;
const int DIM_SQUARE_KERNEL = 3 ;
const int DIM_SQUARE_IMAGE = 100; 

Message msg;

int numExpectedMessages = 0;

void main() {

	numExpectedMessages = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) * (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1);

	int max = 0;

	while (numExpectedMessages > 0) {

		Echo("pool_1, MSG_AGUARDANDO,");
		Echo(itoa(GetTick()));

		Receive(&msg, ativ_1);

		Echo("pool_1, MSG_RECEBIDA,");
		Echo(itoa(GetTick()));

		numExpectedMessages--;

		for (int msg_index = 1; msg_index < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; msg_index++) {
			if (max < msg.msg[msg_index + 1]) max = msg.msg[msg_index + 1];
		}

		// echo the max value
		Echo("pool_1, RESULTADO,");
		Echo(itoa(max));
		Echo("pool_1, FIM_ITERACAO,");
		Echo(itoa(GetTick()));	
	}


	exit();

}
