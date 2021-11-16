/*
    filtroIntegrado_camadaC0.c
    A serial version of the first convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/inputdata.c"

#define IDENTIFIER_CONVLAYER_FILTER #identifier_convlayer_filter#
#define DIM_SQUARE_IMAGE #dim_square_image#
#define DIM_SQUARE_KERNEL #dim_square_kernel#
#define DIMENSION_OF_CONV0_RESULT_SIDE #dimensionOfConv0ResultSide#
#define NUMBER_OF_EXPECTED_MESSAGES #numberOfExpectedMessages#
#define A_SERIALIZED_KERNEL #a_serialized_kernel#

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 0;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;
int numExpectedMessages = 0;
unsigned int value_from_activation = 0;

int kernels[9] = A_SERIALIZED_KERNEL;

// Message msgInConv;               // will receive the message from conv task
Message msgOutAtivPool;	          // will contain the activation + pooling result
Message msgInAtivPool;            // will receive the messages from filters


int aSimpleReLu(int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}


int atpl(int positionInLine) {

    if (positionInLine == 0) {
        msgOutAtivPool.msg[0] = IDENTIFIER_APP;  // App Identifier
        msgOutAtivPool.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
        msgOutAtivPool.msg[2] = msgInAtivPool.msg[2];  // Convolutional Layer Filter Identifier
        msgOutAtivPool.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data
    };

    // processing the information stream sent by the kernel...

    // resets the max pooling value registry
    msgOutAtivPool.msg[8 + positionInLine] = 0;

    for (int msg_index = 8; msg_index <= DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8; msg_index++) {

        // calculates the activation value
        value_from_activation = aSimpleReLu(msgInAtivPool.msg[msg_index]);

        // updates the max pooling value registry
        if (msgOutAtivPool.msg[8 + positionInLine] < value_from_activation) msgOutAtivPool.msg[8 + positionInLine] = value_from_activation;

    }	

    return 0;

}


int kernel(int filterNumber) {

    msgInAtivPool.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgInAtivPool.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgInAtivPool.msg[2] = filterNumber;  // Convolutional Layer Filter Identifier

    for (lin = 0; lin <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; col++) {

            for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                for (k = 0; k < DIM_SQUARE_KERNEL; k++) {
                    index_image = (DIM_SQUARE_IMAGE * (lin + j)) + (col + k);
                    msgInAtivPool.msg[DIM_SQUARE_KERNEL * j + k + 8] = serialized_input_data[index_image] * kernels[DIM_SQUARE_KERNEL * j + k];
                }
            }
            atpl(col);
        }
        // TODO: teste apenas!
        Send(&msgOutAtivPool, fint_0_1_0);  // send a line to the next stage
        Send(&msgOutAtivPool, fint_0_1_1);  // send a line to the next stage
        Send(&msgOutAtivPool, fint_0_1_2);  // send a line to the next stage
        Send(&msgOutAtivPool, fint_0_1_3);  // send a line to the next stage
        Send(&msgOutAtivPool, fint_0_1_4);  // send a line to the next stage
        Send(&msgOutAtivPool, fint_0_1_5);  // send a line to the next stage
        Send(&msgOutAtivPool, fint_0_1_6);  // send a line to the next stage
        Send(&msgOutAtivPool, fint_0_1_7);  // send a line to the next stage
    }
    return 0;
}


int main(void) {

    msgOutAtivPool.length = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) + 8;  // max pooling results, plus eight positions for addressing and control purposes.  "Plus 8" due message header. :: CANNOT BE GREATER THAN 128! (Memphis standard payload size)
    msgInAtivPool.length = (DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL) + 8;  // number of activations, plus eight positions for addressing and control purposes. "Plus 8" due message header.

    // clues to the log parser.
    Echo("A C0 member.");
    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    numExpectedMessages = ((DIM_SQUARE_IMAGE-2) * (DIM_SQUARE_IMAGE-2));

    kernel(IDENTIFIER_CONVLAYER_FILTER);

    // Say buffer this filter is done with data.
    msgOutAtivPool.msg[3] = MSGTYPE_FINISHED;  // Will inform buffer that this filter is no longer transmiting data.

    Send(&msgOutAtivPool, fint_0_1_0);  // send a line to the next stage
    Send(&msgOutAtivPool, fint_0_1_1);  // send a line to the next stage
    Send(&msgOutAtivPool, fint_0_1_2);  // send a line to the next stage
    Send(&msgOutAtivPool, fint_0_1_3);  // send a line to the next stage
    Send(&msgOutAtivPool, fint_0_1_4);  // send a line to the next stage
    Send(&msgOutAtivPool, fint_0_1_5);  // send a line to the next stage
    Send(&msgOutAtivPool, fint_0_1_6);  // send a line to the next stage
    Send(&msgOutAtivPool, fint_0_1_7);  // send a line to the next stage

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
