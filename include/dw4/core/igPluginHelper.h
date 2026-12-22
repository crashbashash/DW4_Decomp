#ifndef DW4_CORE_IGPLUGINHELPER_H
#define DW4_CORE_IGPLUGINHELPER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igLibraryList.h"
#include "dw4/core/igLibraryLoader.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPluginRepository.h"
#include "dw4/core/igPluginRepositoryList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* Where plugins are looked for, and the ones that are loaded. 24 bytes. */
class igPluginHelper : public igObject {
public:
    igStringRef _pluginExtension;                  /* +8 */
    igSmartPointer<igPluginRepositoryList> _repositoryList; /* +12 */
    igSmartPointer<igLibraryLoader> _libraryLoader; /* +16 */
    igSmartPointer<igLibraryList> _loadedPlugins;  /* +20 */
    IG_OBJECT_DEFINE(igPluginHelper)
private:
    static igMetaField *k_pluginExtension;
public:
    static igMetaField *k_repositoryList;
    static igMetaField *k_libraryLoader;
    static igMetaField *k_loadedPlugins;
    inline void setPluginExtension(const char *pluginExtensionParam) { _pluginExtension = pluginExtensionParam; }
    inline const char *getPluginExtension() const { return _pluginExtension; }
    inline igLibraryLoader *getLibraryLoader() const { return _libraryLoader; }
    void appendRepository(const char *name, const char *location, igPluginRepository::LOCATION_TYPE locationType);
    void appendRepository(const char *name, const char *location);
    inline int getRepositoryCount() const { return _repositoryList->getCount(); }
    inline igPluginRepository *getRepository(int i) const { return _repositoryList->get(i); }
    void loadDefaultRepositories();
    virtual void userRelease();
};
}
}

#endif
