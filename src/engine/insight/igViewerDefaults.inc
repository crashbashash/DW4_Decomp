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
