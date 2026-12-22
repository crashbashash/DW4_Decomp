#ifndef DW4_DATAPUMP_IGCOMPRESSVEC_H
#define DW4_DATAPUMP_IGCOMPRESSVEC_H


/* Quantizes every component of the list to 16 bits over the list's range: the lowest component goes to
 * `minimum`, the span to `range`. */
extern "C" {
void igCompressVec3fList(igVec3fList *list, unsigned short *quantized, float *minimum, float *range);
void igCompressVec4fList(igQuaternionfList *list, short *quantized, float *minimum, float *range);
}

#endif
