#ifndef DW4_GUI_IGACTION_H
#define DW4_GUI_IGACTION_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gui {
/* 8 bytes */
class igAction : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igAction)
    virtual void doIt() = 0;
};
}
}

#endif
