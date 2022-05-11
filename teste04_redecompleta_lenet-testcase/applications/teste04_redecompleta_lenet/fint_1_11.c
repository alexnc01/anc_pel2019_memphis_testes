/*
    filtroIntegrado_camadaC1.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

// TODO: acertar o script de montagem !
#define IDENTIFIER_CONVLAYER_FILTER 11
// #define DIM_SQUARE_PADDED_IMAGE 32
// #define DIM_SQUARE_PADDED_IMAGE_PADDING 2
// #define DIM_SQUARE_KERNEL 5
// #define A_KERNEL {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5}   // TODO: desenvolvimento apenas! (1)
// #define POOLING_STRIDE 2
// #define C0_NUMBER_OF_CHANNELS #numberOfFilters#
// #define C0_RESULT_SIDE_SIZE #dimensionOfConv0ResultSide#

//TODO: desenvolvimento apenas! (1)
// #define IDENTIFIER_CONVLAYER_FILTER 1
#define DIM_INPUT_IMAGE_PADDING 2
#define DIM_SQUARE_KERNEL 5
#define A_KERNEL {{0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5}}
#define POOLING_STRIDE 2
#define C0_NUMBER_OF_CHANNELS 6
#define C0_RESULT_SIDE_SIZE 14
#define FLOAT_MULTIPLIER 100000

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 1;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

// TODO: checar; teste apenas
// const int DIM_SQUARE_PADDED_IMAGE = C0_RESULT_SIDE_SIZE - DIM_INPUT_IMAGE_PADDING * 2;
// const int DIM_SQUARE_POOLING_RESULT = DIM_SQUARE_PADDED_IMAGE - DIM_INPUT_IMAGE_PADDING * 2 - 1;
#define DIM_SQUARE_PADDED_IMAGE 10
#define DIM_SQUARE_POOLING_RESULT 5

// TODO: checar se necessário.
typedef struct{
  float data[C0_RESULT_SIDE_SIZE][C0_RESULT_SIDE_SIZE];
} C0ChannelData;
C0ChannelData input_from_c0[C0_NUMBER_OF_CHANNELS];

// typedef struct{
//   int data[DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL];
// } KernelData;
// KernelData kernel[C0_NUMBER_OF_CHANNELS];

typedef struct{
  float data[DIM_SQUARE_PADDED_IMAGE * DIM_SQUARE_PADDED_IMAGE];
} ConvResult;
ConvResult conv_result[C0_NUMBER_OF_CHANNELS];

float pooling_result[DIM_SQUARE_POOLING_RESULT][DIM_SQUARE_POOLING_RESULT];
float kernel[C0_NUMBER_OF_CHANNELS][DIM_SQUARE_PADDED_IMAGE * DIM_SQUARE_PADDED_IMAGE] = A_KERNEL;

// will receive the message from a filter on msgInConv0;
Message msgInConv0;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutConv1;


float aSimpleReLu(float value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

int insertLine(int c0_channel, Message *content) {  // TODO: estimar perda de precisao
  Echo("insertLine() start");
  float tempInput;
  for (int i = 0; i < C0_RESULT_SIDE_SIZE; i++) {
    tempInput = (float) (content -> msg[8 + i]);
    input_from_c0[c0_channel].data[content -> msg[4]][i] = tempInput / FLOAT_MULTIPLIER;  // copies the payload to input_from_c0. The line reference comes from msg[4].
  }
  Echo("insertLine() end");
  return 0;
}

int acquireDataFromC0() {
  Echo("acquireDataFromC0() start");
  for (int lin = 0; lin < C0_RESULT_SIDE_SIZE; lin++) {
    Receive(&msgInConv0, fint_0_0);
    insertLine(0, &msgInConv0);

    Receive(&msgInConv0, fint_0_1);
    insertLine(1, &msgInConv0);

    Receive(&msgInConv0, fint_0_2);
    insertLine(2, &msgInConv0);

    Receive(&msgInConv0, fint_0_3);
    insertLine(3, &msgInConv0);

    Receive(&msgInConv0, fint_0_4);
    insertLine(4, &msgInConv0);

    Receive(&msgInConv0, fint_0_5);
    insertLine(5, &msgInConv0);
  }
  Echo("acquireDataFromC0() end");
  return 0;
}


int doConvolutions() {
  Echo("doConvolutions() start");
  for (int lin = 0; lin < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; lin++) {  // line, on input
    for (int col = 0; col < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; col++) {  // column, on input
      for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C0_NUMBER_OF_CHANNELS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
            // conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] = aSimpleReLu(input_from_c0[c].data[lin + j][col + k] * kernel[c].data[DIM_SQUARE_KERNEL * j + k]);
            conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] = aSimpleReLu(input_from_c0[c].data[lin + j][col + k] * kernel[c][DIM_SQUARE_KERNEL * j + k]);
          }
        }
      }
    }
  }
  Echo("doConvolutions() end");
  return 0;
}


int maxpooling() {  // TODO: checar
  Echo("maxpooling() start");
  float value_from_activation = 0;
  int poolingresult_lin = 0;
  int poolingresult_col = 0;

  for (int lin = DIM_INPUT_IMAGE_PADDING; lin <= DIM_SQUARE_PADDED_IMAGE; lin += POOLING_STRIDE){
    poolingresult_col = 0;
    for (int col = DIM_INPUT_IMAGE_PADDING; col <= DIM_SQUARE_PADDED_IMAGE; col += POOLING_STRIDE) {
      value_from_activation = 0;
      for (int j = 0; j < POOLING_STRIDE; j++) {
        for (int k = 0; k < POOLING_STRIDE; k++) {
          for (int c = 0; c < C0_NUMBER_OF_CHANNELS; c++) {
            if (conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] > value_from_activation) value_from_activation = conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k];  // TODO: REVISAR! valores negativos podem impactar aqui!
          }
        }
      }
      pooling_result[poolingresult_lin][poolingresult_col] = value_from_activation;
      poolingresult_col++;
    }
    poolingresult_lin++;
  }
  Echo("maxpooling() end");
  return 0;
}


int dispatchResultsToC2() {
  Echo("dispatchResultsToC2() start");
	msgOutConv1.msg[0] = IDENTIFIER_APP;  // App Identifier
	msgOutConv1.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
	msgOutConv1.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
	msgOutConv1.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

  // int tamanhoLadoPoolingResult = DIM_SQUARE_POOLING_RESULT;
  int tamanhoLadoPoolingResult = DIM_SQUARE_PADDED_IMAGE / POOLING_STRIDE;

	for (int lin = 0; lin < tamanhoLadoPoolingResult; lin++) {  // TODO: verificar!
		msgOutConv1.msg[4] = lin;  // the fifth byte will bring the result line number
		for (int col = 0; col < tamanhoLadoPoolingResult; col++) {  // TODO: verificar!
			msgOutConv1.msg[8 + col] = (int) (pooling_result[lin][col] * FLOAT_MULTIPLIER);
		}

  Send(&msgOutConv1, fint_2_0);


  }
  Echo("dispatchResultsToC2() end");
  return 0;
}


int main(void) {

    // clues to the log parser.
    Echo("A C1 member.");
    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));

    // populate kernel   // TODO: otimizar - seria mesmo necessario?
    // for (int c = 0; c < C0_NUMBER_OF_CHANNELS; c++) {
    //   for (int i = 0; i < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; i++) {
    //     kernel[c].data[i] = kernel_temp[c][i];
    //   }
    // }

    // TODO: REVISAR! (código legado)
    msgInConv0.length = (DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL + 1) + 8;  //  Data messages supplied from C0. "Plus 8" due message header.
    msgOutConv1.length = (C0_RESULT_SIDE_SIZE - DIM_SQUARE_KERNEL) + 8;  //  Data message containing the output. "Plus 8" due message header.

    // Starting...
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    acquireDataFromC0();
    doConvolutions();
    maxpooling();
    dispatchResultsToC2();

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
