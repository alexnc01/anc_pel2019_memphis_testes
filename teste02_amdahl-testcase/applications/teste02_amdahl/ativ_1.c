#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = 1 ;
const int DIM_SQUARE_KERNEL = 3 ;
const int DIM_SQUARE_IMAGE = 100;  

unsigned int value = 0;
int numExpectedMessages = 0;

Message msgInConv;
Message msgOutPooling;	


int aSimpleReLu(unsigned int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

void main() {

	numExpectedMessages = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) * (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1);
	
	msgInConv.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 1;  // number of activations, plus an Identifier.
	msgInConv.msg[0] = IDENTIFIER;  // an Identifier

	msgOutPooling.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 1;  // number of activations, plus an Identifier.
	msgOutPooling.msg[0] = IDENTIFIER;  // an Identifier

	while (numExpectedMessages > 0) {

		Echo("** Ativacao: aguardando mensagem em...");
		Echo(itoa(GetTick()));

		Receive(&msgInConv, conv_1);

		Echo("** Ativacao: mensagem recebida e iniciando em...");
		Echo(itoa(GetTick()));

		numExpectedMessages--;

		for (int msg_index = 1; msg_index <= DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; msg_index++) {

			msgOutPooling.msg[msg_index] = aSimpleReLu(msgInConv.msg[msg_index]);

		}	

		Echo("** Ativacao: enviando mensagem em...");
		Echo(itoa(GetTick()));

		Send(&msgOutPooling, pool_1);

		Echo("** Ativacao: mensagem enviada e encerrando em...");
		Echo(itoa(GetTick()));

	}

	exit();

}
