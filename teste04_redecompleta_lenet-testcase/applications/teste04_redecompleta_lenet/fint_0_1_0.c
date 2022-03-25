/*
    filtroIntegrado_camadaC1.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

// TODO: acertar o script de montagem !
// #define IDENTIFIER_CONVLAYER_FILTER #identifier_convlayer_filter#
// #define DIM_SQUARE_PADDED_IMAGE #dim_square_image#
// #define DIM_SQUARE_PADDED_IMAGE_PADDING #dim_square_image_padding#
// #define DIM_SQUARE_KERNEL #dim_square_kernel#
// #define A_SERIALIZED_KERNEL #a_serialized_kernel#   // TODO: desenvolvimento apenas! (1)
// #define POOLING_STRIDE #pooling_stride#
// #define C0_NUMBER_OF_CHANNELS #numberOfFilters#
// #define C0_RESULT_SIDE_SIZE #dimensionOfConv0ResultSide#

//TODO: desenvolvimento apenas! (1)
#define IDENTIFIER_CONVLAYER_FILTER 1
#define DIM_SQUARE_PADDED_IMAGE 10
#define DIM_SQUARE_PADDED_IMAGE_PADDING 2
#define DIM_SQUARE_KERNEL 5
#define A_SERIALIZED_KERNEL {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}}
#define POOLING_STRIDE 2
#define C0_NUMBER_OF_CHANNELS 6
#define C0_RESULT_SIDE_SIZE 14

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 1;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;


typedef struct{
  int data[C0_RESULT_SIDE_SIZE][C0_RESULT_SIDE_SIZE];
} C0ChannelData;

C0ChannelData input_from_c0[C0_NUMBER_OF_CHANNELS];

// typedef struct {
//     int line[C0_NUMBER_OF_CHANNELS][C0_RESULT_SIDE_SIZE];
// } line;
//
// typedef struct {
//     line *lines[DIM_SQUARE_KERNEL];
// } trail;
//
// typedef struct {
//     int kernel[C0_NUMBER_OF_CHANNELS][DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL];
// } kernel;



int kernel[C0_NUMBER_OF_CHANNELS][DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL];

int conv_result[C0_NUMBER_OF_CHANNELS][DIM_SQUARE_PADDED_IMAGE][DIM_SQUARE_PADDED_IMAGE];
int pooling_result[DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2][DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2];

// will receive the message from a filter on msgInConv0;
Message msgInConv0;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutConv1;


int aSimpleReLu(int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

int insertLine(int c0_channel, Message *content) {
  for (int i = 0; i < C0_RESULT_SIDE_SIZE; i++) {
    input_from_c0[c0_channel].data[content -> msg[4]][i] = content -> msg[8 + i];  // copies the payload to input_from_c0. The line reference comes from msg[4].
  }
  return 0;
}

int acquireDataFromC0() {
  for (int lin = 0; lin < C0_RESULT_SIDE_SIZE; lin++) {
    Receive(&msgInConv0, fint_0_0_0);
    insertLine(0, &msgInConv0);
    Echo("canal0");

    Receive(&msgInConv0, fint_0_0_1);
    insertLine(1, &msgInConv0);
    Echo("canal1");

    Receive(&msgInConv0, fint_0_0_2);
    insertLine(2, &msgInConv0);
    Echo("canal2");

    Receive(&msgInConv0, fint_0_0_3);
    insertLine(3, &msgInConv0);
    Echo("canal3");

    Receive(&msgInConv0, fint_0_0_4);
    insertLine(4, &msgInConv0);
    Echo("canal4");

    Receive(&msgInConv0, fint_0_0_5);
    insertLine(5, &msgInConv0);
    Echo("canal5");
  }
  return 0;
}


int doConvolutions() {
  for (int lin = 0; lin < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; lin++) {  // line, on input
    for (int col = 0; col < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; col++) {  // column, on input
      for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C0_NUMBER_OF_CHANNELS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
            conv_result[c][lin + j][col + k] = aSimpleReLu(input_from_c0[c].data[lin + j][col + k] * kernel[c][DIM_SQUARE_KERNEL * j + k]);
          }
        }
      }
    }
  }
  return 0;
}


int maxpooling() {
  int value_from_activation = 0;
  for (int lin = DIM_SQUARE_PADDED_IMAGE_PADDING; lin <= DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2; lin += POOLING_STRIDE){
    for (int col = DIM_SQUARE_PADDED_IMAGE_PADDING; col <= DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2; col += POOLING_STRIDE) {
      value_from_activation = 0;
      for (int j = 0; j < POOLING_STRIDE; j++) {
        for (int k = 0; k < POOLING_STRIDE; k++) {
          for (int c = 0; c < C0_NUMBER_OF_CHANNELS; c++) {
            if (conv_result[c][lin + j][col + k] > value_from_activation) value_from_activation = conv_result[c][lin + j][col + k];  // TODO: REVISAR! valores negativos podem impactar aqui!
          }
        }
      }
      pooling_result[lin - DIM_SQUARE_PADDED_IMAGE_PADDING][col - DIM_SQUARE_PADDED_IMAGE_PADDING] = value_from_activation;
    }
  }
  return 0;
}


int dispatchResultsToC2() {

	msgOutConv1.msg[0] = IDENTIFIER_APP;  // App Identifier
	msgOutConv1.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
	msgOutConv1.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
	msgOutConv1.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

	for (int lin = 0; lin < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2; lin++) {
		msgOutConv1.msg[4] = lin;  // the fifth byte will bring the result line number
		for (int col = 0; col < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_PADDED_IMAGE_PADDING * 2; col++) {
			msgOutConv1.msg[8 + col] = pooling_result[lin][col];
			Echo(itoa(msgOutConv1.msg[8 + col]));  // TODO: remover; desenvolvimento apenas
		}
  }
  return 0;
}





//
//
// // the set of lines the kernel will slide onto
// trail filterTrail;
//
// // [number of filters on first layer][number of elements on kernel]  // TODO: TESTE! consertar isso; eh um filtro 3D, nem o nome está bom.
// kernel theKernel;
//
// // the structure that will achieve the result of the "convolution" operation.
// kernel theConvolutionResult;
//
// int index_image = 0, numExpectedMessages = 0;


// rotate pointers to lines in trail.
// void rotateLines(void){
//     line *temp = filterTrail.lines[0];
//     for (int i = 0; i < DIM_SQUARE_KERNEL - 1; i++) {
//         filterTrail.lines[i] = filterTrail.lines[i+1];
//     }
//     filterTrail.lines[DIM_SQUARE_KERNEL - 1] = temp;
// }

// insert a new line on a trail, rotating the queue
// void insertLine(int numberOfFilter, Message *aMessage){
//     for (int i = 0; i < C0_RESULT_SIDE_SIZE; i++) {
//         filterTrail.lines[DIM_SQUARE_KERNEL - 1] -> line[numberOfFilter][i] = aMessage -> msg[8 + i];  //copies the payload of the message to the trail's last line.
//     }
// }


// operates a convolution over a slice of the input data, with kernel dimensions.
// void doA3DConvolution(kernel *inputData){
//     for (int f = 0; f < C0_NUMBER_OF_CHANNELS; f++) {
//         for (int pos = 0; pos < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; pos++) {
//             inputData -> kernel[f][pos] = inputData -> kernel[f][pos] * theKernel.kernel[f][pos];
//         }
//     }
// }

// applies activations and max pooling over a "convolution" result.
// int atpl(kernel *inputData) {
//     int value_after_activation = 0, result_of_pooling = 0;
//     for (int f = 0; f < C0_NUMBER_OF_CHANNELS; f++) {
//         for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {
//             for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {
//                 value_after_activation = aSimpleReLu(inputData->kernel[f][DIM_SQUARE_KERNEL * j + k]);
//                 if (value_after_activation > result_of_pooling) {
//                     result_of_pooling = value_after_activation;
//                 }
//             }
//         }
//     }
//
//     // Echo(itoa(result_of_pooling));  // TODO: PARA VALIDACAO APENAS! Remover depois
//
//     return result_of_pooling;
//
// }

// makes the kernel scan a trail of lines.
// void kernelOverTrail(void) {
//
//     msgOutConv1.msg[0] = IDENTIFIER_APP;  // App Identifier
//     msgOutConv1.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
//     msgOutConv1.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
//     msgOutConv1.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data
//
//     // sliding the kernel through a trail.
//     for (int col = 0; col <= C0_RESULT_SIDE_SIZE - DIM_SQUARE_KERNEL; col++) {  // the line's column the kernel is visiting
//         for (int f = 0; f < C0_NUMBER_OF_CHANNELS; f++) {  // the number of the filter, which gives the third dimension of the data structure
//             for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // an auxiliary index to refer the 'lines' of the kernel
//                 for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // an auxiliary index to refer the 'columns' of the kernel
//                     theConvolutionResult.kernel[f][DIM_SQUARE_KERNEL * j + k] =
//                             theKernel.kernel[f][DIM_SQUARE_KERNEL * j + k] * filterTrail.lines[j] -> line[f][col + k];
//                 }
//             }
//         }
//         msgOutConv1.msg[8 + col] = atpl( &theConvolutionResult );  // Disposes activation/pooling results into the message payload.
//     }
// }



int main(void) {

    // clues to the log parser.
    Echo("A C1 member.");
    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));

    // TODO: REVISAR! (código legado)
    msgInConv0.length = (DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL + 1) + 8;  //  Data messages supplied from C0. "Plus 8" due message header.
    msgOutConv1.length = (C0_RESULT_SIDE_SIZE - DIM_SQUARE_KERNEL) + 8;  //  Data message containing the output. "Plus 8" due message header.

    // Initializing Filter Trail.
    // allocating memory ('malloc' method is not available)   // TODO: resolver com um script "construtor", de apoio.
    // line linha0;
    // line linha1;
    // line linha2;
    // filterTrail.lines[0] = &linha0;
    // filterTrail.lines[1] = &linha1;
    // filterTrail.lines[2] = &linha2;
    // Echo("Trail initialized.");

    // Starting...
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    acquireDataFromC0();
    doConvolutions();
    maxpooling();
    // dispatchResultsToC2();

    // Echo("DATA-START");  // TODO: para uso com a testbench. Remover depois.

    // TODO: resolver com um script "construtor", de apoio.
    // for (int i = 0; i <= C0_RESULT_SIDE_SIZE; i++) {   // 98 linhas + 1 de fim de lote
    //     Receive(&msgInConv0, fint_0_0_0);
    //     insertLine(0, &msgInConv0);
    //
    //     Receive(&msgInConv0, fint_0_0_1);
    //     insertLine(1, &msgInConv0);
    //
    //     Receive(&msgInConv0, fint_0_0_2);
    //     insertLine(2, &msgInConv0);
    //
    //     Receive(&msgInConv0, fint_0_0_3);
    //     insertLine(3, &msgInConv0);
    //
    //     Receive(&msgInConv0, fint_0_0_4);
    //     insertLine(4, &msgInConv0);
    //
    //     Receive(&msgInConv0, fint_0_0_5);
    //     insertLine(5, &msgInConv0);
    //
    //     // Receive(&msgInConv0, fint_0_0_6);
    //     // insertLine(6, &msgInConv0);
    //     //
    //     // Receive(&msgInConv0, fint_0_0_7);
    //     // insertLine(7, &msgInConv0);
    //
    //     if (i >= 2 && i < C0_RESULT_SIDE_SIZE) {  // execute kernel if three or more lines had arrived (but ignores the "last", "end of data" line)
    //         kernelOverTrail();
    //     };
    //
    //     // Send(&msgOutConv1, flatter);  // send a line of results to the Linearizador
    //     rotateLines();
    //
    // }

    // Echo("DATA-END");  // TODO: para uso com a testbench; remover depois.

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
