// bfic_extra.c
// A complementary file implementing necessary functionalities to BFIC.

// these are the codes that will be put on msg[3] by ativpool tasks to inform buffers what sort of message it is.
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ITSDATA  = 1;

bool finishedFilters[8];

// dataBody[filter#][line][column]
int dataBody[8][98][98];


void markAFilterAsInactive(int filterNumber) {
    finishedFilters[filterNumber] = true;
}

int digestMessage(Message *msgOutAtivPool, int numExpectedMessages) {

    if ( (*msgOutAtivPool).msg[3] == MSGTYPE_FINISHED ) {
        markAFilterAsInactive( (*msgOutAtivPool).msg[2] );
		Echo("Received a MSGTYPE_FINISHED from filter #");
        Echo(itoa((*msgOutAtivPool).msg[2]));
		Echo(itoa(GetTick()));
        return 0;
    }
    //  TODO: retirado para teste 'dry-run' do esquema de carroussel - restaurar! 
    // incorporating a value into the dataBody
    // int j = (9604 - numExpectedMessages) / 98;
    // int i = (9604 - numExpectedMessages) % 98; 
    // dataBody[(*msgOutAtivPool).msg[2]][i][j] = (*msgOutAtivPool).msg[8]; 
    return 0;
}

bool checkActiveFiltersFlagsArray(void) {
    bool filtersAreInactive = false;
    for (int k = 0; k < 8; k++) {
        filtersAreInactive = filtersAreInactive || finishedFilters[k];
    }
    return !filtersAreInactive;
}

