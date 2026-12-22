#ifndef DW4_SCENEGRAPH_IGSHADERFACTORY_H
#define DW4_SCENEGRAPH_IGSHADERFACTORY_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"

namespace Gap { namespace Sg { class igSimpleShader; } }

namespace Gap {
namespace Sg {
/* Makes a shader's data and processor by the shader's name. 24 bytes. */
class igShaderFactory : public igNamedObject {
public:
    enum FILE_CACHING_MODE { NO_CACHING, NON_PERSISTENT_CACHE, PERSISTENT_CACHE, GLOBAL_CACHE };
    igSmartPointer<igNamedObjectList> _attrNames;  /* +12 */
    igSmartPointer<igNamedObjectList> _attrTypes;  /* +16 */
    FILE_CACHING_MODE _fileCachingMode;            /* +20 */
    IG_OBJECT_DEFINE(igShaderFactory)
    static igMetaEnum *getFILE_CACHING_MODEMetaEnum();
private:
    static igMetaEnum *FILE_CACHING_MODE_Meta;
    static igMetaField *k_attrNames;
    static igMetaField *k_attrTypes;
protected:
    static igMetaField *k_fileCachingMode;
public:
    inline const igNamedObjectList *getAttrNames() const { return _attrNames; }
    inline const igNamedObjectList *getAttrTypes() const { return _attrTypes; }
    virtual bool configureShader(igSimpleShader *toConfigure, igInterpretedShaderData *configuration, igCapabilityManager *platformCapabilities);
    virtual igStringObjRef getInterfaceParameterString(const char *parameterName);
    virtual void setFileCachingMode(FILE_CACHING_MODE mode);
    inline FILE_CACHING_MODE getFileCachingMode() const { return _fileCachingMode; }
    virtual void resetFileCache();
    inline virtual void preloadFileCache() {}
};
}
}

#endif
