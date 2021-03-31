#include <api.h>
#include <stdlib.h>
#include "./extra/anencodedapple.c"

const int IDENTIFIER = #identificador# ;
const int DIM_SQUARE_KERNEL = #dim_square_kernel#;
const int DIM_SQUARE_IMAGE = #dim_square_image#;

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;

Message msg;

void main() {

    msg.length = DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL + 1;  // number of activations, plus an Identifier.
    msg.msg[0] = IDENTIFIER;  // an Identifier

    int kernel[] = #a_serialized_kernel#;  // a serialized kernel

    Echo("** Convolucao: iniciando em...");
    Echo(itoa(GetTick()));

    for (lin = 0; lin <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; col++) {

            for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                for (k = 0; k < DIM_SQUARE_KERNEL; k++) {
                    index_image = (DIM_SQUARE_IMAGE * (lin + j)) + (col + k);
                    msg.msg[DIM_SQUARE_KERNEL * j + k + 1] = serialized_encoded_apple[index_image] * kernel[DIM_SQUARE_KERNEL * j + k];
                }
            }

            Echo("** Convolucao: enviando mensagem em...");
            Echo(itoa(GetTick()));

            Send(&msg, ativ_#identificador#);

            Echo("** Convolucao: mensagem enviada e encerrando em...");
            Echo(itoa(GetTick()));
            
        }
    }

    exit();

}
