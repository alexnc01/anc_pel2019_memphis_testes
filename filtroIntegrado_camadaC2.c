/*
    filtroIntegrado_camadaC2.c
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
// #define C1_NUMBER_OF_CHANNELS #numberOfFilters#
// #define C1_RESULT_SIDE_SIZE #dimensionOfConv0ResultSide#

//TODO: desenvolvimento apenas! (1)
#define IDENTIFIER_CONVLAYER_FILTER 1
#define DIM_SQUARE_PADDED_IMAGE 10
#define DIM_SQUARE_PADDED_IMAGE_PADDING 2
#define DIM_SQUARE_KERNEL 5
#define A_SERIALIZED_KERNEL {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}}
#define POOLING_STRIDE 2
#define C1_NUMBER_OF_CHANNELS 16
#define C1_RESULT_SIDE_SIZE 5

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 1;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

// TODO: checar se necessário.
typedef struct{
  int data[C1_RESULT_SIDE_SIZE][C1_RESULT_SIDE_SIZE];
} C0ChannelData;
C0ChannelData input_from_c0[C1_NUMBER_OF_CHANNELS];

int kernel[C1_NUMBER_OF_CHANNELS][DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL];

int conv_result[C1_NUMBER_OF_CHANNELS][DIM_SQUARE_PADDED_IMAGE][DIM_SQUARE_PADDED_IMAGE];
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
  for (int i = 0; i < C1_RESULT_SIDE_SIZE; i++) {
    input_from_c0[c0_channel].data[content -> msg[4]][i] = content -> msg[8 + i];  // copies the payload to input_from_c0. The line reference comes from msg[4].
  }
  return 0;
}

int acquireDataFromC1() {
  for (int lin = 0; lin < C1_RESULT_SIDE_SIZE; lin++) {
    Receive(&msgInConv0, fint_1_0);
    insertLine(0, &msgInConv0);

    Receive(&msgInConv0, fint_1_1);
    insertLine(1, &msgInConv0);

    Receive(&msgInConv0, fint_1_2);
    insertLine(2, &msgInConv0);

    Receive(&msgInConv0, fint_1_3);
    insertLine(3, &msgInConv0);

    Receive(&msgInConv0, fint_1_4);
    insertLine(4, &msgInConv0);

    Receive(&msgInConv0, fint_1_5);
    insertLine(5, &msgInConv0);

    Receive(&msgInConv0, fint_1_6);
    insertLine(6, &msgInConv0);

    Receive(&msgInConv0, fint_1_7);
    insertLine(7, &msgInConv0);

    Receive(&msgInConv0, fint_1_8);
    insertLine(8, &msgInConv0);

    Receive(&msgInConv0, fint_1_9);
    insertLine(9, &msgInConv0);

    Receive(&msgInConv0, fint_1_10);
    insertLine(10, &msgInConv0);

    Receive(&msgInConv0, fint_1_11);
    insertLine(11, &msgInConv0);

    Receive(&msgInConv0, fint_1_12);
    insertLine(12, &msgInConv0);

    Receive(&msgInConv0, fint_1_13);
    insertLine(13, &msgInConv0);

    Receive(&msgInConv0, fint_1_14);
    insertLine(14, &msgInConv0);

    Receive(&msgInConv0, fint_1_15);
    insertLine(15, &msgInConv0);
  }
  return 0;
}


int doConvolutions() {
  for (int lin = 0; lin < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; lin++) {  // line, on input
    for (int col = 0; col < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; col++) {  // column, on input
      for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C1_NUMBER_OF_CHANNELS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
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
          for (int c = 0; c < C1_NUMBER_OF_CHANNELS; c++) {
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


int main(void) {

    // clues to the log parser.
    Echo("A C1 member.");
    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));

    // TODO: REVISAR! (código legado)
    msgInConv0.length = (DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL + 1) + 8;  //  Data messages supplied from C0. "Plus 8" due message header.
    msgOutConv1.length = (C1_RESULT_SIDE_SIZE - DIM_SQUARE_KERNEL) + 8;  //  Data message containing the output. "Plus 8" due message header.

    // Starting...
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    acquireDataFromC1();
    doConvolutions();
    maxpooling();
    // dispatchResultsToC2();


    // Echo("DATA-END");  // TODO: para uso com a testbench; remover depois.
    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
