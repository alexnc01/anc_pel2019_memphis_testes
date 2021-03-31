#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = #identificador# ;
const int DIM_SQUARE_KERNEL = #dim_square_kernel# ;
const int DIM_SQUARE_IMAGE = #dim_square_image#;  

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

		Echo("ativ_#identificador#, MSG_AGUARDANDO,");
		Echo(itoa(GetTick()));

		Receive(&msgInConv, conv_#identificador#);

		Echo("ativ_#identificador#, MSG_RECEBIDA,");
		Echo(itoa(GetTick()));


		numExpectedMessages--;

		for (int msg_index = 1; msg_index <= DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; msg_index++) {

			msgOutPooling.msg[msg_index] = aSimpleReLu(msgInConv.msg[msg_index]);

		}	

		Echo("ativ_#identificador#, MSG_ENVIANDO,");
		Echo(itoa(GetTick()));

		Send(&msgOutPooling, pool_#identificador#);

		Echo("ativ_#identificador#, MSG_ENVIADA,");
		Echo(itoa(GetTick()));

	}

	exit();

}
