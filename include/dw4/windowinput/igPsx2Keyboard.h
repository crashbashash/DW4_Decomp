#ifndef DW4_WINDOWINPUT_IGPSX2KEYBOARD_H
#define DW4_WINDOWINPUT_IGPSX2KEYBOARD_H

#include "dw4/core/igPsx2IopRpcConnection.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igKeyboard.h"

namespace Gap {
namespace Display {

/* A USB keyboard, read by the IOP module igUKbd.irx. Only the Japanese version has the class. */
class igPsx2Keyboard : public igKeyboard {
    igSmartPointer<igPsx2IopRpcConnection> _connection; /* +12   igObjectRefMetaField */
    char *_recvData;                               /* +16   igMemoryRefMetaField */
    bool _irxGood;                                 /* +20   igBoolMetaField */
    /* not registered: the last report, a bit for each key code that was down, and the modifier keys */
    int _keysDown[4];
    char _modifiers;
    IG_OBJECT_DEFINE(igPsx2Keyboard)
private:
    static igMetaField *k_connection;
    static igMetaField *k_recvData;
    static igMetaField *k_irxGood;
    static bool _loadIRXs;
    static bool _connected;
    static void connectionChanged(void *packet, void *data);
    void sendModifierEvent(char modifier, char changed, char modifiers, igKey::KEY_VALUES key, igInterfaceManager *manager);
    igKey::KEY_VALUES getKeyValue(char modifiers, char key, char locks);
public:
    virtual void initDefaults();
    virtual void getEvents(igInterfaceManager *manager);
};
}
}

#endif
