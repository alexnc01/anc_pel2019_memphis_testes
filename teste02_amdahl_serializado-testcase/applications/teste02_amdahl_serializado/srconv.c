#include <api.h>
#include <stdlib.h>
#include "./extra/srconv.h"
#include "./extra/anencodedapple.c"
#include "./extra/srativ.c"
#include "./extra/srpool.c"

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;

int numExpectedMessages = 0;

int main() {

    Message *msg1;
    Message msg = *msg1;

    Echo(":: CONVOLUCAO ::");

    numExpectedMessages = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) * (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1);

    msg.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 1;  // number of activations, plus an Identifier.
    msg.msg[0] = IDENTIFIER;  // an Identifier

    unsigned int kernel[] = {0, 1, 0, 1, 0, 1, 0, 1, 0};  // a serialized kernel

        for (lin = 0; lin <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; lin++) {
            for (col = 0; col <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; col++) {
                for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                    for (k = 0; k < DIM_SQUARE_KERNEL; k++) {
                        index_image = (DIM_SQUARE_IMAGE * (lin + j)) + (col + k);
                        Echo(itoa(serialized_encoded_apple[index_image]));
                        msg.msg[DIM_SQUARE_KERNEL * j + k + 1] = serialized_encoded_apple[index_image] * kernel[DIM_SQUARE_KERNEL * j + k];
                    }
                }

                // TODO: debugando; remover
                Echo("Num.execucoes a fazer:");
                Echo(itoa(numExpectedMessages));
                
                for (int i = 0; i < (DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL); i++) {
                    Echo(itoa(msg.msg[i]));
                }

                srpool(srativ(msg1));
                
                numExpectedMessages--;

            }
        }


    return 0;

}

