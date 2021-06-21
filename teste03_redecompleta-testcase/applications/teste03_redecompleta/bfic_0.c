// Inter-convolutional-layers buffer number #0

#include <api.h>
#include <stdlib.h>

int numExpectedMessages = 9604;
Message msgInAtivPool;            // will receive the messages from filters

void main() {

	while (numExpectedMessages > 0) {

		Echo("atpl_0_0_0, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_0);
		Echo("atpl_0_0_0, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

		Echo("atpl_0_0_1, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_1);
		Echo("atpl_0_0_1, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

		Echo("atpl_0_0_2, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_2);
		Echo("atpl_0_0_2, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

		Echo("atpl_0_0_3, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_3);
		Echo("atpl_0_0_3, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

		Echo("atpl_0_0_4, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_4);
		Echo("atpl_0_0_4, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

		Echo("atpl_0_0_5, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_5);
		Echo("atpl_0_0_5, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

		Echo("atpl_0_0_6, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_6);
		Echo("atpl_0_0_6, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

		Echo("atpl_0_0_7, MSG_WAITING,");
		Echo(itoa(GetTick()));
		Receive(&msgInAtivPool, atpl_0_0_7);
		Echo("atpl_0_0_7, MSG_RECEIVED,");
		Echo(itoa(GetTick()));

	}
}
