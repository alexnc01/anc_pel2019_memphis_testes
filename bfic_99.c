// Inter-convolutional-layers buffer number #99

#include <api.h>
#include <stdbool.h>
#include <stdlib.h>
#include "./extra/bfic_extra.c"

Message msgInAtivPool;            // will receive the messages from filters
int numExpectedMessages = 9604;

int main() {

	while (numExpectedMessages > 0 && checkActiveFiltersFlagsArray()) {

		if (finishedFilters[0] == false)
		{
			Echo("atpl_0_99_0, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_0);
			Echo("atpl_0_99_0, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

		if (finishedFilters[1] == false)
		{
			Echo("atpl_0_99_1, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_1);
			Echo("atpl_0_99_1, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

		if (finishedFilters[2] == false)
		{
			Echo("atpl_0_99_2, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_2);
			Echo("atpl_0_99_2, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

		if (finishedFilters[3] == false)
		{
			Echo("atpl_0_99_3, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_3);
			Echo("atpl_0_99_3, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

		if (finishedFilters[4] == false)
		{
			Echo("atpl_0_99_4, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_4);
			Echo("atpl_0_99_4, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

		if (finishedFilters[5] == false)
		{
			Echo("atpl_0_99_5, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_5);
			Echo("atpl_0_99_5, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

		if (finishedFilters[6] == false)
		{
			Echo("atpl_0_99_6, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_6);
			Echo("atpl_0_99_6, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

		if (finishedFilters[7] == false)
		{
			Echo("atpl_0_99_7, MSG_WAITING,");
			Echo(itoa(GetTick()));
			Receive(&msgInAtivPool, atpl_0_99_7);
			Echo("atpl_0_99_7, MSG_RECEIVED,");
			digestMessage(&msgInAtivPool);
			Echo(itoa(GetTick()));

		}

	}
	exit();
}
