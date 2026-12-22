#ifndef DW4_GFX_IGVERTEXDATA_H
#define DW4_GFX_IGVERTEXDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Gfx {
/* One component of an igVertexArray2: its values, what they mean and which of several it is. 36 bytes. */
class igVertexData : public igNamedObject {
public:
    enum IG_VERTEX_COMPONENT_TYPE { IG_VERTEX_COMPONENT_NONE, IG_VERTEX_COMPONENT_POSITION, IG_VERTEX_COMPONENT_COLOR, IG_VERTEX_COMPONENT_NORMAL, IG_VERTEX_COMPONENT_TEXCOORD, IG_VERTEX_COMPONENT_WEIGHT, IG_VERTEX_COMPONENT_INDEX, IG_VERTEX_COMPONENT_BINORMAL, IG_VERTEX_COMPONENT_TANGENT, IG_VERTEX_COMPONENT_SIZE, IG_VERTEX_COMPONENT_CUSTOM };
    igSmartPointer<igDataList> _data;              /* +12 */
    IG_VERTEX_COMPONENT_TYPE _componentType;       /* +16 */
    unsigned int _componentIndex;                  /* +20 */
    unsigned int _componentSize;                   /* +24 */
    int _userID;                                   /* +28 */
    unsigned int _componentFraction;               /* +32 */
    IG_OBJECT_DEFINE(igVertexData)
protected:
    static igMetaField *k_data;
    static igMetaField *k_componentType;
    static igMetaField *k_componentIndex;
    static igMetaField *k_componentSize;
    static igMetaField *k_userID;
    static igMetaField *k_componentFraction;
public:
    static igMetaEnum *getIG_VERTEX_COMPONENT_TYPEMetaEnum();
private:
    static igMetaEnum *IG_VERTEX_COMPONENT_TYPE_Meta;
public:
    inline void setComponentIndex(unsigned int componentIndexParam) { _componentIndex = componentIndexParam; }
    inline unsigned int getComponentIndex() const { return _componentIndex; }
    inline void setComponentSize(unsigned int componentSizeParam) { _componentSize = componentSizeParam; }
    inline unsigned int getComponentSize() const { return _componentSize; }
    inline void setUserID(int userIDParam) { _userID = userIDParam; }
    inline int getUserID() const { return _userID; }
    inline void setComponentFraction(unsigned int componentFractionParam) { _componentFraction = componentFractionParam; }
    inline unsigned int getComponentFraction() const { return _componentFraction; }
};
}
}

#endif
