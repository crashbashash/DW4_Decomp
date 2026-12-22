#ifndef DW4_WINDOWINPUT_IGEVENTPRODUCERLIST_H
#define DW4_WINDOWINPUT_IGEVENTPRODUCERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/windowinput/igEventProducer.h"

namespace Gap {
namespace Display {
/* 20 bytes */
class igEventProducerList : public Core::igTObjectList<igEventProducer> {
public:
    IG_OBJECT_DEFINE(igEventProducerList)
};
}
}

#endif
