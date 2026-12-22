#ifndef DW4_IGITERATEGRAPH_H
#define DW4_IGITERATEGRAPH_H

#include "dw4/support/reflected.h"

extern "C" {

/* Writes to `matrix` the product of the igTransform matrices on the path to the current node. */
void igIterateGraph_EvaluateModelViewMatrix(float *matrix, Gap::Opt::igIterateGraph *self);
}

#endif
