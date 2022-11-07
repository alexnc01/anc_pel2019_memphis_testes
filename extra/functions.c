/*
    functions.c
    Some functions that come to support certain operations on the experiment.
*/

#include <stdlib.h>

int aSimpleReLu(int value) {
	// A simple ReLu
	if (value >= 0) {
		return value;
	} else {
		return 0;
	}
}

/*
int invertInput() {
	// Substitute pixels values on serialized_input_data[] for its compliment to 255.
	for (int i = 0; i < sizeof serialized_input_data; i++) {
		serialized_input_data[i] = 255 - serialized_input_data[i];
	}
}
*/

int aSimpleIntegerDivision(int numerator, int denominator, int numeratorMultiplier, int denominatorMultiplier) {
    // A simple integer division
	unsigned int multipliedNumerator = 0, multipliedDenominator = 1, quocient = 0;
	int multipliedNumeratorSignal = 1, multipliedDenominatorSignal = 1;
	int finalQuocient = 0;

	multipliedNumerator = abs(numerator) * abs(numeratorMultiplier);
	multipliedDenominator = abs(denominator) * abs(denominatorMultiplier);

	if (numerator < 0) { multipliedNumeratorSignal = -1 * multipliedNumeratorSignal; }
	if (numeratorMultiplier < 0) { multipliedNumeratorSignal = -1 * multipliedNumeratorSignal; }
	if (denominator < 0) { multipliedDenominatorSignal = -1 * multipliedDenominatorSignal; }
	if (denominatorMultiplier < 0) { multipliedDenominatorSignal = -1 * multipliedDenominatorSignal; }
	
	multipliedNumeratorSignal = multipliedNumeratorSignal * multipliedDenominatorSignal;

	quocient = multipliedNumerator / multipliedDenominator;
	finalQuocient = (int) quocient * multipliedNumeratorSignal;
    
    // if (finalQuocient == 0) { 
    //     Echo("Warning: aSimpleIntegerDivision returned zero.");
    //     Echo(itoa(numerator));
    //     Echo(itoa(denominator));
    //     Echo(itoa(numeratorMultiplier));
    //     Echo(itoa(denominatorMultiplier));
    //     Echo(itoa(quocient));
    //     Echo(itoa(multipliedNumerator));
    //     Echo(itoa(multipliedDenominator));
    //     Echo(itoa(multipliedNumeratorSignal));
    // }

    return finalQuocient;
}

