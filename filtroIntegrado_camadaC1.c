/*
    filtroIntegrado_camadaC1.c
    A serial version of the SECOND convolutional layer, with its filters, for running on a single PE.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>

#define IDENTIFIER_CONVLAYER_FILTER #identifier_convlayer_filter#
#define DIM_SQUARE_IMAGE #dim_square_image#
#define DIM_SQUARE_KERNEL #dim_square_kernel#
#define DIMENSION_OF_RESULT_SIDE #dimensionOfResultSide#
#define NUMBER_OF_EXPECTED_MESSAGES #numberOfExpectedMessages#
#define NUMBER_OF_FILTERS #numberOfFilters#
#define A_SERIALIZED_KERNEL #a_serialized_kernel#

const int IDENTIFIER_APP = 0;
const int IDENTIFIER_CONVLAYER = 1;
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ISDATA  = 1;

typedef struct {
    int line[DIMENSION_OF_RESULT_SIDE];
} line;

typedef struct {    
    line *lines[DIM_SQUARE_KERNEL];
} trail;

trail *filtersTrails[NUMBER_OF_FILTERS];

// initialize trails
void createFilterTrails(void) {
    for (int i = 0; i < NUMBER_OF_FILTERS; i++) {
        filtersTrails[i] = (trail *) malloc(sizeof(trail));
        for (int j = 0; j < DIM_SQUARE_KERNEL; j++) {
            filtersTrails[i]->lines[j] = (line *) malloc(sizeof(line));
        }
    }
}

// rotate pointers to lines in trail. 
void rotateLines(int filterID){
    line *temp = filtersTrails[filterID]->lines[0];
    for (int i = 0; i < DIM_SQUARE_KERNEL - 1; i++) {
        filtersTrails[filterID]->lines[i] = filtersTrails[filterID]->lines[i+1];
    }
    filtersTrails[filterID]->lines[DIM_SQUARE_KERNEL - 1] = temp;
}


// insert a new line on a trail, rotating the queue
void insertLine(int filterID, Message aMessage){
    rotateLines(filterID);
    for (int i = 0; i < DIMENSION_OF_RESULT_SIDE; i++) {
        *filtersTrails[filterID]->lines[DIM_SQUARE_KERNEL - 1]->line[i] = aMessage.msg[8 + i];  //copies the payload of the message to the trail's last line.
    }
}


int index_image = 0, lin = 0, col = 0, numExpectedMessages = 0;
unsigned int value_from_activation = 0;


// int kernels[8][9] = A_SERIALIZED_KERNEL;  // [number of filters on first layer][number of elements on kernel]

Message msgInConv0;            // will receive the message from a filter on msgInConv0;


int main(void) {

    createFilterTrails();
    Echo("Filtros inicializados");

    // TODO: teste apenas!
    for (int i = 0; i < 99; i++) {   // 98 linhas + 1 de fim de lote
        Receive(&msgInConv0, fint_0_0_0);
        insertLine(0, msgInConv0);
        Echo("0");

        Receive(&msgInConv0, fint_0_0_1);
        insertLine(1, msgInConv0);
        Echo("1");

        Receive(&msgInConv0, fint_0_0_2);
        insertLine(2, msgInConv0);
        Echo("2");
        
        Receive(&msgInConv0, fint_0_0_3);
        insertLine(3, msgInConv0);
        Echo("3");
        
        Receive(&msgInConv0, fint_0_0_4);
        insertLine(4, msgInConv0);
        Echo("4");
        
        Receive(&msgInConv0, fint_0_0_5);
        insertLine(5, msgInConv0);
        Echo("5");
        
        Receive(&msgInConv0, fint_0_0_6);
        insertLine(6, msgInConv0);
        Echo("6");
        
        Receive(&msgInConv0, fint_0_0_7);
        insertLine(7, msgInConv0);
        Echo("7");

    }
        

    exit();

}
