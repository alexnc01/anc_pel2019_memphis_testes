// Inter-convolutional-layers buffer number #0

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
			Receive(&msgInAtivPool, atpl_0_0_0);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

		if (finishedFilters[1] == false)
		{
			Receive(&msgInAtivPool, atpl_0_0_1);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

		if (finishedFilters[2] == false)
		{
			Receive(&msgInAtivPool, atpl_0_0_2);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

		if (finishedFilters[3] == false)
		{
			Receive(&msgInAtivPool, atpl_0_0_3);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

		if (finishedFilters[4] == false)
		{
			Receive(&msgInAtivPool, atpl_0_0_4);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

		if (finishedFilters[5] == false)
		{
			Receive(&msgInAtivPool, atpl_0_0_5);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

		if (finishedFilters[6] == false)
		{
			Receive(&msgInAtivPool, atpl_0_0_6);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

		if (finishedFilters[7] == false)
		{
			Receive(&msgInAtivPool, atpl_0_0_7);
			digestMessage(&msgInAtivPool, numExpectedMessages);
		}

	}
	exit();
}
