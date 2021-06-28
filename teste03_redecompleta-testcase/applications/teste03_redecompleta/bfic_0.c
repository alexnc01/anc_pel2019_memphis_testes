// Inter-convolutional-layers buffer number #0

#include <api.h>
#include <stdbool.h>
#include <stdlib.h>
#include "./extra/bfic_extra.c"

Message msgOutAtivPool;            // will receive the messages from filters
int numExpectedMessages = 9604;

int main(void) {

	Echo("bfic_{bfic_identifier}, SETTING_SAIL,")
;	Echo(itoa(GetTick()));

	while (numExpectedMessages > 0 && checkActiveFiltersFlagsArray()) {

		if (finishedFilters[0] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_0);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

		if (finishedFilters[1] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_1);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

		if (finishedFilters[2] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_2);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

		if (finishedFilters[3] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_3);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

		if (finishedFilters[4] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_4);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

		if (finishedFilters[5] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_5);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

		if (finishedFilters[6] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_6);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

		if (finishedFilters[7] == false)
		{
			Receive(&msgOutAtivPool, atpl_0_0_7);
			digestMessage(&msgOutAtivPool, numExpectedMessages);
		}

	}
	exit();
	Echo("bfic_{bfic_identifier}, FINISHING_HERE,")
;	Echo(itoa(GetTick()));

}
