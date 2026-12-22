#ifndef DW4_CORE_IGLIBRARYLOADER_H
#define DW4_CORE_IGLIBRARYLOADER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* Loads libraries while the program runs, and unloads them. 8 bytes. */
class igLibraryLoader : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igLibraryLoader)
    virtual igSmartPointer<igLibrary> load(const char *libName) = 0;
    virtual void unload(igSmartPointer<igLibrary> library) = 0;
};
}
}

#endif
