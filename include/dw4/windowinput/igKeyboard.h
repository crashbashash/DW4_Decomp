#ifndef DW4_WINDOWINPUT_IGKEYBOARD_H
#define DW4_WINDOWINPUT_IGKEYBOARD_H

#include "dw4/windowinput/igEventProducer.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Display {

/* A keyboard of a window. Only the Japanese version has the class. */
class igKeyboard : public igEventProducer {
protected:
    igWindow *_attachedWindow;                     /* +8    igObjectRefMetaField */
    IG_OBJECT_DEFINE(igKeyboard)
protected:
    static igMetaField *k_attachedWindow;
public:
    inline void setAttachedWindow(igWindow *attachedWindowParam) { _attachedWindow = attachedWindowParam; }
    inline virtual void initDefaults() { }
    inline virtual void getEvents(igInterfaceManager *manager) { }
};
}
}

#endif
