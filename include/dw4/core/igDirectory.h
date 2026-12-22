#ifndef DW4_IGDIRECTORY_H
#define DW4_IGDIRECTORY_H

#include "dw4/support/gap_classes.h"

/* igDirectory: class registration. */

#ifdef __cplusplus
namespace Gap {
namespace Core {
class igDirectory;
class igInfo;
class igObject;
}
}

extern "C" {
#endif

bool igDirectory_AddExternalInfoRef(igDirectory *directory, igInfo *info, const char *key, igObject *object);

#ifdef __cplusplus
}
#endif

#endif
