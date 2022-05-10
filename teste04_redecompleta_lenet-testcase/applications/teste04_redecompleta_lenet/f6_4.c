/*
    fc_camadaF6.c
    An implementation of LeNet's fully-connected F6 layer..
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

#define F6_NUMBER_OF_PERCEPTRONS_PER_TASK 14
#define C5_NUMBER_OF_CHANNELS_PER_TASK 1
#define C5_OUTPUT_SIZE 120
#define IDENTIFIER_LAYER 6
#define IDENTIFIER_LAYER_TASK 4
#define MSGTYPE_ISDATA 1
#define FLOAT_MULTIPLIER 100000
#define WEIGHTS {{0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5},  {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}, {0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5, 0.5, -0.5}}


int input_from_c5[C5_OUTPUT_SIZE];
float output_from_f6[F6_NUMBER_OF_PERCEPTRONS_PER_TASK];
float weights[F6_NUMBER_OF_PERCEPTRONS_PER_TASK][C5_OUTPUT_SIZE] = WEIGHTS;

// will receive the message from a filter on msgInConv2;
Message msgInC5;

// will port the message for sending to a next stage of the net; will keep a single line of results.
Message msgOutOUTPUT;

float aSimpleReLu(float value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

int insertValue(int c5_channel, Message *content) {
  float tempInput;
	tempInput = (float) (content -> msg[8]);
  input_from_c5[c5_channel] = tempInput / FLOAT_MULTIPLIER;
  return 0;
}

int aPerceptron(int perceptron_number) {
  float result = 0.0;
  for (int i=0; i < C5_OUTPUT_SIZE; i++) {
    result += aSimpleReLu(weights[perceptron_number][i] * input_from_c5[i]);
  }
  output_from_f6[perceptron_number] = result;
  return 0;
}

int doComputations() {
  for (int perceptron_number = 0; perceptron_number < F6_NUMBER_OF_PERCEPTRONS_PER_TASK; perceptron_number++) {
    aPerceptron(perceptron_number);
  }
  return 0;
}


int acquireDataFromC5() {

  Receive(&msgInC5, fint_2_0);
  insertValue(0, &msgInC5);

  Receive(&msgInC5, fint_2_1);
  insertValue(1, &msgInC5);

  Receive(&msgInC5, fint_2_2);
  insertValue(2, &msgInC5);

  Receive(&msgInC5, fint_2_3);
  insertValue(3, &msgInC5);

  Receive(&msgInC5, fint_2_4);
  insertValue(4, &msgInC5);

  Receive(&msgInC5, fint_2_5);
  insertValue(5, &msgInC5);

  Receive(&msgInC5, fint_2_6);
  insertValue(6, &msgInC5);

  Receive(&msgInC5, fint_2_7);
  insertValue(7, &msgInC5);

  Receive(&msgInC5, fint_2_8);
  insertValue(8, &msgInC5);

  Receive(&msgInC5, fint_2_9);
  insertValue(9, &msgInC5);

  Receive(&msgInC5, fint_2_10);
  insertValue(10, &msgInC5);

  Receive(&msgInC5, fint_2_11);
  insertValue(11, &msgInC5);

  Receive(&msgInC5, fint_2_12);
  insertValue(12, &msgInC5);

  Receive(&msgInC5, fint_2_13);
  insertValue(13, &msgInC5);

  Receive(&msgInC5, fint_2_14);
  insertValue(14, &msgInC5);

  Receive(&msgInC5, fint_2_15);
  insertValue(15, &msgInC5);

  Receive(&msgInC5, fint_2_16);
  insertValue(16, &msgInC5);

  Receive(&msgInC5, fint_2_17);
  insertValue(17, &msgInC5);

  Receive(&msgInC5, fint_2_18);
  insertValue(18, &msgInC5);

  Receive(&msgInC5, fint_2_19);
  insertValue(19, &msgInC5);

  Receive(&msgInC5, fint_2_20);
  insertValue(20, &msgInC5);

  Receive(&msgInC5, fint_2_21);
  insertValue(21, &msgInC5);

  Receive(&msgInC5, fint_2_22);
  insertValue(22, &msgInC5);

  Receive(&msgInC5, fint_2_23);
  insertValue(23, &msgInC5);

  Receive(&msgInC5, fint_2_24);
  insertValue(24, &msgInC5);

  Receive(&msgInC5, fint_2_25);
  insertValue(25, &msgInC5);

  Receive(&msgInC5, fint_2_26);
  insertValue(26, &msgInC5);

  Receive(&msgInC5, fint_2_27);
  insertValue(27, &msgInC5);

  Receive(&msgInC5, fint_2_28);
  insertValue(28, &msgInC5);

  Receive(&msgInC5, fint_2_29);
  insertValue(29, &msgInC5);

  Receive(&msgInC5, fint_2_30);
  insertValue(30, &msgInC5);

  Receive(&msgInC5, fint_2_31);
  insertValue(31, &msgInC5);

  Receive(&msgInC5, fint_2_32);
  insertValue(32, &msgInC5);

  Receive(&msgInC5, fint_2_33);
  insertValue(33, &msgInC5);

  Receive(&msgInC5, fint_2_34);
  insertValue(34, &msgInC5);

  Receive(&msgInC5, fint_2_35);
  insertValue(35, &msgInC5);

  Receive(&msgInC5, fint_2_36);
  insertValue(36, &msgInC5);

  Receive(&msgInC5, fint_2_37);
  insertValue(37, &msgInC5);

  Receive(&msgInC5, fint_2_38);
  insertValue(38, &msgInC5);

  Receive(&msgInC5, fint_2_39);
  insertValue(39, &msgInC5);

  Receive(&msgInC5, fint_2_40);
  insertValue(40, &msgInC5);

  Receive(&msgInC5, fint_2_41);
  insertValue(41, &msgInC5);

  Receive(&msgInC5, fint_2_42);
  insertValue(42, &msgInC5);

  Receive(&msgInC5, fint_2_43);
  insertValue(43, &msgInC5);

  Receive(&msgInC5, fint_2_44);
  insertValue(44, &msgInC5);

  Receive(&msgInC5, fint_2_45);
  insertValue(45, &msgInC5);

  Receive(&msgInC5, fint_2_46);
  insertValue(46, &msgInC5);

  Receive(&msgInC5, fint_2_47);
  insertValue(47, &msgInC5);

  Receive(&msgInC5, fint_2_48);
  insertValue(48, &msgInC5);

  Receive(&msgInC5, fint_2_49);
  insertValue(49, &msgInC5);

  Receive(&msgInC5, fint_2_50);
  insertValue(50, &msgInC5);

  Receive(&msgInC5, fint_2_51);
  insertValue(51, &msgInC5);

  Receive(&msgInC5, fint_2_52);
  insertValue(52, &msgInC5);

  Receive(&msgInC5, fint_2_53);
  insertValue(53, &msgInC5);

  Receive(&msgInC5, fint_2_54);
  insertValue(54, &msgInC5);

  Receive(&msgInC5, fint_2_55);
  insertValue(55, &msgInC5);

  Receive(&msgInC5, fint_2_56);
  insertValue(56, &msgInC5);

  Receive(&msgInC5, fint_2_57);
  insertValue(57, &msgInC5);

  Receive(&msgInC5, fint_2_58);
  insertValue(58, &msgInC5);

  Receive(&msgInC5, fint_2_59);
  insertValue(59, &msgInC5);

  Receive(&msgInC5, fint_2_60);
  insertValue(60, &msgInC5);

  Receive(&msgInC5, fint_2_61);
  insertValue(61, &msgInC5);

  Receive(&msgInC5, fint_2_62);
  insertValue(62, &msgInC5);

  Receive(&msgInC5, fint_2_63);
  insertValue(63, &msgInC5);

  Receive(&msgInC5, fint_2_64);
  insertValue(64, &msgInC5);

  Receive(&msgInC5, fint_2_65);
  insertValue(65, &msgInC5);

  Receive(&msgInC5, fint_2_66);
  insertValue(66, &msgInC5);

  Receive(&msgInC5, fint_2_67);
  insertValue(67, &msgInC5);

  Receive(&msgInC5, fint_2_68);
  insertValue(68, &msgInC5);

  Receive(&msgInC5, fint_2_69);
  insertValue(69, &msgInC5);

  Receive(&msgInC5, fint_2_70);
  insertValue(70, &msgInC5);

  Receive(&msgInC5, fint_2_71);
  insertValue(71, &msgInC5);

  Receive(&msgInC5, fint_2_72);
  insertValue(72, &msgInC5);

  Receive(&msgInC5, fint_2_73);
  insertValue(73, &msgInC5);

  Receive(&msgInC5, fint_2_74);
  insertValue(74, &msgInC5);

  Receive(&msgInC5, fint_2_75);
  insertValue(75, &msgInC5);

  Receive(&msgInC5, fint_2_76);
  insertValue(76, &msgInC5);

  Receive(&msgInC5, fint_2_77);
  insertValue(77, &msgInC5);

  Receive(&msgInC5, fint_2_78);
  insertValue(78, &msgInC5);

  Receive(&msgInC5, fint_2_79);
  insertValue(79, &msgInC5);

  Receive(&msgInC5, fint_2_80);
  insertValue(80, &msgInC5);

  Receive(&msgInC5, fint_2_81);
  insertValue(81, &msgInC5);

  Receive(&msgInC5, fint_2_82);
  insertValue(82, &msgInC5);

  Receive(&msgInC5, fint_2_83);
  insertValue(83, &msgInC5);

  Receive(&msgInC5, fint_2_84);
  insertValue(84, &msgInC5);

  Receive(&msgInC5, fint_2_85);
  insertValue(85, &msgInC5);

  Receive(&msgInC5, fint_2_86);
  insertValue(86, &msgInC5);

  Receive(&msgInC5, fint_2_87);
  insertValue(87, &msgInC5);

  Receive(&msgInC5, fint_2_88);
  insertValue(88, &msgInC5);

  Receive(&msgInC5, fint_2_89);
  insertValue(89, &msgInC5);

  Receive(&msgInC5, fint_2_90);
  insertValue(90, &msgInC5);

  Receive(&msgInC5, fint_2_91);
  insertValue(91, &msgInC5);

  Receive(&msgInC5, fint_2_92);
  insertValue(92, &msgInC5);

  Receive(&msgInC5, fint_2_93);
  insertValue(93, &msgInC5);

  Receive(&msgInC5, fint_2_94);
  insertValue(94, &msgInC5);

  Receive(&msgInC5, fint_2_95);
  insertValue(95, &msgInC5);

  Receive(&msgInC5, fint_2_96);
  insertValue(96, &msgInC5);

  Receive(&msgInC5, fint_2_97);
  insertValue(97, &msgInC5);

  Receive(&msgInC5, fint_2_98);
  insertValue(98, &msgInC5);

  Receive(&msgInC5, fint_2_99);
  insertValue(99, &msgInC5);

  Receive(&msgInC5, fint_2_100);
  insertValue(100, &msgInC5);

  Receive(&msgInC5, fint_2_101);
  insertValue(101, &msgInC5);

  Receive(&msgInC5, fint_2_102);
  insertValue(102, &msgInC5);

  Receive(&msgInC5, fint_2_103);
  insertValue(103, &msgInC5);

  Receive(&msgInC5, fint_2_104);
  insertValue(104, &msgInC5);

  Receive(&msgInC5, fint_2_105);
  insertValue(105, &msgInC5);

  Receive(&msgInC5, fint_2_106);
  insertValue(106, &msgInC5);

  Receive(&msgInC5, fint_2_107);
  insertValue(107, &msgInC5);

  Receive(&msgInC5, fint_2_108);
  insertValue(108, &msgInC5);

  Receive(&msgInC5, fint_2_109);
  insertValue(109, &msgInC5);

  Receive(&msgInC5, fint_2_110);
  insertValue(110, &msgInC5);

  Receive(&msgInC5, fint_2_111);
  insertValue(111, &msgInC5);

  Receive(&msgInC5, fint_2_112);
  insertValue(112, &msgInC5);

  Receive(&msgInC5, fint_2_113);
  insertValue(113, &msgInC5);

  Receive(&msgInC5, fint_2_114);
  insertValue(114, &msgInC5);

  Receive(&msgInC5, fint_2_115);
  insertValue(115, &msgInC5);

  Receive(&msgInC5, fint_2_116);
  insertValue(116, &msgInC5);

  Receive(&msgInC5, fint_2_117);
  insertValue(117, &msgInC5);

  Receive(&msgInC5, fint_2_118);
  insertValue(118, &msgInC5);

  Receive(&msgInC5, fint_2_119);
  insertValue(119, &msgInC5);



	Echo("Dados adquiridos de C5.");  // TODO: remover; desenvolvimento apenas
  return 0;

}


int dispatchResultsToOUTPUT() {

  msgOutOUTPUT.msg[1] = IDENTIFIER_LAYER;  // Convolutional Layer Identifier
  msgOutOUTPUT.msg[2] = IDENTIFIER_LAYER_TASK;  // Convolutional Layer Filter Identifier
  msgOutOUTPUT.msg[3] = MSGTYPE_ISDATA;  // because the first message will contain data

  for (int perceptron_number = 0; perceptron_number < F6_NUMBER_OF_PERCEPTRONS_PER_TASK; perceptron_number++) {
    msgOutOUTPUT.msg[8 + perceptron_number] = (int) (output_from_f6[perceptron_number] * FLOAT_MULTIPLIER);
  }  //TODO: se o resultado fosse depositado diretamente no payload da mensagem, esse loop seria desnecessario

  Send(&msgOutOUTPUT, out_0);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_1);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_2);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_3);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_4);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_5);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_6);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_7);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_8);  // send a line to the next stage
  Send(&msgOutOUTPUT, out_9);  // send a line to the next stage

	Echo("Dados despachados para OUTPUT.");  // TODO: remover; desenvolvimento apenas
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

	Echo("Adquirindo dados de C5...");  // TODO: remover; desenvolvimento apenas
  acquireDataFromC5();

	Echo("Computando...");  // TODO: remover; desenvolvimento apenas
  doComputations();

	Echo("Despachando dados para OUTPUT...");  // TODO: remover; desenvolvimento apenas
  dispatchResultsToOUTPUT();

  // Finishing...
  Echo("FINISHING-HERE");
  Echo(itoa(GetTick()));

  exit();

}
