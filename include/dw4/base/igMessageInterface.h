#ifndef DW4_BASE_IGMESSAGEINTERFACE_H
#define DW4_BASE_IGMESSAGEINTERFACE_H

#include "dw4/base/igInterface.h"
#include "dw4/base/igMessageList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Opt {
/* 36 bytes */
class igMessageInterface : public igInterface {
public:
    igSmartPointer<igMessageList> _messages;       /* +32 */
    IG_OBJECT_DEFINE(igMessageInterface)
private:
    static igMetaField *k_messages;
public:
    virtual void userResetFields(bool resetPersistent);
};
}
}

#endif
