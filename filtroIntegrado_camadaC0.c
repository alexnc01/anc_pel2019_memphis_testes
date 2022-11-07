/*
    filtroIntegrado_camadaC0.c
    A serial version of the first convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/inputdata.h"
#include "./extra/functions.c"
#include "./extra/weights/#weights_file#"

#define IDENTIFIER_CONVLAYER_FILTER #identifier_convlayer_filter#
#define DIM_SQUARE_PADDED_IMAGE #dim_square_image#
#define DIM_SQUARE_PADDED_IMAGE_PADDING #dim_square_image_padding#
#define DIM_SQUARE_KERNEL #dim_square_kernel#
#define DIM_SQUARE_POOLING #dim_square_pooling#
#define POOLING_STRIDE #pooling_stride#
#define MUL_NUMERATOR 1000000
#define MUL_DENOMINATOR 1

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 0;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

int j = 0, k = 0, index_image = 0, lin = 0, col = 0;  // TODO: melhorar, nao precisam ser globais
int numExpectedMessages = 0;
unsigned int value_from_activation = 0;

int kernels[DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL][2] = WEIGHTS;
int bias[2] = BIAS;
int conv_result[DIM_SQUARE_PADDED_IMAGE][DIM_SQUARE_PADDED_IMAGE];
int pooling_result[(DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/POOLING_STRIDE][(DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/POOLING_STRIDE];

Message msgOutAtivPool;	          // will contain the activation + pooling result


int kernel() {
	int result = 0; 
    for (lin = 0; lin < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; col++) {
			result = 0;
            for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                for (k = 0; k < DIM_SQUARE_KERNEL; k++) {
                    index_image = (DIM_SQUARE_PADDED_IMAGE * (lin + j)) + (col + k);
					result += aSimpleIntegerDivision(serialized_input_data[index_image] * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, kernels[DIM_SQUARE_KERNEL * j + k][0], kernels[DIM_SQUARE_KERNEL * j + k][1]);
					// conv_result[lin + j][col + k] = aSimpleReLu(aSimpleIntegerDivision(serialized_input_data[index_image], kernels[DIM_SQUARE_KERNEL * j + k], MUL_NUMERATOR, MUL_DENOMINATOR) - bias);
                }
            }
			conv_result[lin][col] = aSimpleReLu(result + aSimpleIntegerDivision(1 * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, bias[0], bias[1]));  // TODO: checar; neutraliza bias muito pequenos
			// Echo(itoa(conv_result[lin][col]));  // TODO: desenvolvimento apenas; remover depois
        }
				// Echo(itoa(lin)); // TODO: desenvolvimento apenas; remover depois
    }
    return 0;
}


int maxpooling() {
	int poolingresult_lin = 0;
	int poolingresult_col = 0;
	for (lin = DIM_SQUARE_PADDED_IMAGE_PADDING; lin <= DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2; lin += POOLING_STRIDE) {
		poolingresult_col = 0;
		for (col = DIM_SQUARE_PADDED_IMAGE_PADDING; col <= DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2; col += POOLING_STRIDE) {
			value_from_activation = 0;
			for (j = 0; j < POOLING_STRIDE; j++) {
				for (k = 0; k < POOLING_STRIDE; k++) {
					if (conv_result[lin + j][col + k] > value_from_activation) value_from_activation = conv_result[lin + j][col + k];  // TODO: REVISAR! valores negativos podem impactar aqui!
				}
			}
			// pooling_result[lin - DIM_SQUARE_PADDED_IMAGE_PADDING][col - DIM_SQUARE_PADDED_IMAGE_PADDING] = value_from_activation;  // TODO: checar
			pooling_result[poolingresult_lin][poolingresult_col] = value_from_activation;  // TODO: checar
			poolingresult_col++;
		}
		poolingresult_lin++;
	}
	return 0;
}


int dispatchResultsToC1() {
	// Echo("dispatchResultsToC1");  // TODO: remover; desenvolvimento apenas

	int poolingresult_lin = 0;
	int poolingresult_col = 0;
    
	msgOutAtivPool.msg[0] = IDENTIFIER_APP;  // App Identifier
	msgOutAtivPool.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
	msgOutAtivPool.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
	msgOutAtivPool.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

	for (lin = 0; lin < (DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/POOLING_STRIDE; lin++) {
		msgOutAtivPool.msg[4] = poolingresult_lin;  // the fifth byte will bring the result line number
		poolingresult_col = 0;
		// Echo("linha");  // TODO: remover; desenvolvimento apenas
		// Echo(itoa(lin));  // TODO: remover; desenvolvimento apenas
		// Echo("mensagem");  // TODO: remover; desenvolvimento apenas
		for (col = 0; col < (DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/POOLING_STRIDE; col++) {
			msgOutAtivPool.msg[8 + poolingresult_col] = pooling_result[poolingresult_lin][poolingresult_col];
			// Echo("adicionado a mensagem");  // TODO: remover; desenvolvimento apenas
			// Echo(itoa(msgOutAtivPool.msg[8 + poolingresult_col]));  // TODO: remover; desenvolvimento apenas
			poolingresult_col++;
		}

		// Echo(itoa(lin)); // TODO: desenvolvimento apenas; remover depois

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


int main(void) {

    msgOutAtivPool.length = ((DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/POOLING_STRIDE) + 8;  // max pooling results, plus eight positions for addressing and control purposes.  "Plus 8" due message header. :: CANNOT BE GREATER THAN 128! (Memphis standard payload size)

    // clues to the log parser.
    Echo("A C0 member.");
    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    Echo("C0-KERNEL-AKAC1-START");
    Echo(itoa(GetTick()));
    kernel();
    Echo("C0-KERNEL-AKAC1-END");
    Echo(itoa(GetTick())); 

    Echo("C0-POOLING-AKAF2-START");
    Echo(itoa(GetTick())); 
	maxpooling();
    Echo("C0-POOLING-AKAF2-END");
    Echo(itoa(GetTick())); 

    Echo("C0-DISPATCHRESULTS-START");
    Echo(itoa(GetTick())); 
    dispatchResultsToC1();
    Echo("C0-DISPATCHRESULTS-END");
    Echo(itoa(GetTick())); 
    
    // Say buffer this filter is done with data.
    //msgOutAtivPool.msg[3] = MSGTYPE_FINISHED;  // Will inform buffer that this filter is no longer transmiting data.

	// TODO: acertar depois de pronta a camada C1
    // Send(&msgOutAtivPool, fint_1_0);  // send a line to the next stage
    // Send(&msgOutAtivPool, fint_1_1);  // send a line to the next stage
    // Send(&msgOutAtivPool, fint_1_2);  // send a line to the next stage
    // Send(&msgOutAtivPool, fint_1_3);  // send a line to the next stage
    // Send(&msgOutAtivPool, fint_1_4);  // send a line to the next stage
    // Send(&msgOutAtivPool, fint_1_5);  // send a line to the next stage
    // Send(&msgOutAtivPool, fint_1_6);  // send a line to the next stage
    // Send(&msgOutAtivPool, fint_1_7);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_8);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_9);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_10);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_11);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_12);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_13);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_14);  // send a line to the next stage
	// Send(&msgOutAtivPool, fint_1_15);  // send a line to the next stage

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
