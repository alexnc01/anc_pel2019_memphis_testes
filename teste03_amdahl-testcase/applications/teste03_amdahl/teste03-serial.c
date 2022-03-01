/*
    teste03-serial.c
    A serial version of the filters of the convolutional layers, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/inputdata.c"

#define DIM_SQUARE_IMAGE 100
#define DIM_SQUARE_KERNEL 3
#define DIMENSION_OF_CONV0_RESULT_SIDE 98
#define DIMENSION_OF_CONV1_RESULT_SIDE 96
#define IDENTIFIER_CONVLAYER_FILTER 0
#define NUMBER_OF_FILTERS_C0 8
#define NUMBER_OF_FILTERS_C1 8
// #define A_SERIALIZED_KERNEL_C0 {-2, -1, 0, 1, 2, 1, 0, -1, -2}
// #define A_SERIALIZED_KERNEL_C1 {{-2, -1, 0, 1, 2, 1, 0, -1, -2}, {-2, -1, 0, 1, 2, 1, 0, -1, -2}, {-2, -1, 0, 1, 2, 1, 0, -1, -2}, {-2, -1, 0, 1, 2, 1, 0, -1, -2}, {-2, -1, 0, 1, 2, 1, 0, -1, -2}, {-2, -1, 0, 1, 2, 1, 0, -1, -2}, {-2, -1, 0, 1, 2, 1, 0, -1, -2}, {-2, -1, 0, 1, 2, 1, 0, -1, -2}}
#define A_SERIALIZED_KERNEL_C0 {1, 1, 1, 1, 1, 1, 1, 1, 1}
#define A_SERIALIZED_KERNEL_C1 {{1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1}}



const int IDENTIFIER_APP = 0;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

// Structures to keep the results from the data processing in first layer
int output_C0[NUMBER_OF_FILTERS_C0][DIMENSION_OF_CONV0_RESULT_SIDE][DIMENSION_OF_CONV0_RESULT_SIDE];
int output_C1[NUMBER_OF_FILTERS_C1][DIMENSION_OF_CONV1_RESULT_SIDE][DIMENSION_OF_CONV1_RESULT_SIDE];

// C0 common kernel - execution time test only
int kernel_C0[9] = A_SERIALIZED_KERNEL_C0;

// C1 common kernel - execution time test only
int kernel_C1[9][9] = A_SERIALIZED_KERNEL_C1;

// A Simple ReLu function
int aSimpleReLu(int value) {
	if (value >= 0) {
		return value;
	 } else {
		return 0;
	 }
  }


int main(void) {

  int filterC0 = 0, filterC1 = 0, lin = 0, col = 0, i = 0, j = 0, k = 0, index_image = 0, maxpooling = 0, temp_linearcomb = 0;

  // Executing C0
  Echo("Executing C0...");
  for (filterC0 = 0; filterC0 < NUMBER_OF_FILTERS_C0; filterC0++) {
    Echo("Running filter #");
    Echo(itoa(filterC0));
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));
    for (lin = 0; lin <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; lin++) {
        for (col = 0; col <= DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL; col++) {
            maxpooling = 0;
            for (i = 0; i < DIM_SQUARE_KERNEL; i++) {
                for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                    index_image = (DIM_SQUARE_IMAGE * (lin + i)) + (col + j);
                    temp_linearcomb = aSimpleReLu(serialized_input_data[index_image] * kernel_C0[DIM_SQUARE_KERNEL * i + j]);
                    if (temp_linearcomb > maxpooling) maxpooling = temp_linearcomb;
                }
            }
            output_C0[filterC0][lin][col] = temp_linearcomb;  // calculate activations and MaxPooling for temp_linearcomb_C0
        }
      }
      Echo(itoa(GetTick()));
    }

  temp_linearcomb = 0;

  // Executing C1
  Echo("Executing C1...");
  for (filterC1 = 0; filterC1 < NUMBER_OF_FILTERS_C1; filterC1++) {
    Echo("Running filter #");
    Echo(itoa(filterC1));
    Echo("SETTING-SAIL");
    Echo(itoa(GetTick()));
    for (lin = 0; lin <= DIMENSION_OF_CONV0_RESULT_SIDE - DIM_SQUARE_KERNEL; lin++) {
      for (col = 0; col <= DIMENSION_OF_CONV0_RESULT_SIDE - DIM_SQUARE_KERNEL; col++) {
          maxpooling = 0;
            for (k = 0; k < NUMBER_OF_FILTERS_C0; k++) {
              for (i = 0; i < DIM_SQUARE_KERNEL; i++) {
                for (j = 0; j < DIM_SQUARE_KERNEL; j++) {
                  temp_linearcomb = aSimpleReLu(output_C0[k][lin + i][col + j] * kernel_C1[k][DIM_SQUARE_KERNEL * i + j]);
                  if (temp_linearcomb > maxpooling) maxpooling = temp_linearcomb;
                }
              }
            }
        output_C1[filterC1][lin][col] = maxpooling;
      }
    }
    Echo(itoa(GetTick()));
  }
  Echo("RESULTS:");
  for (filterC1 = 0; filterC1 < NUMBER_OF_FILTERS_C1; filterC1++) {
    Echo("C1 Filter:");
    Echo(itoa(filterC1));
    for (lin = 0; lin <= DIMENSION_OF_CONV0_RESULT_SIDE - DIM_SQUARE_KERNEL; lin++) {
      Echo("Line:");
      Echo(itoa(lin));
      Echo("Values:");
      for (col = 0; col <= DIMENSION_OF_CONV0_RESULT_SIDE - DIM_SQUARE_KERNEL; col++) {
        Echo(itoa(output_C1[filterC1][lin][col]));
      }
    }
  }
  Echo("Finished.");
  Echo(itoa(GetTick()));
}
