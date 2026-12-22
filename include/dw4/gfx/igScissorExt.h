#ifndef DW4_GFX_IGSCISSOREXT_H
#define DW4_GFX_IGSCISSOREXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* Limits drawing to a rectangle of the screen. 20 bytes. */
class igScissorExt : public igContextExt {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igScissorExt)
    virtual void setState(bool enable) = 0;
    virtual bool getState() const = 0;
    virtual void setWindow(int orgX, int orgY, int width, int height) = 0;
    virtual void getWindow(int &orgX, int &orgY, int &width, int &height) const = 0;
};
}
}

#endif
