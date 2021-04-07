#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = #identificador# ;
const int DIM_SQUARE_KERNEL = #dim_square_kernel# ;
const int DIM_SQUARE_IMAGE = #dim_square_image#;  

unsigned int value_from_activation = 0;

int numExpectedMessages = 0;

Message msgInConv;            // will receive the message from conv task
Message msgOutAtivPool;	      // will contain the activation + pooling result
Message msgOutAtivPoolSetup;  // will contain the setup information for the following buffer task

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

	msgOutAtivPool.length = 2;  // max pooling result, plus an Identifier.
	msgOutAtivPool.msg[0] = IDENTIFIER;  // an Identifier

    // building the setup message payload, 
    // containing this ativpool task ID, the image dimension and the kernel dimension
    msgOutAtivPoolSetup.length = 3;
    msgOutAtivPoolSetup.msg[0] = IDENTIFIER;
    msgOutAtivPoolSetup.msg[1] = DIM_SQUARE_IMAGE;
    msgOutAtivPoolSetup.msg[2] = DIM_SQUARE_KERNEL;


    // sending the setup information to the buffer task
    Echo("atpl_#identificador#, MSG_SETUP_SENDING,");
    Echo(itoa(GetTick()));

    // Send(&msgOutAtivPoolSetup, buff_#identificador#);
    Echo("Work-In-Progress");  // TODO: remover; desenvolvimento apenas (aguardando buffer)

    Echo("atpl_#identificador#, MSG_SETUP_SENT,");
    Echo(itoa(GetTick()));


    // processing the information stream sent by the kernel...
	while (numExpectedMessages > 0) {

		Echo("atpl_#identificador#, MSG_WAITING,");
		Echo(itoa(GetTick()));

		Receive(&msgInConv, conv_#identificador#);

		Echo("atpl_#identificador#, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

        // decreases the expected messages counter
		numExpectedMessages--;

        // resets the max pooling value registry
        msgOutAtivPool.msg[1] = 0;

		for (int msg_index = 1; msg_index <= DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; msg_index++) {

            // calculates the activation value
            value_from_activation = aSimpleReLu(msgInConv.msg[msg_index]);

            // updates the max pooling value registry
            if (msgOutAtivPool.msg[1] < value_from_activation) msgOutAtivPool.msg[1] = value_from_activation;

		}	

		Echo("atpl_#identificador#, MSG_SENDING,");
		Echo(itoa(GetTick()));

		// Send(&msgOutAtivPool, buff_#identificador#);
        Echo("Work-In-Progress");  // TODO: remover; desenvolvimento apenas (aguardando buffer)

		Echo("atpl_#identificador#, MSG_SENT,");
		Echo(itoa(GetTick()));

	}

	exit();

}
