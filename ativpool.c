#include <api.h>
#include <stdlib.h>

const int IDENTIFIER_APP = #identifier_app# ;
const int IDENTIFIER_CONVLAYER = #identifier_convlayer#;
const int IDENTIFIER_CONVLAYER_FILTER = #identifier_convlayer_filter#;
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
	
	msgInConv.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8;  // number of activations, plus eight positions for addressing and control purposes.
    msgInConv.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgInConv.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgInConv.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier

	msgOutAtivPool.length = 10;  // max pooling result, plus eight positions for addressing and control purposes.
    msgOutAtivPool.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgOutAtivPool.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgOutAtivPool.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier

    // building the setup message payload, 
    // containing this ativpool task ID, the image dimension and the kernel dimension
    msgOutAtivPoolSetup.length = 11;  // setup information, plus eight positions for addressing and control purposes.
    msgOutAtivPoolSetup.msg[1] = DIM_SQUARE_IMAGE;
    msgOutAtivPoolSetup.msg[2] = DIM_SQUARE_KERNEL;

    msgOutAtivPoolSetup.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgOutAtivPoolSetup.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgOutAtivPoolSetup.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
    msgOutAtivPoolSetup.msg[8] = DIM_SQUARE_IMAGE;  // the (side) size of the input image
    msgOutAtivPoolSetup.msg[9] = DIM_SQUARE_KERNEL;  // the (side) size of the kernel


    // sending the setup information to the buffer task
    Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_SETUP_SENDING,");
    Echo(itoa(GetTick()));

    // Send(&msgOutAtivPoolSetup, buff_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#);
    Echo("Work-In-Progress");  // TODO: remover; desenvolvimento apenas (aguardando buffer)

    Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_SETUP_SENT,");
    Echo(itoa(GetTick()));


    // processing the information stream sent by the kernel...
	while (numExpectedMessages > 0) {

		Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_WAITING,");
		Echo(itoa(GetTick()));

		Receive(&msgInConv, kern_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#);

		Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

        // decreases the expected messages counter
		numExpectedMessages--;

        // resets the max pooling value registry
        msgOutAtivPool.msg[8] = 0;

		for (int msg_index = 8; msg_index <= DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8; msg_index++) {

            // calculates the activation value
            value_from_activation = aSimpleReLu(msgInConv.msg[msg_index]);

            // updates the max pooling value registry
            if (msgOutAtivPool.msg[1] < value_from_activation) msgOutAtivPool.msg[8] = value_from_activation;

		}	

		Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_SENDING,");
		Echo(itoa(GetTick()));

		// Send(&msgOutAtivPool, buff_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#);
        // Send(&msgOutAtivPool, bfic_1);  // TODO: remover; desenvolvimento apenas
        // Send(&msgOutAtivPool, 256);  // TODO: remover; desenvolvimento apenas
        Echo("Work-In-Progress");  // TODO: remover; desenvolvimento apenas (aguardando buffer)

		Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_SENT,");
		Echo(itoa(GetTick()));

	}

	exit();

}
