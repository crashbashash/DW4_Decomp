namespace Gap {
namespace Insight {

void igSerialScheduler::update()
{
    unsigned int count = _managerList->getCount();
    int i;

    _cachedManagerList->setCount(count);
    /* matching construct: the manager is read through the ordered list's igObjectList with the int index (the
     * template's get takes an unsigned one, and retail shares one scaled index between the read and the set). */
    for (i = 0; i < count; i++) {
        _cachedManagerList->set(i, (igInfoManager *)_managerList->_objectList->get(i));
    }
    for (i = 0; i < count; i++) {
        _cachedManagerList->get(i)->update();
    }
    _cachedManagerList->setCount(0);
}

void igSerialScheduler::schedule(igInfoManager *manager)
{
    _managerList->appendUnique(manager);
}

void igSerialScheduler::unschedule(igInfoManager *manager)
{
    _managerList->remove(manager);
}

/* Whether the scheduler already holds manager. */
bool igSerialScheduler::isScheduled(igInfoManager *manager)
{
    return _managerList->find(manager) >= 0;
}

void igSerialScheduler::appendDependency(const void *before, const void *after)
{
    _managerList->appendDependency(before, after);
}

void igSerialScheduler::removeDependency(const void *before, const void *after)
{
    _managerList->removeDependency(before, after);
}

void igSerialScheduler::removeAllDependencies(const void *object)
{
    _managerList->removeAllDependencies(object);
}

igViewerDefaults::igViewerDefaults()
#define DEFAULT_FIELD(TYPE, NAME, VALUE, REG, CL, COMM) NAME(VALUE),
    :
#include "dw4/insight/DefaultFields.h"
#undef DEFAULT_FIELD
      _count(0)
{
    loadFromRegistry();
}

/* An option's registry value, what it holds already where the registry has none. */
static inline void readOption(::igRegistry *registry, int section, const char *key, igStringRef &value)
{
    igGetRegistryValue_String(registry, section, key, &value.p, value.p, 0);
}
static inline void readOption(::igRegistry *registry, int section, const char *key, bool &value)
{
    igGetRegistryValue_Bool(registry, section, key, (unsigned char *)&value, value, 0);
}
static inline void readOption(::igRegistry *registry, int section, const char *key, int &value)
{
    igGetRegistryValue_Int(registry, section, key, &value, value, 0);
}
static inline void readOption(::igRegistry *registry, int section, const char *key, float &value)
{
    igGetRegistryValue_Float(registry, section, key, &value, 0, value);
}
static inline void readOption(::igRegistry *registry, int section, const char *key, igVec3f &value)
{
    igGetRegistryValue_Vec3f(registry, section, key, value.vec, value.vec, 0);
}
static inline void readOption(::igRegistry *registry, int section, const char *key, igVec4f &value)
{
    igGetRegistryValue_Vec4f(registry, section, key, value.vec, value.vec, 0);
}

void igViewerDefaults::loadFromRegistry()
{
    int section;
    ::igRegistry *registry = g_objectSystem->configRegistry;
    section = ((igRegistry *)registry)->findSection((char *)"INSIGHT", 0);
    if (section < 0) {
        section = ((igRegistry *)registry)->findSection((char *)"Viewer", 0);
        if (section < 0)
            return;
    }
#define DEFAULT_FIELD(TYPE, NAME, VALUE, REG, CL, COMM) \
    { const char *key = REG; if (key) readOption(registry, section, key, NAME); }
#include "dw4/insight/DefaultFields.h"
#undef DEFAULT_FIELD
}
}
}
