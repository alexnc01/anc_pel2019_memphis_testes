#include <api.h>
#include <stdlib.h>
#include "./extra/anencodedapple.c"

const int IDENTIFIER_APP = #identifier_app# ;
const int IDENTIFIER_CONVLAYER = #identifier_convlayer#;
const int IDENTIFIER_CONVLAYER_FILTER = #identifier_convlayer_filter#;
const int DIM_SQUARE_KERNEL = #dim_square_kernel#;
const int DIM_SQUARE_IMAGE = #dim_square_image#;

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;

Message msg;

void main() {

    msg.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 8;  // number of activations, plus eight positions for addressing and control purposes.
    msg.msg[0] = IDENTIFIER_APP;  // App Identifier
    msg.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msg.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier

    int kernel[] = #a_serialized_kernel#;  // a serialized kernel

    Echo("kern_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, INITIALIZING,");
    Echo(itoa(GetTick()));

    for (lin = 0; lin <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; col++) {

            for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                for (k = 0; k < DIM_SQUARE_KERNEL; k++) {
                    index_image = (DIM_SQUARE_IMAGE * (lin + j)) + (col + k);
                    msg.msg[DIM_SQUARE_KERNEL * j + k + 8] = serialized_encoded_apple[index_image] * kernel[DIM_SQUARE_KERNEL * j + k];
                }
            }

            Echo("kern_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_SENDING,");
            Echo(itoa(GetTick()));

            Send(&msg, atpl_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#);

            Echo("kern_#identifier_app#_#identifier_convlayer#_#identifier_convlayer_filter#, MSG_SENT,");
            Echo(itoa(GetTick()));
            
        }
    }

    exit();

}
