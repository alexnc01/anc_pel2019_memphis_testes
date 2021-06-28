/*
    camada0Serial.c
    A serial version of the first convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/anencodedapple.c"

#define NUMBER_OF_FILTERS #numberOfFilters#
#define DIM_SQUARE_IMAGE #dim_square_image#
#define DIMENSION_OF_RESULT_SIDE #dimensionOfResultSide#
#define NUMBER_OF_EXPECTED_MESSAGES #numberOfExpectedMessages#
#define DIM_SQUARE_KERNEL #dim_square_kernel#


const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 0;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ITSDATA  = 1;

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;
int numExpectedMessages = 0;
unsigned int value_from_activation = 0;

// TODO: por conta do teste, terei oito filtros e, consequentemente, oito kernels!
int kernels[8][9] = {
    {-1, 0, 1, -2, 0, 2, -1, 0, 1},
    {-1, 0, 1, -2, 0, 2, -1, 0, 1},
    {-1, 0, 1, -2, 0, 2, -1, 0, 1},
    {-1, 0, 1, -2, 0, 2, -1, 0, 1},
    {-1, 0, 1, -2, 0, 2, -1, 0, 1},
    {-1, 0, 1, -2, 0, 2, -1, 0, 1},
    {-1, 0, 1, -2, 0, 2, -1, 0, 1},
    {-1, 0, 1, -2, 0, 2, -1, 0, 1}
};

// Message msgInConv;               // will receive the message from conv task
Message msgOutAtivPool;	          // will contain the activation + pooling result
Message msgInAtivPool;            // will receive the messages from filters


bool finishedFilters[NUMBER_OF_FILTERS];

int dataBody[NUMBER_OF_FILTERS][DIMENSION_OF_RESULT_SIDE][DIMENSION_OF_RESULT_SIDE];


void markAFilterAsInactive(int filterNumber) {
    finishedFilters[filterNumber] = true;
}


int aSimpleReLu(unsigned int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}


bool checkActiveFiltersFlagsArray(void) {
    bool filtersAreInactive = false;
    for (int k = 0; k < NUMBER_OF_FILTERS; k++) {
        filtersAreInactive = filtersAreInactive || finishedFilters[k];
    }
    return !filtersAreInactive;
}


int digestMessage(void) {

    if ( msgOutAtivPool.msg[3] == MSGTYPE_FINISHED ) {
        markAFilterAsInactive( msgOutAtivPool.msg[2] );
		Echo("Received a MSGTYPE_FINISHED from filter #");
        Echo(itoa(msgOutAtivPool.msg[2]));
		Echo(itoa(GetTick()));
        return 0;
    }
    // incorporating a value into the dataBody
    int j = (NUMBER_OF_EXPECTED_MESSAGES - numExpectedMessages) / DIMENSION_OF_RESULT_SIDE;
    int i = (NUMBER_OF_EXPECTED_MESSAGES - numExpectedMessages) % DIMENSION_OF_RESULT_SIDE; 
    dataBody[msgOutAtivPool.msg[2]][i][j] = msgOutAtivPool.msg[8]; 
    numExpectedMessages-- ;
    return 0;
}


int atpl(void) {

	numExpectedMessages = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) * (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1);
	
	// msgInConv.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8;  // number of activations, plus eight positions for addressing and control purposes.
    // msgInConv.msg[0] = IDENTIFIER_APP;  // App Identifier
    // msgInConv.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    // msgInConv.msg[2] = filterNumber;  // Convolutional Layer Filter Identifier

	msgOutAtivPool.length = 10;  // max pooling result, plus eight positions for addressing and control purposes.
    msgOutAtivPool.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgOutAtivPool.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgOutAtivPool.msg[2] = msgInAtivPool.msg[2];  // Convolutional Layer Filter Identifier
    msgOutAtivPool.msg[3] = MSGTYPE_ITSDATA;  // because the first message will contain data

    // processing the information stream sent by the kernel...

    // resets the max pooling value registry
    msgOutAtivPool.msg[8] = 0;

    for (int msg_index = 8; msg_index <= DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8; msg_index++) {

        // calculates the activation value
        value_from_activation = aSimpleReLu(msgInAtivPool.msg[msg_index]);

        // updates the max pooling value registry
        if (msgOutAtivPool.msg[1] < value_from_activation) msgOutAtivPool.msg[8] = value_from_activation;

    }	

    return 0;

}


int kernel(int filterNumber) {

    Message msg;

    msgInAtivPool.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8;  // number of activations, plus eight positions for addressing and control purposes.
    msgInAtivPool.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgInAtivPool.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgInAtivPool.msg[2] = filterNumber;  // Convolutional Layer Filter Identifier

    for (lin = 0; lin <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; col++) {

            for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                for (k = 0; k < DIM_SQUARE_KERNEL; k++) {
                    index_image = (DIM_SQUARE_IMAGE * (lin + j)) + (col + k);
                    msgInAtivPool.msg[DIM_SQUARE_KERNEL * j + k + 8] = serialized_encoded_apple[index_image] * kernels[filterNumber][DIM_SQUARE_KERNEL * j + k];
                }
            }
            atpl();
            digestMessage();  // TODO: era aqui que a mágica deveria acontecer... Complementar
        }
    }
    return 0;
}



int main(void) {

    Echo("l0sr, SETTING_SAIL,");
    Echo(itoa(GetTick()));

    numExpectedMessages = (DIM_SQUARE_IMAGE -2 ) * (DIM_SQUARE_IMAGE -2 );

    for (int i = 0; i < 8; i++) {
        kernel(i);
    }

    Echo("l0sr, FINISHING_HERE,");
    Echo(itoa(GetTick()));

    exit();

}
