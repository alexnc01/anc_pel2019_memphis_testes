// buffer inter-camadas
// TODO: PROVISORIO! DESENVOLVIMENTO APENAS

#include <api.h>
#include <stdlib.h>

int numExpectedMessages = 0;
Message msgInAtivPool;            // will receive the message from conv task


void main() {
    numExpectedMessages = (100 - 3 + 1) * (100 - 3 + 1);
    while (numExpectedMessages > 0) {

        Echo("atpl_0_0_0, MSG_WAITING,");
        Echo(itoa(GetTick()));
        Receive(&msgInAtivPool, atpl_0_0_0);
        // Receive(&msgInAtivPool, 0);

        Echo("atpl_0_0_0, MSG_RECEIVED,");
		Echo(itoa(GetTick()));
    }
}


