#ifndef DW4_CORE_IGINFO_H
#define DW4_CORE_IGINFO_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* What leads into the objects of a directory: asked for a name, it gives the object. 20 bytes. */
class igInfo : public igNamedObject {
public:
    igDirectory *_directory;                       /* +12 */
    bool _resolveState;                            /* +16 */
    char _pad17[3];
    IG_OBJECT_DEFINE(igInfo)
private:
    static igMetaField *k_directory;
public:
    static igMetaField *k_resolveState;
    inline void setDirectory(igDirectory *directoryParam) { _directory = directoryParam; }
    inline const igDirectory *getDirectory() const { return _directory; }
    inline void setResolveState(bool resolveStateParam) { _resolveState = resolveStateParam; }
    inline bool getResolveState() const { return _resolveState; }
    virtual bool attemptResolve(igDirectory *parentDir, void *ref);
    virtual void *resolve(const char *key);
};
}
}

#endif
