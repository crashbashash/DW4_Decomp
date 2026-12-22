#ifndef DW4_CORE_IGCONTEXT_H
#define DW4_CORE_IGCONTEXT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igContextExtInfoList.h"
#include "dw4/core/igContextExtList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* What belongs to one device and offers extensions of itself by their class; the base of the visual context.
 * 20 bytes. */
class igContext : public igObject {
public:
    igSmartPointer<igContextExtInfoList> _pExtList; /* +8 */
    int _iNumExts;                                 /* +12 */
    igSmartPointer<igContextExtList> _pExtInstances; /* +16 */
    IG_ABSTRACT_OBJECT_DEFINE(igContext)
protected:
    static igMetaField *k_pExtList;
    static igMetaField *k_iNumExts;
    static igMetaField *k_pExtInstances;
public:
    void generateExtList();
    const igMetaObject *getExtMeta(char *pExtName);
    igContextExt *findExtInstance(const igMetaObject *extMeta);
    virtual void makeCurrent();
    virtual bool isCurrent() const;
    virtual const igContextExtInfoList *getExtList();
    virtual igContextExt *getExt(char *pExtName);
    inline virtual void detectDriverDatabaseProperties(igDriverDatabase *driverDB) {}
};
}
}

#endif
