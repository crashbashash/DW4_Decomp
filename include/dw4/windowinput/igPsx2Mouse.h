#ifndef DW4_WINDOWINPUT_IGPSX2MOUSE_H
#define DW4_WINDOWINPUT_IGPSX2MOUSE_H

#include "dw4/core/igPsx2IopRpcConnection.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/windowinput/igMouse.h"

namespace Gap {
namespace Display {

/* A USB mouse, read by the IOP module igUMouse.irx. Only the Japanese version has the class. */
class igPsx2Mouse : public igMouse {
    igSmartPointer<igPsx2IopRpcConnection> _connection; /* +32   igObjectRefMetaField */
    char *_recvData;                               /* +36   igMemoryRefMetaField */
    bool _irxGood;                                 /* +40   igBoolMetaField */
    IG_OBJECT_DEFINE(igPsx2Mouse)
private:
    static igMetaField *k_connection;
    static igMetaField *k_recvData;
    static igMetaField *k_irxGood;
    static bool _loadIRXs;
    static bool _connected;
    static void connectionChanged(void *packet, void *data);
public:
    virtual void initDefaults();
    virtual void getEvents(igInterfaceManager *manager);
};
}
}

#endif
