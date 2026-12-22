#ifndef DW4_WINDOWINPUT_IGCONTROLLERMANAGER_H
#define DW4_WINDOWINPUT_IGCONTROLLERMANAGER_H

#include "dw4/windowinput/igEventProducer.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/windowinput/igControllerList.h"

namespace Gap {
namespace Display {
/* Finds the controllers and lets each report its events. 12 bytes. */
class igControllerManager : public igEventProducer {
public:
    igSmartPointer<igControllerList> _controllers; /* +8 */
    IG_ABSTRACT_OBJECT_DEFINE(igControllerManager)
protected:
    static igMetaField *k_controllers;
public:
    virtual void getEvents(igInterfaceManager *manager);
    virtual void initializeControllers(igWindow *window) = 0;
    virtual int getMaxSupportedControllerCount(igWindow *window) const = 0;
};
}
}

#endif
