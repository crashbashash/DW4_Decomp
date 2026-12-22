#ifndef DW4_ATTRS_IGATTR_H
#define DW4_ATTRS_IGATTR_H

#include "dw4/support/reflected.h"

/* Defines the function that an attribute's unit field calls when it is set by its descriptor: it keeps the unit the base
 * class caches the same. */
#define IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(cls) \
    void cls::synchronizeCachedUnitID(igObject *object) \
    { \
        ((igAttr *)object)->setCachedUnitID(((cls *)object)->getNonCachedUnitID()); \
    }

#endif
