#ifndef DW4_SCENEGRAPH_IGSHADERINFO_H
#define DW4_SCENEGRAPH_IGSHADERINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igShaderFactoryList.h"

namespace Gap {
namespace Sg {
/* The shader factories of a program or a file. 24 bytes. */
class igShaderInfo : public igInfo {
public:
    igSmartPointer<igShaderFactoryList> _factoryList; /* +20 */
    IG_OBJECT_DEFINE(igShaderInfo)
private:
    static igMetaField *k_factoryList;
public:
    inline igShaderFactoryList *getFactoryList() const { return _factoryList; }
    virtual bool attemptResolve(igDirectory *parentDir, void *ref);
    virtual void *resolve(const char *key);
    static void userRegister();
    static void userUnregister();
private:
    static void _classDestructor();
    static void arkRegisterUser();
};
}
}

#endif
