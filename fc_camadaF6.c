/*
    fc_camadaF6.c
    An implementation of LeNet's fully-connected F6 layer..
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/functions.c"
#include "./extra/weights/#weights_file#"

#define F6_NUMBER_OF_PERCEPTRONS_PER_TASK 14
#define C5_NUMBER_OF_CHANNELS_PER_TASK 1
#define C5_OUTPUT_SIZE 120
#define IDENTIFIER_LAYER 6
#define IDENTIFIER_LAYER_TASK #identifier_layer_task#
#define MSGTYPE_ISDATA 1
#define MUL_NUMERATOR 1000
#define MUL_DENOMINATOR 1


int input_from_c5[C5_OUTPUT_SIZE];
int output_from_f6[F6_NUMBER_OF_PERCEPTRONS_PER_TASK];
int weights[F6_NUMBER_OF_PERCEPTRONS_PER_TASK][C5_OUTPUT_SIZE][2] = WEIGHTS;
int bias[F6_NUMBER_OF_PERCEPTRONS_PER_TASK][2] = BIAS;

// will receive the message from a filter on msgInConv2;
Message msgInC5;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutOUTPUT;


int insertValue(int c5_channel, Message *content) {
  input_from_c5[c5_channel] = content -> msg[8];
  return 0;
}

int aPerceptron(int perceptron_number) {
  int result = 0;
  Echo("F6-ASINGLEPERCEPTRON-START");
  Echo(itoa(GetTick()));  
  for (int i=0; i < C5_OUTPUT_SIZE; i++) {
    result += aSimpleIntegerDivision(input_from_c5[i] * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, weights[perceptron_number][i][0], weights[perceptron_number][i][1]);
  }
  result = aSimpleReLu(result + aSimpleIntegerDivision(1 * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, bias[perceptron_number][0], bias[perceptron_number][1]));  // TODO: checar; neutraliza bias muito pequenos
  output_from_f6[perceptron_number] = result;
  // Echo(itoa(output_from_f6[perceptron_number]));  // TODO: remover; desenvolvimento apenas
  return 0;
}

int doComputations() {
  for (int perceptron_number = 0; perceptron_number < F6_NUMBER_OF_PERCEPTRONS_PER_TASK; perceptron_number++) {
    aPerceptron(perceptron_number);
  }
  Echo("F6-ASINGLEPERCEPTRON-END");
  Echo(itoa(GetTick()));  
  return 0;
}


int acquireDataFromC5() {

#acquire_data_from_c5#

    // Echo("Dados adquiridos de C5.");  // TODO: remover; desenvolvimento apenas
    return 0;

}


int dispatchResultsToOUTPUT() {

  msgOutOUTPUT.msg[1] = IDENTIFIER_LAYER;  // Convolutional Layer Identifier
  msgOutOUTPUT.msg[2] = IDENTIFIER_LAYER_TASK;  // Convolutional Layer Filter Identifier
  msgOutOUTPUT.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

  for (int perceptron_number = 0; perceptron_number < F6_NUMBER_OF_PERCEPTRONS_PER_TASK; perceptron_number++) {
    msgOutOUTPUT.msg[8 + perceptron_number] = output_from_f6[perceptron_number];
  }  //TODO: se o resultado fosse depositado diretamente no payload da mensagem, esse loop seria desnecessario

  Send(&msgOutOUTPUT, out_0);  // send a line to the next stage

	// Echo("Dados despachados para OUTPUT.");  // TODO: remover; desenvolvimento apenas
  return 0;

}


int main(void) {

  // clues to the log parser.
  Echo("A F6 member.");
  // Echo("Running filter #");
  // Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));

  // TODO: REVISAR! (código legado)
  msgInC5.length = C5_NUMBER_OF_CHANNELS_PER_TASK + 8;  //  Data messages supplied from C0. "Plus 8" due message header.
  msgOutOUTPUT.length = F6_NUMBER_OF_PERCEPTRONS_PER_TASK + 8;  //  Data message containing the output. "Plus 8" due message header. NO SUBSAMPLING IN THIS LAYER!

  // Starting...
  Echo("SETTING-SAIL");
  Echo(itoa(GetTick()));

  Echo("F6-ACQUIRERESULTS-START");
  Echo(itoa(GetTick()));   
  acquireDataFromC5();
  Echo("F6-ACQUIRERESULTS-END");
  Echo(itoa(GetTick()));   

  Echo("F6-PERCEPTRONS-START");
  Echo(itoa(GetTick()));   
  doComputations();
  Echo("F6-PERCEPTRONS-END");
  Echo(itoa(GetTick()));  
	
  Echo("F6-DISPATCHRESULTS-START");
  Echo(itoa(GetTick()));  
  dispatchResultsToOUTPUT();
  Echo("F6-DISPATCHRESULTS-END");
  Echo(itoa(GetTick()));  
  
  // Finishing...
  Echo("FINISHING-HERE");
  Echo(itoa(GetTick()));

  exit();

}
