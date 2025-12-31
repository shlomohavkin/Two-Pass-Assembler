#include "common.h"

/* this is a variable that is used in the output_unit to specify the label type. */
const char* symbol_type_strings[6] = {
    "external symbol",
    "entry symbol",
    "code symbol",
    "data symbol",
    "entry code symbol",
    "entry data symbol"
};