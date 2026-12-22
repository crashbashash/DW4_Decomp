#ifndef DW4_IGREGISTRY_H
#define DW4_IGREGISTRY_H

/* The configuration registry is Gap::Core::igRegistry (alchemy-kit_202309 igCore/igRegistry.h); the
 * object system holds one (g_objectSystem->configRegistry). */
struct igRegistry;

extern "C" {
/* Tail-jump copies of the registry's readers in the data-pump library: each reader returns whether the
 * value was found; when it was not, `defaultValue` is stored through the out pointer and, with `create`,
 * written into the registry. */
bool igGetRegistryValue_Int(struct igRegistry *registry, int section, const char *key, int *out, int defaultValue, unsigned char create);
bool igGetRegistryValue_Float(struct igRegistry *registry, int section, const char *key, float *out, unsigned char create, float defaultValue);
bool igGetRegistryValue_StringObj(struct igRegistry *registry, int section, const char *key, struct Gap::Core::igStringObj **out, const char *defaultValue, unsigned char create);
bool igGetRegistryValue_String(struct igRegistry *registry, int section, const char *key, char **out, char *def, unsigned char create);
bool igGetRegistryValue_Bool(struct igRegistry *registry, int section, const char *name, unsigned char *value, unsigned char defaultValue, unsigned char create);
}

namespace Gap {
/* Whether the object system loads the registry file at start; a program may define its own. */
bool igAutoLoadRegistry();
}

#endif
