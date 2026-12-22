#ifndef DW4_WINDOWINPUT_IGEVENTPRODUCER_H
#define DW4_WINDOWINPUT_IGEVENTPRODUCER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Display {
/* Something that reports events when it is asked: a window, a mouse, a controller. 8 bytes. */
class igEventProducer : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igEventProducer)
    virtual void getEvents(igInterfaceManager *manager) = 0;
};
}
}

#endif
