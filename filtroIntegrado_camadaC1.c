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
    int line[NUMBER_OF_FILTERS][DIMENSION_OF_RESULT_SIDE];
} line;

typedef struct {    
    line *lines[DIM_SQUARE_KERNEL];
} trail;

trail filterTrail;

int index_image = 0, lin = 0, col = 0, numExpectedMessages = 0;
unsigned int value_from_activation = 0;

// [number of filters on first layer][number of elements on kernel]  // TODO: TESTE! consertar isso; eh um filtro 3D, nem o nome está bom.
int kernel[8][9] = { A_SERIALIZED_KERNEL , 
                     A_SERIALIZED_KERNEL , 
                     A_SERIALIZED_KERNEL , 
                     A_SERIALIZED_KERNEL , 
                     A_SERIALIZED_KERNEL , 
                     A_SERIALIZED_KERNEL , 
                     A_SERIALIZED_KERNEL , 
                     A_SERIALIZED_KERNEL 
                    };  

Message msgInConv0;            // will receive the message from a filter on msgInConv0;


// initialize lines
void initializeFilterTrail(void) {
    // for (int i = 0; i < DIM_SQUARE_KERNEL; i++) {
    //     filterTrail.lines[i] = (line *) malloc(sizeof(line));
    // }

    // the ugliest thing you will see today: allocating memory without malloc   // TODO: resolver com um script "construtor", de apoio.
    line linha0;
    line linha1;
    line linha2;
    
    filterTrail.lines[0] = &linha0;
    filterTrail.lines[1] = &linha1;
    filterTrail.lines[2] = &linha2;

    Echo("Trail initialized.");

}

// rotate pointers to lines in trail. 
void rotateLines(void){
    line *temp = filterTrail.lines[0];
    for (int i = 0; i < DIM_SQUARE_KERNEL - 1; i++) {
        filterTrail.lines[i] = filterTrail.lines[i+1];
    }
    filterTrail.lines[DIM_SQUARE_KERNEL - 1] = temp;
}

// insert a new line on a trail, rotating the queue
void insertLine(int numberOfFilter, Message aMessage){
    rotateLines();
    for (int i = 0; i < DIMENSION_OF_RESULT_SIDE; i++) {
        filterTrail.lines[DIM_SQUARE_KERNEL - 1] -> line[numberOfFilter][i] = aMessage.msg[8 + i];  //copies the payload of the message to the trail's last line.
    }
}



int main(void) {

    Echo("Running filter #");
    Echo(itoa(IDENTIFIER_CONVLAYER_FILTER));
    Echo("SETTING_SAIL,");
    Echo(itoa(GetTick()));

    initializeFilterTrail();

    // TODO: resolver com um script "construtor", de apoio.
    for (int i = 0; i < 99; i++) {   // 98 linhas + 1 de fim de lote
        Receive(&msgInConv0, fint_0_0_0);
        insertLine(0, msgInConv0);

        Receive(&msgInConv0, fint_0_0_1);
        insertLine(1, msgInConv0);

        Receive(&msgInConv0, fint_0_0_2);
        insertLine(2, msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_3);
        insertLine(3, msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_4);
        insertLine(4, msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_5);
        insertLine(5, msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_6);
        insertLine(6, msgInConv0);
        
        Receive(&msgInConv0, fint_0_0_7);
        insertLine(7, msgInConv0);

    }

    Echo("FINISHING_HERE.");
    Echo(itoa(GetTick()));     

    exit();

}
