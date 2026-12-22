#ifndef DW4_BASE_IGITERATOR_H
#define DW4_BASE_IGITERATOR_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 8 bytes */
class igIterator : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igIterator)
};
}
}

#endif
