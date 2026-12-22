#ifndef DW4_ATTRS_IGTEXTUREMATRIXATTR_H
#define DW4_ATTRS_IGTEXTUREMATRIXATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Attrs {
/* 84 bytes */
class igTextureMatrixAttr : public igVisualAttribute {
public:
    igMatrix44f _m;                                /* +12 */
    int _unitID;                                   /* +76 */
    short _outputElementCount;                     /* +80 */
    bool _isProjective;                            /* +82 */
    char _pad83[1];
    IG_OBJECT_DEFINE(igTextureMatrixAttr)
private:
    static igMetaField *k_m;
    static igMetaField *k_unitID;
    static igMetaField *k_outputElementCount;
    static igMetaField *k_isProjective;
    static void synchronizeCachedUnitID(igObject *obj);
public:
    virtual void apply(igVisualContext *vc);
    virtual void setMatrix(const igMatrix44f &matrix);
    inline igMatrix44f *getMatrix() { return (igMatrix44f *)((char *)this + k_m->_offset); }
    inline void setOutputElementCount(int n) { _outputElementCount = (short)n; }
    inline int getOutputElementCount() const { return _outputElementCount; }
    inline void setProjectiveState(bool en) { _isProjective = en; }
    inline bool getProjectiveState() const { return _isProjective; }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_unitID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
};
}
}

#endif
