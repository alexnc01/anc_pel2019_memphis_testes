#include <api.h>
#include <stdlib.h>

#define IDENTIFIER_APP #identifier_app#
#define IDENTIFIER_CONVLAYER #identifier_convlayer#
#define IDENTIFIER_CONVLAYER_FILTER #identifier_convlayer_filter#
#define DIM_SQUARE_KERNEL #dim_square_kernel#
#define DIM_SQUARE_IMAGE #dim_square_image#


// these are the codes that will be put on msg[3] to inform buffer what sort of message it is.
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ITSDATA  = 1;

unsigned int value_from_activation = 0;

int numExpectedMessages = 0;

Message msgInConv;            // will receive the message from conv task
Message msgOutAtivPool;	      // will contain the activation + pooling result

int aSimpleReLu(unsigned int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

int main(void) {

    Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, SETTING_SAIL,");
    Echo(itoa(GetTick()));

	numExpectedMessages = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) * (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1);
	
	msgInConv.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8;  // number of activations, plus eight positions for addressing and control purposes.
    msgInConv.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgInConv.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgInConv.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier

	msgOutAtivPool.length = 10;  // max pooling result, plus eight positions for addressing and control purposes.
    msgOutAtivPool.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgOutAtivPool.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgOutAtivPool.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
    msgOutAtivPool.msg[3] = MSGTYPE_ITSDATA;  // because the first message will contain data

    // processing the information stream sent by the kernel...
	while (numExpectedMessages > 0) {

		Receive(&msgInConv, kern_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#);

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

        Send(&msgOutAtivPool, bfic_#identifier_convlayer#);
        
	}

    // Say buffer this filter is done with data.
    msgOutAtivPool.msg[8] = 0;  // being tidy.
    msgOutAtivPool.msg[3] = MSGTYPE_FINISHED;  // Will inform buffer that this filter is no longer transmiting data.

    Send(&msgOutAtivPool, bfic_#identifier_convlayer#);

    Echo("atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, FINISHING_HERE,");
    Echo(itoa(GetTick()));

	exit();

}
