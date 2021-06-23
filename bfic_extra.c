// bfic_extra.c
// A complementary file implementing necessary functionalities to BFIC.

// these are the codes that will be put on msg[3] by ativpool tasks to inform buffers what sort of message it is.
const int MSGTYPE_FINISHED = 0;
const int MSGTYPE_ITSDATA  = 1;

bool finishedFilters[#numberOfFilters#];

int dataBody[#numberOfFilters#][#dimensionOfResultSide#][#dimensionOfResultSide#];

void markAFilterAsInactive(int filterNumber) {
    finishedFilters[filterNumber] = true;
}

int digestMessage(Message *msgInAtivPool) {
    if ( (*msgInAtivPool).msg[3] == MSGTYPE_FINISHED ) {
        markAFilterAsInactive( (*msgInAtivPool).msg[2] );
		Echo("Received a MSGTYPE_FINISHED from filter #");
        Echo(itoa((*msgInAtivPool).msg[2]));
		Echo(itoa(GetTick()));
        return 0;
    }
    // TODO: tratamento das mensagens que contém dados! Incorporar dados a dataBody!
    return 0;
}

bool checkActiveFiltersFlagsArray(void) {
    bool filtersAreInactive = false;
    for (int i = 0; i < #numberOfFilters#; i++) {
        filtersAreInactive = filtersAreInactive || finishedFilters[i];
    }
    return !filtersAreInactive;
}

