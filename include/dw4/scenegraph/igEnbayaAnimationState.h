#ifndef DW4_SCENEGRAPH_IGENBAYAANIMATIONSTATE_H
#define DW4_SCENEGRAPH_IGENBAYAANIMATIONSTATE_H

#include "dw4/scenegraph/igAnimationState.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

class PgAnimationContextImp;

namespace Gap {
namespace Sg {
/* An animation state that keeps the decoder of an Enbaya animation. 168 bytes. */
class igEnbayaAnimationState : public igAnimationState {
public:
    PgAnimationContextImp *_context;               /* +160 */
    bool _fastCacheDecodingState;                  /* +164 */
    char _pad165[3];
    IG_OBJECT_DEFINE(igEnbayaAnimationState)
private:
    static igMetaField *k_context;
public:
    static igMetaField *k_fastCacheDecodingState;
    inline void setFastCacheDecodingState(bool fastCacheDecodingStateParam) { _fastCacheDecodingState = fastCacheDecodingStateParam; }
    inline bool getFastCacheDecodingState() const { return _fastCacheDecodingState; }
    virtual void postFileRead();
    virtual void activate();
    virtual void deactivate();
    virtual void preVisit();
    virtual void postVisit();
    static void setEnbayaEnabled(bool mode);
    static igSmartPointer<igEnbayaContextPool> _contextPool;
    static void userRegister();
    static void userUnregister();
    static PgAnimationContextImp *_currentContext;
protected:
    static igGetMetaObjectFunction *_originalAnimationStateProxy;
private:
    static void arkRegisterUser();
public:
    static void _classDestructor();
};
}
}

#endif
