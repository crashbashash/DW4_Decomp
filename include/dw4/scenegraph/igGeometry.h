#ifndef DW4_SCENEGRAPH_IGGEOMETRY_H
#define DW4_SCENEGRAPH_IGGEOMETRY_H

#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/attrs/igRenderListAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* A set of attributes that is drawn: vertices, and the state they need. 44 bytes. */
class igGeometry : public igAttrSet {
public:
    igSmartPointer<igRenderListAttr> _renderList;  /* +40 */
    IG_OBJECT_DEFINE(igGeometry)
private:
    static igMetaField *k_trigger;
public:
    static igMetaField *k_renderList;
    static void userRegister();
    virtual void postFileRead();
    virtual void transform(const igMatrix44f &matrix);
    virtual void setFlags(int flags, const bool b);
    virtual void setFlags(int flags);
    virtual void reset();
    void updateUsageFlags(unsigned int flag, bool setUsageFlag);
    inline virtual bool isChildrenOrdered() const { return true; }
    virtual unsigned int getTotalTriangles() const;
private:
    static void arkRegisterUser();
public:
    static igMetaField *k_geoSet;
};
}
}

#endif
