/*
    filtroIntegrado_camadaC1.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
*/


// TODO: checar se necessário.
typedef struct{
  int data[C1_RESULT_SIDE_SIZE][C1_RESULT_SIDE_SIZE];
} C0ChannelData;
C0ChannelData input_from_c0[C1_NUMBER_OF_FILTERS];

typedef struct{
  int data[C3_DIM_SQUARE_PADDED_IMAGE * C3_DIM_SQUARE_PADDED_IMAGE];
} ConvResult;
ConvResult conv_result;

int pooling_result[C3_DIM_SQUARE_POOLING_RESULT][C3_DIM_SQUARE_POOLING_RESULT];
int kernel[C1_NUMBER_OF_FILTERS][C3_DIM_SQUARE_PADDED_IMAGE * C3_DIM_SQUARE_PADDED_IMAGE][2] = WEIGHTS;
int bias[2] = BIAS;

// will receive the message from a filter on msgInConv0;
Message msgInConv0;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutConv1;


int insertLine(int c0_channel, Message *content) {
  // Echo("insertLine()");  // TODO: remover; desenvolvimento apenas
  for (int i = 0; i < C0_RESULT_SIDE_SIZE; i++) {
    input_from_c0[c0_channel].data[content -> msg[4]][i] = content -> msg[8 + i];  // copies the payload to input_from_c0. The line reference comes from msg[4].
    // Echo(itoa(input_from_c0[c0_channel].data[content -> msg[4]][i]));  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(content -> msg[8 + i]));  // TODO: remover; desenvolvimento apenas
  }
  return 0;
}

int acquireDataFromC0() {
  // Echo("acquireDataFromC0()");  // TODO: remover; desenvolvimento apenas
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
  // Echo("doConvolutions()");  // TODO: remover; desenvolvimento apenas
  int result = 0;
  for (int lin = 0; lin < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; lin++) {  // line, on input
    for (int col = 0; col < DIM_SQUARE_PADDED_IMAGE - DIM_SQUARE_KERNEL; col++) {  // column, on input
      for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C0_NUMBER_OF_CHANNELS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
            result += aSimpleIntegerDivision(input_from_c0[c].data[lin + j][col + k] * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, kernel[c][DIM_SQUARE_KERNEL * j + k][0], kernel[c][DIM_SQUARE_KERNEL * j + k][1]);
            // Echo("result:");  // TODO: remover; desenvolvimento apenas
            // Echo(itoa(result));  // TODO: remover; desenvolvimento apenas
            // Echo(itoa(input_from_c0[c].data[lin + j][col + k]));  // TODO: remover; desenvolvimento apenas
            // Echo(itoa(kernel[c][DIM_SQUARE_KERNEL * j + k]));  // TODO: remover; desenvolvimento apenas
          }
        }
      }
      // Echo("conv_result:");  // TODO: remover; desenvolvimento apenas
      conv_result.data[DIM_SQUARE_PADDED_IMAGE * lin + col] = aSimpleReLu(result + aSimpleIntegerDivision(1 * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, bias[0], bias[1]));  // TODO: checar; neutraliza bias muito pequenos
      // Echo(itoa(conv_result.data[DIM_SQUARE_PADDED_IMAGE * lin + col]));  // TODO: desenvolvimento apenas; remover depois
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
            if (conv_result.data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] > value_from_activation) value_from_activation = conv_result.data[DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k];  // TODO: REVISAR! valores negativos podem impactar aqui!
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

#sending_messages_to_c2#

  }
  // Echo("dispatchResultsToC2 DONE");  // TODO: remover; desenvolvimento apenas
  return 0;
}

// TODO: desnecessário
int dispatchResultsToC3(int identifier_convlayer_filter) {

	int poolingresult_lin = 0;
	int poolingresult_col = 0;

	for (lin = 0; lin < (C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE; lin++) {
		c1_msgOutAtivPool[identifier_convlayer_filter][4] = poolingresult_lin;  // the fifth byte will bring the result line number
		poolingresult_col = 0;
		for (col = 0; col < (C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE; col++) {
			c1_msgOutAtivPool[identifier_convlayer_filter][8 + poolingresult_col] = c1_pooling_result[identifier_convlayer_filter][poolingresult_lin][poolingresult_col];
			poolingresult_col++;
		}
		poolingresult_lin++;
	}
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


    Echo("DATA-END");  // TODO: para uso com a testbench; remover depois.
    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));

    exit();

}
