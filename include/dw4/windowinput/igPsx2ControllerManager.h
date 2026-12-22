#ifndef DW4_WINDOWINPUT_IGPSX2CONTROLLERMANAGER_H
#define DW4_WINDOWINPUT_IGPSX2CONTROLLERMANAGER_H

#include "dw4/windowinput/igControllerManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Display {
/* The controllers of both ports, with a multitap where there is one. 20 bytes. */
class igPsx2ControllerManager : public igControllerManager {
public:
    enum MultitapPort { NONE = 0, PORT0 = 1, PORT1 = 2, ALL = 0xffff };
    MultitapPort _multitap;                        /* +12 */
    bool _validControllerManager;                  /* +16 */
    bool _loadIRXs;                                /* +17 */
    char _pad18[2];
    IG_OBJECT_DEFINE(igPsx2ControllerManager)
private:
    static igMetaField *k_multitap;
public:
    static igMetaField *k_validControllerManager;
    static igMetaField *k_loadIRXs;
    static igMetaEnum *getMultitapPortMetaEnum();
    virtual void userRelease();
    virtual void initializeControllers(igWindow *window);
    virtual int getMaxSupportedControllerCount(igWindow *window) const;
private:
    static bool gInitialized;
};
}
}

#endif
