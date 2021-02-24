// Max Pooling

#include <api.h>
#include <stdlib.h>
#include "./srconv.h"

void srpool(Message *msg) {

	Message msgFromAtiv = *msg;  // TODO: checar! 

	Echo("** Pooling: iniciando em...");
	Echo(itoa(GetTick()));

	int max = 0;

	for (int msg_index = 1; msg_index < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; msg_index++) {
		Echo(itoa(msgFromAtiv.msg[msg_index + 1]));  // TODO: investigar! Valores zerados.
		if (max < msgFromAtiv.msg[msg_index + 1]) max = msgFromAtiv.msg[msg_index + 1];
	}

	// echo the max value
	Echo("Resultado do Pooling:");
	Echo(itoa(max));
	Echo("** Pooling: encerrada em...");
	Echo(itoa(GetTick()));		

}

