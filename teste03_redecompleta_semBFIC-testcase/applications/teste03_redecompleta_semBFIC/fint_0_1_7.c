/*
    filtroIntegrado_camadaC1.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

#define IDENTIFIER_CONVLAYER_FILTER 7
#define DIM_SQUARE_IMAGE 100
#define DIM_SQUARE_KERNEL 3
#define DIMENSION_OF_RESULT_SIDE 98
#define NUMBER_OF_EXPECTED_MESSAGES 9604
#define A_SERIALIZED_KERNEL {-1, 0, 1, -2, 0, 2, -1, 0, 1}

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 1;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;
int numExpectedMessages = 0;
unsigned int value_from_activation = 0;

// int kernels[8][9] = A_SERIALIZED_KERNEL;  // [number of filters on first layer][number of elements on kernel]

Message msgInConv0;            // will receive the message from a filter on msgInConv0;


int main(void) {

    // TODO: teste apenas!
    for (int i = 0; i < 99; i++) {   // 98 linhas + 1 de fim de lote
        Receive(&msgInConv0, fint_0_0_0);
        Receive(&msgInConv0, fint_0_0_1);
        Receive(&msgInConv0, fint_0_0_2);
        Receive(&msgInConv0, fint_0_0_3);
        Receive(&msgInConv0, fint_0_0_4);
        Receive(&msgInConv0, fint_0_0_5);
        Receive(&msgInConv0, fint_0_0_6);
        Receive(&msgInConv0, fint_0_0_7);
    }

    exit();

}