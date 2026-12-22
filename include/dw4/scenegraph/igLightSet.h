#ifndef DW4_SCENEGRAPH_IGLIGHTSET_H
#define DW4_SCENEGRAPH_IGLIGHTSET_H

#include "dw4/scenegraph/igNode.h"
#include "dw4/attrs/igLightList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* Places lights in the scene. 32 bytes. */
class igLightSet : public igNode {
public:
    igSmartPointer<igLightList> _lights;           /* +28 */
    IG_OBJECT_DEFINE(igLightSet)
    inline int getLightCount() { return _lights->getCount(); }
    inline void appendLightAttr(igLightAttr *attr) { _lights->append(attr); }
    inline igLightAttr *getLight(int i) { return _lights->get(i); }
private:
    static igMetaField *k_lights;
public:
    virtual void userInstantiate(bool fromPersistentObject);
    virtual unsigned int getInherantFlags();
    virtual void reset();
    virtual void transform(const igMatrix44f &matrix);
};
}
}

#endif
