/*
    fc_output.c
    An implementation of LeNet's fully-connected output layer..
*/


#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/functions.c"
#include "./extra/weights/OUTPUT_0.h"

#define OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK 10
#define F6_OUTPUT_SIZE 84
#define F6_NUMBER_OF_PERCEPTRONS_PER_TASK 14
#define MUL_NUMERATOR 100
#define MUL_DENOMINATOR 1


 int input_from_f6[F6_OUTPUT_SIZE];
 int output_from_OUTPUT[OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK];
 int weights[OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK][F6_OUTPUT_SIZE][2] = WEIGHTS;
 int bias[OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK][2] = BIAS;

 // will receive the message from a filter on msgInConv1;
 Message msgInF6;

 // will port the message for sending to a next stage of the net; will keep a single line of results.
 Message msgOutOUTPUT;


 int insertValue(int f6_channel, Message *content) {
   for (int i = 0; i < F6_NUMBER_OF_PERCEPTRONS_PER_TASK; i++) {
     input_from_f6[f6_channel * F6_NUMBER_OF_PERCEPTRONS_PER_TASK + i] = content -> msg[8 + i];
     // Echo(itoa(input_from_f6[f6_channel * F6_NUMBER_OF_PERCEPTRONS_PER_TASK + i]));  // TODO: remover; desenvolvimento apenas
   }
   return 0;
 }


 int aPerceptron(int perceptron_number) {
   int result = 0;
   Echo("OUTPUT-ASINGLEPERCEPTRON-START");
   Echo(itoa(GetTick())); 
   for (int i=0; i < F6_OUTPUT_SIZE; i++) {
     result += aSimpleIntegerDivision(input_from_f6[i] * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, weights[perceptron_number][i][0], weights[perceptron_number][i][1]);
   }
   result = aSimpleReLu(result + aSimpleIntegerDivision(1 * MUL_NUMERATOR, 1 * MUL_DENOMINATOR, bias[perceptron_number][0], bias[perceptron_number][1]));  // TODO: checar; neutraliza bias muito pequenos
   output_from_OUTPUT[perceptron_number] = result;
   // Echo(itoa(output_from_OUTPUT[perceptron_number]));  // TODO: remover; desenvolvimento apenas
   Echo("OUTPUT-ASINGLEPERCEPTRON-END");
   Echo(itoa(GetTick())); 
   return result;
 }


 int acquireDataFromF6() {

  Receive(&msgInF6, f6_0);
  insertValue(0, &msgInF6);

  Receive(&msgInF6, f6_1);
  insertValue(1, &msgInF6);

  Receive(&msgInF6, f6_2);
  insertValue(2, &msgInF6);

  Receive(&msgInF6, f6_3);
  insertValue(3, &msgInF6);

  Receive(&msgInF6, f6_4);
  insertValue(4, &msgInF6);

  Receive(&msgInF6, f6_5);
  insertValue(5, &msgInF6);



  return 0;

 }

int doComputations() {
  int greatestResult;
  int result;
  int perceptronThatHasTheBestResult = 0;
  
  // initialize 'result' with the value from the first Perceptron.
  
  result = aPerceptron(0);
  greatestResult = result;
  
  for (int perceptron_number = 1; perceptron_number < OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK; perceptron_number++) {
    result = aPerceptron(perceptron_number);
    if (result > greatestResult) {
      greatestResult = result;
      perceptronThatHasTheBestResult = perceptron_number;
    }
  }
  return perceptronThatHasTheBestResult;
}


 int main(void) {

     // clues to the log parser.
     Echo("An OUTPUT member.");
     // Echo("Running filter #");
     // Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));

    int result = 0;

     msgInF6.length = F6_OUTPUT_SIZE/F6_NUMBER_OF_PERCEPTRONS_PER_TASK + 8;  //  Data messages supplied from F6. "Plus 8" due message header.
     msgOutOUTPUT.length = OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK + 8;  // TODO: talvez nem seja usado.

     // Starting...
     Echo("SETTING-SAIL");
     Echo(itoa(GetTick()));

     Echo("OUTPUT-ACQUIREDATA-START");
     Echo(itoa(GetTick()));  
     acquireDataFromF6();
     Echo("OUTPUT-ACQUIREDATA-END");
     Echo(itoa(GetTick())); 


     Echo("OUTPUT-PERCEPTRONS-START");
     Echo(itoa(GetTick())); 
     result = doComputations();
     Echo("Classe:");
     Echo(itoa(result));
     Echo("OUTPUT-PERCEPTRONS-END");
     Echo(itoa(GetTick())); 

     // Finishing...
     Echo("FINISHING-HERE");
     Echo(itoa(GetTick()));

     exit();

 }
