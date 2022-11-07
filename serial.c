/*
    serial.c
    A serial version of the first convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/inputdata.h"
#include "./extra/functions.c"
#include "./extra/serial_weights.h"

#define SIZE_OF_RESULTS_VECTOR 128  // from the size limit of the Message structure payload

#define C1_NUMBER_OF_FILTERS 6
#define C3_NUMBER_OF_FILTERS 16
#define C5_NUMBER_OF_FILTERS 120
#define F6_NUMBER_OF_PERCEPTRONS 84
#define OUTPUT_NUMBER_OF_PERCEPTRONS 10

#define C1_DIM_SQUARE_KERNEL 5
#define C1_DIM_SQUARE_PADDED_IMAGE 32
#define C1_DIM_SQUARE_PADDED_IMAGE_PADDING 2
#define C1_DIM_SQUARE_POOLING 2
#define C1_MUL_DENOMINATOR 1
#define C1_MUL_NUMERATOR 1000000
#define C1_POOLING_STRIDE 2
#define C1_RESULT_SIDE_SIZE 14

#define C3_DIM_INPUT_IMAGE_PADDING 2
#define C3_DIM_SQUARE_KERNEL 5
#define C3_DIM_SQUARE_PADDED_IMAGE 10
#define C3_DIM_SQUARE_POOLING_RESULT 5
#define C3_MUL_DENOMINATOR 1
#define C3_MUL_NUMERATOR 100000
#define C3_POOLING_STRIDE 2
#define C3_RESULT_SIDE_SIZE 5
#define C3_RESULT_SIZE 1

#define C5_DIM_SQUARE_KERNEL 5
#define C5_DIM_SQUARE_PADDED_IMAGE 5
#define C5_DIM_SQUARE_PADDED_IMAGE_PADDING 0
#define C5_MUL_DENOMINATOR 1
#define C5_MUL_NUMERATOR 10000

#define F6_MUL_DENOMINATOR 1
#define F6_MUL_NUMERATOR 1000

#define OUTPUT_MUL_DENOMINATOR 1
#define OUTPUT_MUL_NUMERATOR 100


int j = 0, k = 0, index_image = 0, lin = 0, col = 0;  // TODO: melhorar, nao precisam ser globais
unsigned int c1_value_from_activation = 0;


// Intermediary structures, to receive data
int c1_conv_result[C1_NUMBER_OF_FILTERS][C1_DIM_SQUARE_PADDED_IMAGE][C1_DIM_SQUARE_PADDED_IMAGE];
int c1_pooling_result[C1_NUMBER_OF_FILTERS][(C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE][(C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2)/C1_POOLING_STRIDE];

int c3_conv_result[C3_NUMBER_OF_FILTERS][C3_DIM_SQUARE_PADDED_IMAGE * C3_DIM_SQUARE_PADDED_IMAGE];
int c3_pooling_result[C3_NUMBER_OF_FILTERS][C3_DIM_SQUARE_POOLING_RESULT][C3_DIM_SQUARE_POOLING_RESULT];

int c5_conv_result[C5_NUMBER_OF_FILTERS];

int f6_output[F6_NUMBER_OF_PERCEPTRONS];

int output_output[OUTPUT_NUMBER_OF_PERCEPTRONS];


// Functions.

int c1_kernel(int identifier_convlayer_filter) {
	int result = 0;
    for (lin = 0; lin < C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col < C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_KERNEL; col++) {
			result = 0;
            for (j = 0; j < C1_DIM_SQUARE_KERNEL; j++) {
                for (k = 0; k < C1_DIM_SQUARE_KERNEL; k++) {
                    index_image = (C1_DIM_SQUARE_PADDED_IMAGE * (lin + j)) + (col + k);
					result += aSimpleIntegerDivision(serialized_input_data[index_image] * C1_MUL_NUMERATOR, 1 * C1_MUL_DENOMINATOR, weights_C1[identifier_convlayer_filter][C1_DIM_SQUARE_KERNEL * j + k][0], weights_C1[identifier_convlayer_filter][C1_DIM_SQUARE_KERNEL * j + k][1]);
                }
            }
			c1_conv_result[identifier_convlayer_filter][lin][col] = aSimpleReLu(result + aSimpleIntegerDivision(1 * C1_MUL_NUMERATOR, 1 * C1_MUL_DENOMINATOR, bias_C1[identifier_convlayer_filter][0], bias_C1[identifier_convlayer_filter][1]));  // TODO: checar; neutraliza c1_bias muito pequenos
        }
    }
    return 0;
}

int c3_kernel(int identifier_convlayer_filter) {
  int result = 0;
  for (int lin = 0; lin < C3_DIM_SQUARE_PADDED_IMAGE - C3_DIM_SQUARE_KERNEL; lin++) {  // line, on input
    for (int col = 0; col < C3_DIM_SQUARE_PADDED_IMAGE - C3_DIM_SQUARE_KERNEL; col++) {  // column, on input
      for (int j = 0; j < C3_DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < C3_DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C1_NUMBER_OF_FILTERS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
            result += aSimpleIntegerDivision(c1_pooling_result[c][lin + j][col + k] * C3_MUL_NUMERATOR, 1 * C3_MUL_DENOMINATOR, *weights_C3[c][C3_DIM_SQUARE_KERNEL * j + k][0], *weights_C3[c][C3_DIM_SQUARE_KERNEL * j + k][1]);
          }
        }
      }
      c3_conv_result[identifier_convlayer_filter][C3_DIM_SQUARE_PADDED_IMAGE * lin + col] = aSimpleReLu(result + aSimpleIntegerDivision(1 * C3_MUL_NUMERATOR, 1 * C3_MUL_DENOMINATOR, bias_C3[identifier_convlayer_filter][0], bias_C3[identifier_convlayer_filter][1]));  // TODO: checar; neutraliza bias muito pequenos
    }
  }
  return 0;
}

int c5_kernel(int identifier_convlayer_filter) {
  int result = 0;
  for (int lin = 0; lin <= C5_DIM_SQUARE_PADDED_IMAGE - C5_DIM_SQUARE_KERNEL; lin++) {  // line, on input. In LeNet, the kernel will have the size of the input image.
    for (int col = 0; col <= C5_DIM_SQUARE_PADDED_IMAGE - C5_DIM_SQUARE_KERNEL; col++) {  // column, on input. In LeNet, the kernel will have the size of the input image.
      for (int j = 0; j < C5_DIM_SQUARE_KERNEL; j++) {  // line, on kernel
        for (int k = 0; k < C5_DIM_SQUARE_KERNEL; k++) {  // column, on kernel
          for (int c = 0; c < C3_NUMBER_OF_FILTERS; c++) {  // number of channels on C0, which determines the depth of kernel and the convolution data
            result += aSimpleIntegerDivision(c3_pooling_result[c][lin + j][col + k] * C5_MUL_NUMERATOR, 1 * C5_MUL_DENOMINATOR, *weights_C5[c][C5_DIM_SQUARE_KERNEL * j + k][0], *weights_C5[c][C5_DIM_SQUARE_KERNEL * j + k][1]);
          }
        }
      }
      c5_conv_result[identifier_convlayer_filter] = aSimpleReLu(result + aSimpleIntegerDivision(1 * C5_MUL_NUMERATOR, 1 * C5_MUL_DENOMINATOR, bias_C5[identifier_convlayer_filter][0], bias_C5[identifier_convlayer_filter][1]));  // TODO: checar; neutraliza bias muito pequenos
    }
  }
  return 0;
}



int c1_maxpooling(int identifier_convlayer_filter) {
	int poolingresult_lin = 0;
	int poolingresult_col = 0;
	for (lin = C1_DIM_SQUARE_PADDED_IMAGE_PADDING; lin <= C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2; lin += C1_POOLING_STRIDE) {
		poolingresult_col = 0;
		for (col = C1_DIM_SQUARE_PADDED_IMAGE_PADDING; col <= C1_DIM_SQUARE_PADDED_IMAGE - C1_DIM_SQUARE_PADDED_IMAGE_PADDING * 2; col += C1_POOLING_STRIDE) {
			c1_value_from_activation = 0;
			for (j = 0; j < C1_POOLING_STRIDE; j++) {
				for (k = 0; k < C1_POOLING_STRIDE; k++) {
					if (*c1_conv_result[lin + j][col + k] > c1_value_from_activation) c1_value_from_activation = *c1_conv_result[lin + j][col + k];  // TODO: REVISAR! valores negativos podem impactar aqui!
				}
			}
			c1_pooling_result[identifier_convlayer_filter][poolingresult_lin][poolingresult_col] = c1_value_from_activation;  // TODO: checar
			poolingresult_col++;
		}
		poolingresult_lin++;
	}
	return 0;
}

int c3_maxpooling(int identifier_convlayer_filter) {  // TODO: checar
  int value_from_activation = 0;
  int poolingresult_lin = 0;
  int poolingresult_col = 0;

  for (int lin = C3_DIM_INPUT_IMAGE_PADDING; lin <= C3_DIM_SQUARE_PADDED_IMAGE; lin += C3_POOLING_STRIDE){
    poolingresult_col = 0;
    for (int col = C3_DIM_INPUT_IMAGE_PADDING; col <= C3_DIM_SQUARE_PADDED_IMAGE; col += C3_POOLING_STRIDE) {
      value_from_activation = 0;
      for (int j = 0; j < C3_POOLING_STRIDE; j++) {
        for (int k = 0; k < C3_POOLING_STRIDE; k++) {
            if (c3_conv_result[identifier_convlayer_filter][C3_DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k] > value_from_activation) value_from_activation = c3_conv_result[identifier_convlayer_filter][C3_DIM_SQUARE_PADDED_IMAGE * (lin + j) + col + k];  // TODO: REVISAR! valores negativos podem impactar aqui!
        }
      }
      c3_pooling_result[identifier_convlayer_filter][poolingresult_lin][poolingresult_col] = value_from_activation;
      poolingresult_col++;
    }
    poolingresult_lin++;
  }
  return 0;
}

int f6_perceptron(int perceptron_number) {
  int result = 0;
  for (int i=0; i < C5_NUMBER_OF_FILTERS; i++) {
    // Echo(itoa(GetTick()));  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(perceptron_number));  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(i));  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(weights_F6[perceptron_number][i][0]));  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(weights_F6[perceptron_number][i][1]));  // TODO: remover; desenvolvimento apenas
    // Echo(itoa(c5_conv_result[i]));  // TODO: remover; desenvolvimento apenas
    result += aSimpleIntegerDivision(c5_conv_result[i] * F6_MUL_NUMERATOR, 1 * F6_MUL_DENOMINATOR, weights_F6[perceptron_number][i][0], weights_F6[perceptron_number][i][1]);
  }
  result = aSimpleReLu(result + aSimpleIntegerDivision(1 * F6_MUL_NUMERATOR, 1 * F6_MUL_DENOMINATOR, bias_F6[perceptron_number][0], bias_F6[perceptron_number][1]));  // TODO: checar; neutraliza bias muito pequenos
  f6_output[perceptron_number] = result;
  return 0;
}

 int output_perceptron(int perceptron_number) {
   int result = 0;
   for (int i=0; i < F6_NUMBER_OF_PERCEPTRONS; i++) {
     result += aSimpleIntegerDivision(f6_output[i] * OUTPUT_MUL_NUMERATOR, 1 * OUTPUT_MUL_DENOMINATOR, weights_OUTPUT[perceptron_number][i][0], weights_OUTPUT[perceptron_number][i][1]);
   }
   result = aSimpleReLu(result + aSimpleIntegerDivision(1 * OUTPUT_MUL_NUMERATOR, 1 * OUTPUT_MUL_DENOMINATOR, bias_OUTPUT[perceptron_number][0], bias_OUTPUT[perceptron_number][1]));  // TODO: checar; neutraliza bias muito pequenos
   output_output[perceptron_number] = result;
   return result;
 }



int c1s2() {
    Echo("C1S2.");
    Echo("SETTING-SAIL");
    // Echo(itoa(GetTick()));

    for (int identifier_convlayer_filter = 0; identifier_convlayer_filter < C1_NUMBER_OF_FILTERS; identifier_convlayer_filter++) {
        Echo("C1");
        Echo(itoa(GetTick()));
        c1_kernel(identifier_convlayer_filter);
        Echo(itoa(GetTick()));
        
        Echo("S2");
        Echo(itoa(GetTick()));
        c1_maxpooling(identifier_convlayer_filter);
        Echo(itoa(GetTick()));
    }

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));
    return 0;
}

int c3s4() {
    Echo("C3S4.");
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    for (int identifier_convlayer_filter = 0; identifier_convlayer_filter < C3_NUMBER_OF_FILTERS; identifier_convlayer_filter++) {
        Echo("C3");
        Echo(itoa(GetTick()));
        c3_kernel(identifier_convlayer_filter);
        Echo(itoa(GetTick()));
        
        Echo("S4");
        Echo(itoa(GetTick()));
        c3_maxpooling(identifier_convlayer_filter);
        Echo(itoa(GetTick()));
    }

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));
    return 0;
}

int c5() {
    Echo("C5.");
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    for (int identifier_filter = 0; identifier_filter < C5_NUMBER_OF_FILTERS; identifier_filter++) {
        Echo("C5");
        Echo(itoa(GetTick()));
        c5_kernel(identifier_filter);
        Echo(itoa(GetTick()));
    }

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));
    return 0;
}

int f6() {
    Echo("F6.");
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    for (int identifier_perceptron = 0; identifier_perceptron < F6_NUMBER_OF_PERCEPTRONS; identifier_perceptron++) {
        Echo("F6");
        Echo(itoa(GetTick()));
        f6_perceptron(identifier_perceptron);
        Echo(itoa(GetTick()));
    }
    
    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));
    return 0;
}

int output() {
    int greatestResult;
    int result;
    int perceptronThatHasTheBestResult = 0;

    Echo("OUTPUT.");
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));

    // initialize 'result' with the value from the first Perceptron.
    result = output_perceptron(0);
    greatestResult = result;

    for (int identifier_perceptron = 0; identifier_perceptron < OUTPUT_NUMBER_OF_PERCEPTRONS; identifier_perceptron++) {
        result = output_perceptron(identifier_perceptron);
        Echo(itoa(result));
        if (result > greatestResult) {
            greatestResult = result;
            perceptronThatHasTheBestResult = identifier_perceptron;
        }
    }

    Echo("FINISHING-HERE");
    Echo(itoa(GetTick()));
    return perceptronThatHasTheBestResult;
}


int main() {
    int classe = 0;

    Echo("STARTING-EVERYTHING");
    Echo(itoa(GetTick()));

    invertInput();

    Echo("C1S2-START");
    Echo(itoa(GetTick()));
    c1s2();
    Echo("C1S2-END");
    Echo(itoa(GetTick()));
    
    
    Echo("C3S4-START");
    Echo(itoa(GetTick())); 
    c3s4();
    Echo("C3S4-END");
    Echo(itoa(GetTick())); 

    Echo("C5-START");
    Echo(itoa(GetTick())); 
    c5();
    Echo("C5-END");
    Echo(itoa(GetTick())); 

    Echo("F6-START");
    Echo(itoa(GetTick())); 
    f6();
    Echo("F6-END");
    Echo(itoa(GetTick()));     

    Echo("OUTPUT-START");
    Echo(itoa(GetTick())); 
    classe = output();
    Echo("OUTPUT-END");
    Echo(itoa(GetTick())); 

    Echo("Classe:");
    Echo(itoa(classe));
    
    Echo("FINISHING-EVERYTHING");
    Echo(itoa(GetTick()));
    exit();
}

