/*
    filtroIntegrado_camadaC1.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

#define IDENTIFIER_CONVLAYER_FILTER 1
#define DIM_SQUARE_IMAGE 100
#define DIM_SQUARE_KERNEL 3
#define DIMENSION_OF_CONV0_RESULT_SIDE 98
#define NUMBER_OF_EXPECTED_MESSAGES 9604
#define NUMBER_OF_FILTERS 8
#define A_SERIALIZED_KERNEL {1, 1, 1, 1, 1, 1, 1, 1, 1}

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 1;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

typedef struct {
    int line[NUMBER_OF_FILTERS][DIMENSION_OF_CONV0_RESULT_SIDE];
} line;

typedef struct {    
    line *lines[DIM_SQUARE_KERNEL];
} trail;

typedef struct {
    int kernel[NUMBER_OF_FILTERS][DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL];
} kernel;


// the set of lines the kernel will slide onto
trail filterTrail;

// [number of filters on first layer][number of elements on kernel]  // TODO: TESTE! consertar isso; eh um filtro 3D, nem o nome está bom.
kernel theKernel;

// the structure that will achieve the result of the "convolution" operation.
kernel theConvolutionResult;  

// will receive the message from a filter on msgInConv0;
Message msgInConv0;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutConv1;


int index_image = 0, numExpectedMessages = 0;


// rotate pointers to lines in trail. 
void rotateLines(void){
    line *temp = filterTrail.lines[0];
    for (int i = 0; i < DIM_SQUARE_KERNEL - 1; i++) {
        filterTrail.lines[i] = filterTrail.lines[i+1];
    }
    filterTrail.lines[DIM_SQUARE_KERNEL - 1] = temp;
}

// insert a new line on a trail, rotating the queue
void insertLine(int numberOfFilter, Message *aMessage){
    for (int i = 0; i < DIMENSION_OF_CONV0_RESULT_SIDE; i++) {
        filterTrail.lines[DIM_SQUARE_KERNEL - 1] -> line[numberOfFilter][i] = aMessage -> msg[8 + i];  //copies the payload of the message to the trail's last line.

//        Echo("debug: i, aMessage -> msg[8 + i]");
//        Echo(itoa(i));
//        Echo(itoa(aMessage -> msg[8 + i]));
//        Echo("fim do debug");


    }
}

int aSimpleReLu(int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

// operates a convolution over a slice of the input data, with kernel dimensions.
void doA3DConvolution(kernel *inputData){
    for (int f = 0; f < NUMBER_OF_FILTERS; f++) {
        for (int pos = 0; pos < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; pos++) {
            inputData -> kernel[f][pos] = inputData -> kernel[f][pos] * theKernel.kernel[f][pos];
        }
    }
}

// applies activations and max pooling over a "convolution" result.
int atpl(kernel *inputData) {
    int value_after_activation = 0, result_of_pooling = 0;
    for (int f = 0; f < NUMBER_OF_FILTERS; f++) {
        for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {
            for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {
                value_after_activation = aSimpleReLu(inputData->kernel[f][DIM_SQUARE_KERNEL * j + k]);
                if (value_after_activation > result_of_pooling) {
                    result_of_pooling = value_after_activation;
                }
            }
        }
    }

    Echo(itoa(result_of_pooling));  // TODO: PARA VALIDACAO APENAS! Remover depois

    return result_of_pooling;

}

// makes the kernel scan a trail of lines.
void kernelOverTrail(void) {

    msgOutConv1.msg[0] = IDENTIFIER_APP;  // App Identifier
    msgOutConv1.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
    msgOutConv1.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
    msgOutConv1.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

    // sliding the kernel through a trail.
    for (int col = 0; col <= DIMENSION_OF_CONV0_RESULT_SIDE - DIM_SQUARE_KERNEL; col++) {  // the line's column the kernel is visiting
        for (int f = 0; f < NUMBER_OF_FILTERS; f++) {  // the number of the filter, which gives the third dimension of the data structure
            for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // an auxiliary index to refer the 'lines' of the kernel
                for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // an auxiliary index to refer the 'columns' of the kernel
                    theConvolutionResult.kernel[f][DIM_SQUARE_KERNEL * j + k] =
                            theKernel.kernel[f][DIM_SQUARE_KERNEL * j + k] * filterTrail.lines[j] -> line[f][col + k];

//                    // TODO: remover; teste apenas
//                    if (col > 88) {
//                        Echo("debug: col___f___j___k___theConvolutionalResult.kernel___theKernel.kernel___filterTrail.lines->line");
//                        Echo(itoa(col));
//                        Echo(itoa(f));
//                        Echo(itoa(j));
//                        Echo(itoa(k));
//                        Echo(itoa(theConvolutionResult.kernel[f][DIM_SQUARE_KERNEL * j + k]));
//                        Echo(itoa(theKernel.kernel[f][DIM_SQUARE_KERNEL * j + k]));
//                        Echo(itoa(filterTrail.lines[j] -> line[f][col + k]));
//                        Echo("fim do debug");
//                    }


                }
            }
        }
        msgOutConv1.msg[8 + col] = atpl( &theConvolutionResult );  // Disposes activation/pooling results into the message payload.
    }
}



int main(void) {

    // clues to the log parser.
    Echo("A C1 member.");
    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));

    msgInConv0.length = (DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1) + 8;  //  Data messages supplied from C0. "Plus 8" due message header.
    msgOutConv1.length = (DIMENSION_OF_CONV0_RESULT_SIDE - DIM_SQUARE_KERNEL) + 8;  //  Data message containing the output. "Plus 8" due message header.

    // populating theKernel   // TODO: teste apenas; melhorar!
    int a_serialized_kernel[DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL] = A_SERIALIZED_KERNEL;
    for (int i = 0; i < NUMBER_OF_FILTERS; i++) {
        for (int j = 0; j < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; j++) {
            theKernel.kernel[i][j] =  a_serialized_kernel[j];
        }
    }

    // Initializing Filter Trail.
    // allocating memory ('malloc' method is not available)   // TODO: resolver com um script "construtor", de apoio.
    line linha0;
    line linha1;
    line linha2;
    filterTrail.lines[0] = &linha0;
    filterTrail.lines[1] = &linha1;
    filterTrail.lines[2] = &linha2;
    Echo("Trail initialized.");

    // Starting...
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    Echo("DATA-START");

    // TODO: resolver com um script "construtor", de apoio.
    for (int i = 0; i <= DIMENSION_OF_CONV0_RESULT_SIDE; i++) {   // 98 linhas + 1 de fim de lote
        Receive(&msgInConv0, fint_0_0_0);
        insertLine(0, &msgInConv0);

        Receive(&msgInConv0, fint_0_0_1);
        insertLine(1, &msgInConv0);

        Receive(&msgInConv0, fint_0_0_2);
        insertLine(2, &msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_3);
        insertLine(3, &msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_4);
        insertLine(4, &msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_5);
        insertLine(5, &msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_6);
        insertLine(6, &msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_7);
        insertLine(7, &msgInConv0);

        if (i >= 2 && i < DIMENSION_OF_CONV0_RESULT_SIDE) {  // execute kernel if three or more lines had arrived (but ignores the "last", "end of data" line)
            kernelOverTrail();
        };

        // Send(&msgOutConv1, flatter);  // send a line of results to the Linearizador
        rotateLines();

    }

    Echo("DATA-END");

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));     

    exit();

}
