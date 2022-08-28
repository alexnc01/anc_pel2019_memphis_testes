/*
    serial.c
    A serial version of the first convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/inputdata.h"
#include "./extra/functions.c"
#include "./extra/serial_weights.h"

#define SIZE_OF_RESULTS_VECTOR 128  // from the size limit of the Message structure payload

#define C1_NUMBER_OF_FILTERS 6
#define C3_NUMBER_OF_FILTERS 16
#define C5_NUMBER_OF_FILTERS 120
#define F6_NUMBER_OF_PERCEPTRONS 84
#define OUTPUT_NUMBER_OF_PERCEPTRONS 1

#define C1_DIM_SQUARE_PADDED_IMAGE 32
#define C1_DIM_SQUARE_PADDED_IMAGE_PADDING 2
#define C1_DIM_SQUARE_KERNEL 5
#define C1_DIM_SQUARE_POOLING 2
#define C1_POOLING_STRIDE 2
#define C1_MUL_NUMERATOR 1000000
#define C1_MUL_DENOMINATOR 1

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 0;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;  // TODO: melhorar, nao precisam ser globais
unsigned int c1_value_from_activation = 0;


// Intermediary structures, to receive data
int c1_msgOutAtivPool[C1_NUMBER_OF_FILTERS][SIZE_OF_RESULTS_VECTOR];
int c1_conv_result[C1_DIM_SQUARE_PADDED_IMAGE][C1_DIM_SQUARE_PADDED_IMAGE];
int c1_pooling_result[(C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE][(C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE];



// Functions.

int c1_kernel(int identifier_convlayer_filter) {
	int result = 0;
    for (lin = 0; lin < C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col < C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_KERNEL; col++) {
			result = 0;
            for (j = 0; j < C1_DIM_SQUARE_KERNEL; j++) {
                for (k = 0; k < C1_DIM_SQUARE_KERNEL; k++) {
                    index_image = (C1_DIM_SQUARE_PADDED_IMAGE * (lin + j)) + (col + k);
					result += aSimpleIntegerDivision(serialized_input_data[index_image] * C1_MUL_NUMERATOR, 1 * C1_MUL_DENOMINATOR, weights_C1[identifier_convlayer_filter][C1_DIM_SQUARE_KERNEL * j + k][0], weights_C1[identifier_convlayer_filter][C1_DIM_SQUARE_KERNEL * j + k][1]);
                }
            }
			c1_conv_result[lin][col] = aSimpleReLu(result + aSimpleIntegerDivision(1 * C1_MUL_NUMERATOR, 1 * C1_MUL_DENOMINATOR, bias_C1[identifier_convlayer_filter][0], bias_C1[identifier_convlayer_filter][1]));  // TODO: checar; neutraliza c1_bias muito pequenos
        }
    }
    return 0;
}


int c1_maxpooling(int identifier_convlayer_filter) {
	int poolingresult_lin = 0;
	int poolingresult_col = 0;
	for (lin = C1_DIM_SQUARE_PADDED_IMAGE_PADDING; lin <= C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2; lin += C1_POOLING_STRIDE) {
		poolingresult_col = 0;
		for (col = C1_DIM_SQUARE_PADDED_IMAGE_PADDING; col <= C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2; col += C1_POOLING_STRIDE) {
			c1_value_from_activation = 0;
			for (j = 0; j < C1_POOLING_STRIDE; j++) {
				for (k = 0; k < C1_POOLING_STRIDE; k++) {
					if (c1_conv_result[lin + j][col + k] > c1_value_from_activation) c1_value_from_activation = c1_conv_result[lin + j][col + k];  // TODO: REVISAR! valores negativos podem impactar aqui!
				}
			}
			c1_pooling_result[poolingresult_lin][poolingresult_col] = c1_value_from_activation;  // TODO: checar
			poolingresult_col++;
		}
		poolingresult_lin++;
	}
	return 0;
}


int dispatchResultsToC1(int identifier_convlayer_filter) {

	int poolingresult_lin = 0;
	int poolingresult_col = 0;

	for (lin = 0; lin < (C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE; lin++) {
		c1_msgOutAtivPool[identifier_convlayer_filter][4] = poolingresult_lin;  // the fifth byte will bring the result line number
		poolingresult_col = 0;
		for (col = 0; col < (C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE; col++) {
			c1_msgOutAtivPool[[identifier_convlayer_filter]][8 + poolingresult_col] = c1_pooling_result[poolingresult_lin][poolingresult_col];
			poolingresult_col++;
		}

		// TODO: acertar depois de pronta a camada C1
		Send(&msgOutAtivPool, fint_1_0);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_1);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_2);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_3);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_4);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_5);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_6);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_7);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_8);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_9);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_10);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_11);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_12);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_13);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_14);  // send a line to the next stage
		Send(&msgOutAtivPool, fint_1_15);  // send a line to the next stage

		poolingresult_lin++;

	}
	return 0;
}


int c1s2(int identifier_convlayer_filter) {

    // clues to the log parser.
    Echo("A C0 member.");
    Echo("Running filter #");
    Echo(itoa(identifier_convlayer_filter));
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    c1_kernel(identifier_convlayer_filter);
	c1_maxpooling(identifier_convlayer_filter);
	c1_dispatchResultsToC1(identifier_convlayer_filter);

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}


int main() {
    exit();
}