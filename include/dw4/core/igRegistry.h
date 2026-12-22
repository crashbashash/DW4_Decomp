#ifndef DW4_IGREGISTRY_H
#define DW4_IGREGISTRY_H

#include "dw4/support/gap_classes.h"

/* The configuration registry is Gap::Core::igRegistry (alchemy-kit_202309 igCore/igRegistry.h); the
 * object system holds one (ArkCore->getRegistry()). */

namespace Gap {
/* Whether the object system loads the registry file at start; a program may define its own. */
bool igAutoLoadRegistry();
}

#endif
