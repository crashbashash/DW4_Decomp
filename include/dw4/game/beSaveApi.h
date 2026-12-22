#ifndef DW4_GAME_BESAVEAPI_H
#define DW4_GAME_BESAVEAPI_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSaveMemoryObj.h"
#include "dw4/game/saveResult.h"

namespace Gap {
namespace Bec {
/* The base of one job on a memory card, which is asked for its progress every frame: find, read, write, format.
 * 64 bytes. */
class beSaveApi : public igObject {
public:
    int _dummyCount;                               /* +8 */
    int _orderType;                                /* +12 */
    bool _isConAllChk;                             /* +16 */
    char _pad17[3];
    int _connect;                                  /* +20 */
    API_RESULT _result;                              /* +24 */
    bool _isEnd;                                   /* +28 */
    char _pad29[3];
    int _st0;                                      /* +32 */
    int _st1;                                      /* +36 */
    int _st2;                                      /* +40 */
    int _st3;                                      /* +44 */
    igSmartPointer<beSaveMemoryObj> _imageWork;    /* +48 */
    igSmartPointer<beSaveMemoryObj> _mountWork;    /* +52 */
    igSmartPointer<beSaveMemoryObj> _iconWork;     /* +56 */
    int _retryCount;                               /* +60 */
    IG_ABSTRACT_OBJECT_DEFINE(beSaveApi)
    static igMetaField *k_orderType;
    static igMetaField *k_isConAllChk;
    static igMetaField *k_connect;
    static igMetaField *k_result;
    static igMetaField *k_isEnd;
    static igMetaField *k_dummyCount;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    static igMetaField *k_imageWork;
    static igMetaField *k_mountWork;
    static igMetaField *k_iconWork;
    virtual void userRelease();
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void start(beSvDeliver *deliver) = 0;
    virtual bool update() = 0;
    virtual void report(beSvDeliver *deliver) = 0;
    virtual int checksum(int *data, int size);
    int getPhase() const { return _st0; }
    int getStep() const { return _st1; }
    void firstStep() { _st3 = 0; _st2 = 0; _st1 = 0; }
    void nextPhase() { _st0 = _st0 + 1; firstStep(); }
    void nextStep() { _st1 = getStep() + 1; _st3 = 0; _st2 = 0; }
    void setStep(int step) { _st1 = step; _st3 = 0; _st2 = 0; }
    void nextSubStep() { _st2 = _st2 + 1; _st3 = 0; }
    void setSubStep(int step) { _st2 = step; _st3 = 0; }
    bool mayRetry() const { return _retryCount < 3; }
    void finish(API_RESULT result) { _result = result; _isEnd = 1; }
};
}
}

#endif
