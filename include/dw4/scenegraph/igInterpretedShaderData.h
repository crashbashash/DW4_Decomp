#ifndef DW4_SCENEGRAPH_IGINTERPRETEDSHADERDATA_H
#define DW4_SCENEGRAPH_IGINTERPRETEDSHADERDATA_H

#include "dw4/scenegraph/igTransientShaderData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igObjectStringMap.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igShaderFactory.h"

namespace Gap {
namespace Sg {
/* The data of a shader made from text files, with the objects that the files name. 32 bytes. */
class igInterpretedShaderData : public igTransientShaderData {
public:
    igSmartPointer<igShaderFactory> _factory;      /* +24 */
    igSmartPointer<igObjectStringMap> _objectMappings; /* +28 */
    IG_OBJECT_DEFINE(igInterpretedShaderData)
private:
    static igMetaField *k_factory;
    static igMetaField *k_objectMappings;
public:
    inline void setFactory(igShaderFactory *factoryParam) { _factory = factoryParam; }
    inline void setObjectMappings(igObjectStringMap *objectMappingsParam) { _objectMappings = objectMappingsParam; }
    inline igShaderFactory *getFactory() { return _factory; }
    inline igObjectStringMap *getObjectMappings() { return _objectMappings; }
};
}
}

#endif
