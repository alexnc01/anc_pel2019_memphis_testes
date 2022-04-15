/*
    filtroIntegrado_camadaC1.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

// TODO: acertar o script de montagem !
#define IDENTIFIER_CONVLAYER_FILTER 12
// #define DIM_SQUARE_PADDED_IMAGE 32
// #define DIM_SQUARE_PADDED_IMAGE_PADDING 2
// #define DIM_SQUARE_KERNEL 5
// #define A_KERNEL {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}   // TODO: desenvolvimento apenas! (1)
// #define POOLING_STRIDE 2
// #define C0_NUMBER_OF_CHANNELS #numberOfFilters#
// #define C0_RESULT_SIDE_SIZE #dimensionOfConv0ResultSide#

//TODO: desenvolvimento apenas! (1)
// #define IDENTIFIER_CONVLAYER_FILTER 1
#define DIM_INPUT_IMAGE_PADDING 2
#define DIM_SQUARE_KERNEL 5
#define A_KERNEL {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}}
#define POOLING_STRIDE 2
#define C0_NUMBER_OF_CHANNELS 6
#define C0_RESULT_SIDE_SIZE 14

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
  int data[C0_RESULT_SIDE_SIZE][C0_RESULT_SIDE_SIZE];
} C0ChannelData;
C0ChannelData input_from_c0[C0_NUMBER_OF_CHANNELS];

// typedef struct{
//   int data[DIM_SQUARE_KERNEL * DIM_SQUARE_KERNEL];
// } KernelData;
// KernelData kernel[C0_NUMBER_OF_CHANNELS];

typedef struct{
  int data[DIM_SQUARE_PADDED_IMAGE * DIM_SQUARE_PADDED_IMAGE];
} ConvResult;
ConvResult conv_result[C0_NUMBER_OF_CHANNELS];

int pooling_result[DIM_SQUARE_POOLING_RESULT][DIM_SQUARE_POOLING_RESULT];
// int kernel_temp[C0_NUMBER_OF_CHANNELS][DIM_SQUARE_PADDED_IMAGE * DIM_SQUARE_PADDED_IMAGE] = A_KERNEL;
int kernel[C0_NUMBER_OF_CHANNELS][DIM_SQUARE_PADDED_IMAGE * DIM_SQUARE_PADDED_IMAGE] = A_KERNEL;

// will receive the message from a filter on msgInConv0;
Message msgInConv0;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutConv1;


int aSimpleReLu(int value) {
	// A simple ReLu
  // Echo("aSimpleReLu input");  // TODO: remover; desenvolvimento apenas
  // Echo(itoa(value));  // TODO: remover; desenvolvimento apenas
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

int insertLine(int c0_channel, Message *content) {
  // Echo("insertLine");  // TODO: remover; desenvolvimento apenas
  // Echo("canalC0");  // TODO: remover; desenvolvimento apenas
  // Echo(itoa(c0_channel));  // TODO: remover; desenvolvimento apenas
  for (int i = 0; i < C0_RESULT_SIDE_SIZE; i++) {
    input_from_c0[c0_channel].data[content -> msg[4]][i] = content -> msg[8 + i];  // copies the payload to input_from_c0. The line reference comes from msg[4].
    // Echo("coluna");  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(i));  // TODO: remover; desenvolvimento apenas
    // Echo("linha");  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(content -> msg[4]));  // TODO: remover; desenvolvimento apenas
    // Echo("valor inserido");  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(content -> msg[8 + i]));  // TODO: remover; desenvolvimento apenas
  }
  // Echo("insertLine DONE");  // TODO: remover; desenvolvimento apenas
  return 0;
}

int acquireDataFromC0() {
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
  return 0;
}


int doConvolutions() {
  // Echo("doConvolutions");  // TODO: remover; desenvolvimento apenas
  for (int lin = 0; lin < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; lin++) {  // line, on input
    for (int col = 0; col < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; col++) {  // column, on input
      for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C0_NUMBER_OF_CHANNELS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
            // Echo("dadoOperado");  // TODO: remover; desenvolvimento apenas
            // Echo(itoa(input_from_c0[c].data[lin + j][col + k]));  // TODO: remover; desenvolvimento apenas.
            // Echo("valorKernel");  // TODO: remover; desenvolvimento apenas
            // Echo(itoa(kernel[c][DIM_SQUARE_KERNEL * j + k]));  // TODO: remover; desenvolvimento apenas.
            // conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] = aSimpleReLu(input_from_c0[c].data[lin + j][col + k] * kernel[c].data[DIM_SQUARE_KERNEL * j + k]);
            conv_result[c].data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] = aSimpleReLu(input_from_c0[c].data[lin + j][col + k] * kernel[c][DIM_SQUARE_KERNEL * j + k]);
          }
        }
      }
    }
  }
  // Echo("doConvolutions DONE");  // TODO: remover; desenvolvimento apenas
  return 0;
}


int maxpooling() {  // TODO: checar
  // Echo("maxpooling");  // TODO: remover; desenvolvimento apenas
  int value_from_activation = 0;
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
      // Echo("resultado maxpooling");  // TODO: remover; desenvolvimento apenas
      // Echo(itoa(value_from_activation));  // TODO: desenvolvimento apenas; remover
    }
    poolingresult_lin++;
  }
  // Echo("maxpooling DONE");  // TODO: remover; desenvolvimento apenas
  return 0;
}


int dispatchResultsToC2() {
  // Echo("dispatchResultsToC2");  // TODO: remover; desenvolvimento apenas

	msgOutConv1.msg[0] = IDENTIFIER_APP;  // App Identifier
	msgOutConv1.msg[1] = IDENTIFIER_CONVLAYER;  // Convolutional Layer Identifier
	msgOutConv1.msg[2] = IDENTIFIER_CONVLAYER_FILTER;  // Convolutional Layer Filter Identifier
	msgOutConv1.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

  // int tamanhoLadoPoolingResult = DIM_SQUARE_POOLING_RESULT;
  int tamanhoLadoPoolingResult = DIM_SQUARE_PADDED_IMAGE / POOLING_STRIDE;

	for (int lin = 0; lin < tamanhoLadoPoolingResult; lin++) {  // TODO: verificar!
		msgOutConv1.msg[4] = lin;  // the fifth byte will bring the result line number
    // Echo("linha");  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(lin));  // TODO: remover; desenvolvimento apenas
    // Echo("mensagem");  // TODO: remover; desenvolvimento apenas
		for (int col = 0; col < tamanhoLadoPoolingResult; col++) {  // TODO: verificar!
			msgOutConv1.msg[8 + col] = pooling_result[lin][col];
      // Echo("adicionado a mensagem");  // TODO: remover; desenvolvimento apenas
			// Echo(itoa(msgOutConv1.msg[8 + col]));  // TODO: remover; desenvolvimento apenas
		}

  Send(&msgOutConv1, fint_2_0);
  Send(&msgOutConv1, fint_2_1);
  Send(&msgOutConv1, fint_2_2);
  Send(&msgOutConv1, fint_2_3);
  Send(&msgOutConv1, fint_2_4);
  Send(&msgOutConv1, fint_2_5);
  Send(&msgOutConv1, fint_2_6);
  Send(&msgOutConv1, fint_2_7);
  Send(&msgOutConv1, fint_2_8);
  Send(&msgOutConv1, fint_2_9);
  Send(&msgOutConv1, fint_2_10);
  Send(&msgOutConv1, fint_2_11);
  Send(&msgOutConv1, fint_2_12);
  Send(&msgOutConv1, fint_2_13);
  Send(&msgOutConv1, fint_2_14);
  Send(&msgOutConv1, fint_2_15);
  Send(&msgOutConv1, fint_2_16);
  Send(&msgOutConv1, fint_2_17);
  Send(&msgOutConv1, fint_2_18);
  Send(&msgOutConv1, fint_2_19);
  Send(&msgOutConv1, fint_2_20);
  Send(&msgOutConv1, fint_2_21);
  Send(&msgOutConv1, fint_2_22);
  Send(&msgOutConv1, fint_2_23);
  Send(&msgOutConv1, fint_2_24);
  Send(&msgOutConv1, fint_2_25);
  Send(&msgOutConv1, fint_2_26);
  Send(&msgOutConv1, fint_2_27);
  Send(&msgOutConv1, fint_2_28);
  Send(&msgOutConv1, fint_2_29);
  Send(&msgOutConv1, fint_2_30);
  Send(&msgOutConv1, fint_2_31);
  Send(&msgOutConv1, fint_2_32);
  Send(&msgOutConv1, fint_2_33);
  Send(&msgOutConv1, fint_2_34);
  Send(&msgOutConv1, fint_2_35);
  Send(&msgOutConv1, fint_2_36);
  Send(&msgOutConv1, fint_2_37);
  Send(&msgOutConv1, fint_2_38);
  Send(&msgOutConv1, fint_2_39);
  Send(&msgOutConv1, fint_2_40);
  Send(&msgOutConv1, fint_2_41);
  Send(&msgOutConv1, fint_2_42);
  Send(&msgOutConv1, fint_2_43);
  Send(&msgOutConv1, fint_2_44);
  Send(&msgOutConv1, fint_2_45);
  Send(&msgOutConv1, fint_2_46);
  Send(&msgOutConv1, fint_2_47);
  Send(&msgOutConv1, fint_2_48);
  Send(&msgOutConv1, fint_2_49);
  Send(&msgOutConv1, fint_2_50);
  Send(&msgOutConv1, fint_2_51);
  Send(&msgOutConv1, fint_2_52);
  Send(&msgOutConv1, fint_2_53);
  Send(&msgOutConv1, fint_2_54);
  Send(&msgOutConv1, fint_2_55);
  Send(&msgOutConv1, fint_2_56);
  Send(&msgOutConv1, fint_2_57);
  Send(&msgOutConv1, fint_2_58);
  Send(&msgOutConv1, fint_2_59);
  Send(&msgOutConv1, fint_2_60);
  Send(&msgOutConv1, fint_2_61);
  Send(&msgOutConv1, fint_2_62);
  Send(&msgOutConv1, fint_2_63);
  Send(&msgOutConv1, fint_2_64);
  Send(&msgOutConv1, fint_2_65);
  Send(&msgOutConv1, fint_2_66);
  Send(&msgOutConv1, fint_2_67);
  Send(&msgOutConv1, fint_2_68);
  Send(&msgOutConv1, fint_2_69);
  Send(&msgOutConv1, fint_2_70);
  Send(&msgOutConv1, fint_2_71);
  Send(&msgOutConv1, fint_2_72);
  Send(&msgOutConv1, fint_2_73);
  Send(&msgOutConv1, fint_2_74);
  Send(&msgOutConv1, fint_2_75);
  Send(&msgOutConv1, fint_2_76);
  Send(&msgOutConv1, fint_2_77);
  Send(&msgOutConv1, fint_2_78);
  Send(&msgOutConv1, fint_2_79);
  Send(&msgOutConv1, fint_2_80);
  Send(&msgOutConv1, fint_2_81);
  Send(&msgOutConv1, fint_2_82);
  Send(&msgOutConv1, fint_2_83);
  Send(&msgOutConv1, fint_2_84);
  Send(&msgOutConv1, fint_2_85);
  Send(&msgOutConv1, fint_2_86);
  Send(&msgOutConv1, fint_2_87);
  Send(&msgOutConv1, fint_2_88);
  Send(&msgOutConv1, fint_2_89);
  Send(&msgOutConv1, fint_2_90);
  Send(&msgOutConv1, fint_2_91);
  Send(&msgOutConv1, fint_2_92);
  Send(&msgOutConv1, fint_2_93);
  Send(&msgOutConv1, fint_2_94);
  Send(&msgOutConv1, fint_2_95);
  Send(&msgOutConv1, fint_2_96);
  Send(&msgOutConv1, fint_2_97);
  Send(&msgOutConv1, fint_2_98);
  Send(&msgOutConv1, fint_2_99);
  Send(&msgOutConv1, fint_2_100);
  Send(&msgOutConv1, fint_2_101);
  Send(&msgOutConv1, fint_2_102);
  Send(&msgOutConv1, fint_2_103);
  Send(&msgOutConv1, fint_2_104);
  Send(&msgOutConv1, fint_2_105);
  Send(&msgOutConv1, fint_2_106);
  Send(&msgOutConv1, fint_2_107);
  Send(&msgOutConv1, fint_2_108);
  Send(&msgOutConv1, fint_2_109);
  Send(&msgOutConv1, fint_2_110);
  Send(&msgOutConv1, fint_2_111);
  Send(&msgOutConv1, fint_2_112);
  Send(&msgOutConv1, fint_2_113);
  Send(&msgOutConv1, fint_2_114);
  Send(&msgOutConv1, fint_2_115);
  Send(&msgOutConv1, fint_2_116);
  Send(&msgOutConv1, fint_2_117);
  Send(&msgOutConv1, fint_2_118);
  Send(&msgOutConv1, fint_2_119);


  }
  // Echo("dispatchResultsToC2 DONE");  // TODO: remover; desenvolvimento apenas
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

    // TODO; Implementar a populacao do kernel!

    // Starting...
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    acquireDataFromC0();
    doConvolutions();
    maxpooling();
    dispatchResultsToC2();


    // Echo("DATA-END");  // TODO: para uso com a testbench; remover depois.
    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
