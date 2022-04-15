/*
    filtroIntegrado_camadaC2.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
    Implements C%, as described in Lecun98.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

// TODO: acertar o script de montagem !
#define IDENTIFIER_CONVLAYER_FILTER #identifier_convlayer_filter#
// #define DIM_SQUARE_PADDED_IMAGE #dim_square_image#
// #define DIM_SQUARE_PADDED_IMAGE_PADDING #dim_square_image_padding#
// #define DIM_SQUARE_KERNEL #dim_square_kernel#
// #define A_KERNEL #a_serialized_kernel#   // TODO: desenvolvimento apenas! (1)
// #define C1_NUMBER_OF_CHANNELS #numberOfFilters#
// #define C1_RESULT_SIDE_SIZE #dimensionOfConv0ResultSide#

//TODO: desenvolvimento apenas! (1)
// #define IDENTIFIER_CONVLAYER_FILTER 1
#define DIM_SQUARE_PADDED_IMAGE 5
#define DIM_SQUARE_PADDED_IMAGE_PADDING 0
#define DIM_SQUARE_KERNEL 5
#define A_KERNEL {{3, 1, 2, 0, -1, 0, 5, 2, 3, 4, 6, 2, 1, 7, 9, 5, 1, 3, 7, 2, -1, -1, 0, 3, 4},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}}
#define C1_NUMBER_OF_CHANNELS 16
#define C1_RESULT_SIDE_SIZE 5

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 1;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

// TODO: checar se necessário.
typedef struct{
  int data[C1_RESULT_SIDE_SIZE][C1_RESULT_SIDE_SIZE];
} C1ChannelData;
C1ChannelData input_from_c1[C1_NUMBER_OF_CHANNELS];

// typedef struct{
//   int data[DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL];
// } KernelData;
// KernelData kernel[C1_NUMBER_OF_CHANNELS];


typedef struct{
  int data[DIM_SQUARE_PADDED_IMAGE * DIM_SQUARE_PADDED_IMAGE];
} ConvResult;
ConvResult conv_result[C1_NUMBER_OF_CHANNELS];

// will receive the message from a filter on msgInConv1;
Message msgInConv1;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutConv2;

// int kernel_temp[C1_NUMBER_OF_CHANNELS][DIM_SQUARE_PADDED_IMAGE * DIM_SQUARE_PADDED_IMAGE] = A_KERNEL;
int kernel[C1_NUMBER_OF_CHANNELS][DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL] = A_KERNEL;


int aSimpleReLu(int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

int insertLine(int c1_channel, Message *content) {
  for (int i = 0; i < C1_RESULT_SIDE_SIZE; i++) {
    // Echo("insertLine");  // TODO: remover; desenvolvimento apenas
    input_from_c1[c1_channel].data[content -> msg[4]][i] = content -> msg[8 + i];  // copies the payload to input_from_c1. The line reference comes from msg[4].
    // Echo("dado inserido:");  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(content -> msg[8 + i]));  // TODO: remover; desenvolvimento apenas
  }
  return 0;
}

int acquireDataFromC1() {
  // Echo("acquireDataFromC1");  // TODO: remover; desenvolvimento apenas
  for (int lin = 0; lin < C1_RESULT_SIDE_SIZE; lin++) {
    Receive(&msgInConv1, fint_1_0);
    insertLine(0, &msgInConv1);

    Receive(&msgInConv1, fint_1_1);
    insertLine(1, &msgInConv1);

    Receive(&msgInConv1, fint_1_2);
    insertLine(2, &msgInConv1);

    Receive(&msgInConv1, fint_1_3);
    insertLine(3, &msgInConv1);

    Receive(&msgInConv1, fint_1_4);
    insertLine(4, &msgInConv1);

    Receive(&msgInConv1, fint_1_5);
    insertLine(5, &msgInConv1);

    Receive(&msgInConv1, fint_1_6);
    insertLine(6, &msgInConv1);

    Receive(&msgInConv1, fint_1_7);
    insertLine(7, &msgInConv1);

    Receive(&msgInConv1, fint_1_8);
    insertLine(8, &msgInConv1);

    Receive(&msgInConv1, fint_1_9);
    insertLine(9, &msgInConv1);

    Receive(&msgInConv1, fint_1_10);
    insertLine(10, &msgInConv1);

    Receive(&msgInConv1, fint_1_11);
    insertLine(11, &msgInConv1);

    Receive(&msgInConv1, fint_1_12);
    insertLine(12, &msgInConv1);

    Receive(&msgInConv1, fint_1_13);
    insertLine(13, &msgInConv1);

    Receive(&msgInConv1, fint_1_14);
    insertLine(14, &msgInConv1);

    Receive(&msgInConv1, fint_1_15);
    insertLine(15, &msgInConv1);

    // Echo(itoa(lin));  // TODO: remover; desenvolvimento apenas

  }
  // Echo("acquireDataFromC1 DONE");  // TODO: remover; desenvolvimento apenas
  return 0;
}


int doConvolutions() {
  // Echo("doConvolutions");  // TODO: remover; desenvolvimento apenas
  for (int lin = 0; lin <= DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; lin++) {  // line, on input. In LeNet, the kernel will have the size of the input image.
    for (int col = 0; col <= DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; col++) {  // column, on input. In LeNet, the kernel will have the size of the input image.
      for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C1_NUMBER_OF_CHANNELS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
            // conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] = aSimpleReLu(input_from_c1[c].data[lin + j][col + k] * kernel[c].data[DIM_SQUARE_KERNEL * j + k]);
            conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] = aSimpleReLu(input_from_c1[c].data[lin + j][col + k] * kernel[c][DIM_SQUARE_KERNEL * j + k]);
            // Echo("kernel:");  // TODO: remover; desenvolvimento apenas
            // Echo(itoa(kernel[c][DIM_SQUARE_KERNEL * j + k]));  // TODO: remover; desenvolvimento apenas
            // Echo("input_from_c1:");  // TODO: remover; desenvolvimento apenas
            // Echo(itoa(input_from_c1[c].data[lin + j][col + k]));  // TODO: remover; desenvolvimento apenas

          }
        }
      }
    }
  }
  // Echo("doConvolutions DONE");  // TODO: remover; desenvolvimento apenas
  return 0;
}


int dispatchResultsToF6() {
  // Echo("dispatchResultsToF6");  // TODO: remover; desenvolvimento apenas
	msgOutConv2.msg[0] = IDENTIFIER_APP;  // App Identifier
	msgOutConv2.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
	msgOutConv2.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
	msgOutConv2.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

	for (int lin = 0; lin < DIM_SQUARE_KERNEL; lin++) {  // In LeNet, the convolution result has the size of the kernel, per channel
		msgOutConv2.msg[4] = lin;  // the fifth byte will bring the result line number
    // Echo("mensagem");  // TODO: remover; desenvolvimento apenas
		for (int col = 0; col < DIM_SQUARE_KERNEL; col++) {  // In LeNet, the convolution result has the size of the kernel, per channel
      for (int c = 0; c < C1_NUMBER_OF_CHANNELS; c++) {
        msgOutConv2.msg[8 + col] = conv_result[c].data[DIM_SQUARE_KERNEL * lin + col];  // In LeNet, the convolution result has the size of the kernel, per channel
        // Echo(itoa(msgOutConv2.msg[8 + col]));  // TODO: remover; desenvolvimento apenass
      }
		}

//#sending_messages_to_f6#

  }
  // Echo("dispatchResultsToF6 DONE");  // TODO: remover; desenvolvimento apenas
  return 0;
}


int main(void) {

    // clues to the log parser.
    Echo("A C2 member.");
    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));

    // populate kernel   // TODO: otimizar - seria mesmo necessario?
    // for (int c = 0; c < C1_NUMBER_OF_CHANNELS; c++) {
    //   for (int i = 0; i < DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL; i++) {
    //     kernel[c].data[i] = kernel_temp[c][i];
    //   }
    // }

    // TODO: REVISAR! (código legado)
    msgInConv1.length = (C1_RESULT_SIDE_SIZE - DIM_SQUARE_KERNEL + 1) + 8;  //  Data messages supplied from C0. "Plus 8" due message header.
    msgOutConv2.length = (C1_RESULT_SIDE_SIZE - DIM_SQUARE_KERNEL) + 8;  //  Data message containing the output. "Plus 8" due message header. NO SUBSAMPLING IN THIS LAYER!

    // Starting...
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    acquireDataFromC1();
    doConvolutions();
    dispatchResultsToF6();


    // Echo("DATA-END");  // TODO: para uso com a testbench; remover depois.
    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
