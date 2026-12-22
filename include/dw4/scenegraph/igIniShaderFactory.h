#ifndef DW4_SCENEGRAPH_IGINISHADERFACTORY_H
#define DW4_SCENEGRAPH_IGINISHADERFACTORY_H

#include "dw4/scenegraph/igShaderFactory.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igObjectStringMap.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringRef.h"
#include "dw4/scenegraph/igInterpretedShaderData.h"

namespace Gap { namespace Sg { class igSimpleShader; } }

namespace Gap {
namespace Sg {
/* Makes shaders from text files: one says what a shader does on this platform, one which parameters it has.
 * 60 bytes. */
class igIniShaderFactory : public igShaderFactory {
public:
    igStringRef _implementationName;               /* +24 */
    igSmartPointer<igRegistry> _implementation;    /* +28 */
    igSmartPointer<igRegistry> _interface;         /* +32 */
    igStringRef _interfaceFileName;                /* +36 */
    int _interfaceSection;                         /* +40 */
    igSmartPointer<igMemoryPool> _mp;              /* +44 */
    igSmartPointer<igInterpretedShaderData> _data; /* +48 */
    igSmartPointer<igObjectStringMap> _cachedObjects; /* +52 */
    igSmartPointer<igObjectStringMap> _fileCache;  /* +56 */
    IG_OBJECT_DEFINE(igIniShaderFactory)
    static igMetaField *k_implementationName;
private:
    static igMetaField *k_fileCache;
    static igMetaField *k_implementation;
    static igMetaField *k_interface;
    static igMetaField *k_interfaceFileName;
    static igMetaField *k_interfaceSection;
    static igMetaField *k_mp;
    static igMetaField *k_data;
    static igMetaField *k_cachedObjects;
public:
    virtual bool configureShader(igSimpleShader *toConfigure, igInterpretedShaderData *configuration, igCapabilityManager *platformCapabilities);
    virtual igStringObjRef getInterfaceParameterString(const char *parameterName);
    virtual void resetFileCache();
    virtual void preloadFileCache();
    virtual void postFileRead();
    virtual void clean();
    igObjectStringMap *getCachedObjects(const char *implementationName);
protected:
    bool loadImplementationFile(bool forceReload);
    bool loadInterfaceFile(bool forceReload);
    igStringRef getConfigurationFileName();
    void cacheConfigFiles(igDriverDatabase::TokenList *tokenStream);
    igSmartPointer<igRegistry> loadRegistryFile(const char *fileName);
    igSmartPointer<igDriverDatabase> loadDriverFile(const char *fileName);
    igSmartPointer<igStringObj> loadTextFile(const char *fileName);
    bool readFieldValue(int objectSection, const char *fieldName, igObject *instance, igMetaField *field, bool &disableCaching);
    igSmartPointer<igObject> readObjectValue(int objectSection, const char *objectName, igMetaObject *objectType, igStringRefList *valueNames);
    igSmartPointer<igObject> generateObject(const char *objectName, bool disableCaching);
    void mapProcessorFields(igShaderProcessor *processor, igObjectList *objects, igStringRefList *objectNames, igStringRefList *processorFieldMap, igStringRefList *processorFieldReversedMap);
    void addChildMappings(igObjectStringMap *userParameters, const char *parameterName, igGroup *group);
    void addUserParameters(igDriverDatabase *driverDB, igObjectStringMap *userParameters);
    void applyConfigurationSettings(const char *configurationFileName, igRegistry *target, int section, igCapabilityManager *platformCapabilities, igObjectStringMap *userParameters);
    bool doConfigure(igSimpleShader *toConfigure, igCapabilityManager *platformCapabilities);
    bool setValueCheck(igObject *target, igMetaField *field, igObject *holder, igDataPumpInterface *dataPumpInterface);
};
}
}

#endif
