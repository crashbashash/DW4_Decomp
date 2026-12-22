#ifndef DW4_BASE_IGITEMBASE_H
#define DW4_BASE_IGITEMBASE_H

#include "dw4/base/igBase.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

struct igParameterSet;
struct igParameterSetConstraintList;

namespace Gap {
namespace Opt {
/* Functions for the objects of one class, called by name. An igItemInterface makes the item. 32 bytes. */
class igItemBase : public igBase {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igItemBase)
protected:
    virtual void userSetupInput(igParameterSet *input);
    virtual void userSetupOutput(igParameterSet *output);
public:
    virtual igSmartPointer<igParameterSetConstraintList> getConstraints();
    virtual igSmartPointer<igParameterSet> apply(igStringRef functionName, igParameterSet *parameterSet);
    virtual igMetaObject *getInterfacedType() = 0;
    virtual bool getRecursiveInterface();
    virtual bool getRegisterInterface();
    virtual igStringRef getInterfaceName() = 0;
};
}
}

#endif
