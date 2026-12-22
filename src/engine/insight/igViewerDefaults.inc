namespace Gap {
namespace Insight {

igViewerDefaults *igViewerDefaults::_instance;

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
template <class T> static inline void readOption(igRegistry *registry, int section, const char *key, T &value)
{
    igGetRegistryValue(registry, section, key, value, value);
}

void igViewerDefaults::loadFromRegistry()
{
    int section;
    igRegistry *registry = ArkCore->getRegistry();
    section = registry->findSection((char *)"INSIGHT", 0);
    if (section < 0) {
        section = registry->findSection((char *)"Viewer", 0);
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
