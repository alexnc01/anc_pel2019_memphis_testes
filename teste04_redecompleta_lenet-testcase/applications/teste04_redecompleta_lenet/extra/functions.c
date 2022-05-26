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