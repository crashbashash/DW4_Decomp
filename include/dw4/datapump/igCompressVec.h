#ifndef DW4_IGCOMPRESSVEC_H
#define DW4_IGCOMPRESSVEC_H

#include "dw4/support/reflected.h"

/* Quantizes every component of the list to 16 bits over the list's range: the lowest component goes to
 * `minimum`, the span to `range`. */
extern "C" {
void igCompressVec3fList(Gap::Math::igVec3fList *list, unsigned short *quantized, float *minimum, float *range);
void igCompressVec4fList(Gap::Math::igQuaternionfList *list, short *quantized, float *minimum, float *range);
}

#endif
