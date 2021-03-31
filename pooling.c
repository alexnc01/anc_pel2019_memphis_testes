// Max Pooling

#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = #identificador# ;
const int DIM_SQUARE_KERNEL = #dim_square_kernel# ;
const int DIM_SQUARE_IMAGE = #dim_square_image#; 

Message msg;

int numExpectedMessages = 0;

void main() {

	numExpectedMessages = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) * (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1);

	int max = 0;

	while (numExpectedMessages > 0) {

		Echo("** Pooling: aguardando mensagem em...");
		Echo(itoa(GetTick()));

		Receive(&msg, ativ_#identificador#);

		Echo("** Pooling: mensagem recebida em...");
		Echo(itoa(GetTick()));

		numExpectedMessages--;

		for (int msg_index = 1; msg_index < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; msg_index++) {
			if (max < msg.msg[msg_index + 1]) max = msg.msg[msg_index + 1];
		}

		// echo the max value
		Echo("... Resultado do Pooling:");
		Echo(itoa(max));
		Echo("** Pooling: encerrada em...");
		Echo(itoa(GetTick()));	
	}


	exit();

}
