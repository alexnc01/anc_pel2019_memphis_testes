#include <api.h>
#include <stdlib.h>
#include "./srconv.h"

unsigned int value = 0;

int aSimpleReLu(unsigned int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

Message * srativ(Message *msg) {

	Message msgInConv = *msg;
	Message msgOutPooling;
	Message *msgOut = &msgOutPooling;

	Echo("** Ativacao: iniciando em...");
	Echo(itoa(GetTick()));
	
	msgInConv.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 1;  // number of activations, plus an Identifier.
	msgInConv.msg[0] = IDENTIFIER;  // an Identifier

	msgOutPooling.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 1;  // number of activations, plus an Identifier.
	msgOutPooling.msg[0] = IDENTIFIER;  // an Identifier
	
    for (int msg_index = 1; msg_index <= DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; msg_index++) {

        msgOutPooling.msg[msg_index] = aSimpleReLu(msgInConv.msg[msg_index]);

    }	

	Echo("** Ativacao: encerrada em...");
	Echo(itoa(GetTick()));

	return msgOut;

}

