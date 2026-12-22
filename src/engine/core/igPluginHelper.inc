namespace Gap {
namespace Core {

void igPluginHelper::appendRepository(const char *name, const char *location, igPluginRepository::LOCATION_TYPE locationType)
{
    char *interned; /* matching construct: setLocation written out, the text declared before the repository — their registers */
    igPluginRepository *target;
    igSmartPointer<igPluginRepository> repository = igPluginRepository::_instantiateRefFromPool(getMemoryPool());
    repository.p->setName(name);
    target = repository.p;
    interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString(location);
    releaseString(target->_location.p);
    target->_location.p = interned;
    repository.p->setLocationType(locationType);
    _repositoryList->append(repository);
}
}
}

const char *g_alchemyRootToken = "$(AlchemyRoot)";
const char *g_applicationRootToken = "$(ApplicationRoot)";

namespace Gap {
namespace Core {

/* A location below $(AlchemyRoot) or $(ApplicationRoot) is kept without that root, its type naming the root. */
void igPluginHelper::appendRepository(const char *name, const char *location)
{
    static const int alchemyRootLength = strlen(g_alchemyRootToken);
    static const int applicationRootLength = strlen(g_applicationRootToken);
    igSmartPointer<igPluginRepository> repository = igPluginRepository::_instantiateRefFromPool(getMemoryPool());
    repository.p->setName(name);
    if (strncmp(location, g_alchemyRootToken, alchemyRootLength) == 0) {
        repository.p->setLocation(location + alchemyRootLength);
        repository.p->setLocationType(igPluginRepository::ALCHEMY_BASE);
    } else if (strncmp(location, g_applicationRootToken, applicationRootLength) == 0) {
        repository.p->setLocation(location + applicationRootLength);
        repository.p->setLocationType(igPluginRepository::APPLICATION_BASE);
    } else {
        repository.p->setLocation(location);
        repository.p->setLocationType(igPluginRepository::ABSOLUTE_BASE);
    }
    _repositoryList->append(repository);
}

/* Adds the repositories of the registry's PLUGINS section, each entry a name and its locations. */
void igPluginHelper::loadDefaultRepositories()
{
    igRegistry *registry = ArkCore->getRegistry();
    int section = registry->findSection("PLUGINS", true);
    if (section >= 0) {
        unsigned int count = registry->getKeyCount(section);
        for (unsigned int i = 0; i < count; i++) {
            igStringObjRef name;
            if (!registry->getKeyName(section, i, name)) {
                continue;
            }
            igSmartPointer<igStringRefList> locations = igStringRefList::_instantiateRefFromPool(getMemoryPool());
            if (!registry->getValue(section, name->getBuffer(), locations, 0)) {
                continue;
            }
            for (int j = 0; j < locations->getCount(); j++) {
                appendRepository(name->getBuffer(), locations->get(j));
            }
        }
    }
}

void igPluginHelper::userRelease()
{
    int count = _loadedPlugins->getCount();
    for (int i = 0; i < count; i++) {
        _libraryLoader->unload(igSmartPointer<igLibrary>(_loadedPlugins->get(i)));
    }
}
}
}
