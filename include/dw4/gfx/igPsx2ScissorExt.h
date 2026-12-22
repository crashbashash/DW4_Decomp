#ifndef DW4_GFX_IGPSX2SCISSOREXT_H
#define DW4_GFX_IGPSX2SCISSOREXT_H

#include "dw4/gfx/igScissorExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 44 bytes */
class igPsx2ScissorExt : public igScissorExt {
public:
    igPsx2VisualContext *_context;                 /* +20 */
    bool _scissorEnable;                           /* +24 */
    char _pad25[3];
    int _scissorOrgX;                              /* +28 */
    int _scissorOrgY;                              /* +32 */
    int _scissorWidth;                             /* +36 */
    int _scissorHeight;                            /* +40 */
    IG_OBJECT_DEFINE(igPsx2ScissorExt)
protected:
    static igMetaField *k_context;
    static igMetaField *k_scissorEnable;
    static igMetaField *k_scissorOrgX;
    static igMetaField *k_scissorOrgY;
    static igMetaField *k_scissorWidth;
    static igMetaField *k_scissorHeight;
public:
    virtual void setContext(igContext *context);
    virtual void setState(bool enable);
    virtual bool getState() const;
    virtual void setWindow(int orgX, int orgY, int width, int height);
    virtual void getWindow(int &orgX, int &orgY, int &width, int &height) const;
};
}
}

#endif
