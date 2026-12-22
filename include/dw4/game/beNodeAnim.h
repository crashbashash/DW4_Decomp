#ifndef DW4_GAME_BENODEANIM_H
#define DW4_GAME_BENODEANIM_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* Repeats a part of its children's animation, as a waiting screen does. 112 bytes. */
class beNodeAnim : public igGroup {
public:
    long long _startTime;                          /* +32 */
    long long _loop1Time;                          /* +40 */
    long long _loop2Time;                          /* +48 */
    long long _stopTime;                           /* +56 */
    bool _isFirstTime;                             /* +64 */
    char _pad65[7];
    long long _time;                               /* +72 */
    float _timeScale;                              /* +80 */
    char _pad84[4];
    long long _timeBias;                           /* +88 */
    long long _beforeTime;                         /* +96 */
    long long _playTime;                           /* +104 */
    IG_OBJECT_DEFINE(beNodeAnim)
    static igMetaField *k_startTime;
    static igMetaField *k_loop1Time;
    static igMetaField *k_loop2Time;
    static igMetaField *k_stopTime;
    static igMetaField *k_isFirstTime;
    static igMetaField *k_time;
    static igMetaField *k_timeScale;
    static igMetaField *k_timeBias;
    static igMetaField *k_beforeTime;
    static igMetaField *k_playTime;
    Gap::Sg::IG_TRAVERSAL_RETURN traverse(igCommonTraversal *traversal);
    void setTime(long long time, long long now);
    long long updateTime(long long now);
    static void userRegister();
private:
    static Gap::Sg::IG_TRAVERSAL_RETURN traversalFunction(igTraversal *traversal, igObject *node);
public:
    static void arkRegisterUser();
};
}
}

#endif
