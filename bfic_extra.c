// bfic_extra.c
// A complementary file implementing necessary functionalities to BFIC.

// these are the codes that will be put on msg[3] by ativpool tasks to inform buffers what sort of message it is.
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ITSDATA  = 1;

bool finishedFilters[#numberOfFilters#];

// dataBody[filter#][line][column]
int dataBody[#numberOfFilters#][#dimensionOfResultSide#][#dimensionOfResultSide#];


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
    // int j = (#numberOfExpectedMessages# - numExpectedMessages) / #dimensionOfResultSide#;
    // int i = (#numberOfExpectedMessages# - numExpectedMessages) % #dimensionOfResultSide#; 
    // dataBody[(*msgOutAtivPool).msg[2]][i][j] = (*msgOutAtivPool).msg[8]; 
    return 0;
}

bool checkActiveFiltersFlagsArray(void) {
    bool filtersAreInactive = false;
    for (int k = 0; k < #numberOfFilters#; k++) {
        filtersAreInactive = filtersAreInactive || finishedFilters[k];
    }
    return !filtersAreInactive;
}

