#include <api.h>
#include <stdlib.h>

const int IDENTIFIER = #identificador# ;
const int NUM_ACTIVATIONS = 9 ;

int aMultiplier = -1, value = 0;

void main() {

	Message msg;	
	
	msg.length = NUM_ACTIVATIONS + 1;  // number of activations, plus an Identifier.
	msg.msg[0] = IDENTIFIER;  // an Identifier
	
	for (int msg_index = 0; msg_index < NUM_ACTIVATIONS; msg_index++) {

		// populating the msg array  TODO: fake values, here!
		for (int j = 0; j <= msg_index; j++) {
			aMultiplier *= -1;
		}

		value = IDENTIFIER * 10 * aMultiplier + msg_index; 
		// end of fake block :-b


		// A simple ReLu
		if (value >= 0) {
			msg.msg[msg_index + 1] = value;
		} else {
			msg.msg[msg_index + 1] = 0;
		}

	}	

	Send(&msg, pooling_#identificador#);

	exit();

}
