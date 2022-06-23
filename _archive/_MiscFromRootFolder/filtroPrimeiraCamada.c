/*  filtroPrimeiraCamada.c
    This is an implementation of a single filter, member of a FIRST layer on a convoulutional network.
    It will run as a task in Memphis, executing a kernel capturing and transforming data, applying activations
    and pooling then.
    It is based on camada0Serial.c, a serial test concerning a first layer. It will compute those transformations
    and dispatch the results to the filters on a next layer, in groups of lines corresponding to the height of
    the following layer.
*/

#include <api.h>
#include <stdlib.h>
#include <stdbool.h>
#include "./extra/anencodedapple.c"

#define IDENTIFIER_APP #identifier_app#  // the numerical identifier of the application.
#define IDENTIFIER_CONVLAYER #identifier_convlayer#  // the ordinal identifier of the layer, from 0.
#define IDENTIFIER_CONVLAYER_FILTER #identifier_convlayer_filter#  // the ordinal identifier of the filter, from 0.
#define DIM_SQUARE_KERNEL #dim_square_kernel#  // side size of the square kernel.
#define DIM_SQUARE_KERNEL_NEXT_LAYER #dim_square_kernel_next_layer#  // side size of the square kernel of the next layer, for communication purposes.
#define DIM_SQUARE_IMAGE #dim_square_image#  // side size of the image.
#define LIST_OF_FILTERS_ON_NEXT_LAYER #listOfFiltersOnNextLayer#  // PROVAVELMENTE INUTIL
#define A_SERIALIZED_KERNEL #a_serialized_kernel#  // an array containing the serialized kernel.



int dimension_of_result_side = DIM_SQUARE_IMAGE - DIM_SQUARE_KERNEL + 1;




int main(void) {


    exit();
}






