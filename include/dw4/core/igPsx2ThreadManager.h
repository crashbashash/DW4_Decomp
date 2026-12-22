#ifndef DW4_CORE_IGPSX2THREADMANAGER_H
#define DW4_CORE_IGPSX2THREADMANAGER_H

#include "dw4/core/igThreadManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 16 bytes */
class igPsx2ThreadManager : public igThreadManager {
public:
    IG_OBJECT_DEFINE(igPsx2ThreadManager)
    virtual void initDefaults();
    virtual igThread *getCallingThread() const;
protected:
    virtual void addThread(igThread *thread);
public:
    virtual void removeThread(igThread *thread);
    void finishThread(igPsx2Thread *thread);
};
}
}

#endif
