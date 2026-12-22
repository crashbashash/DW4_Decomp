#ifndef DW4_GAME_PARTICLETIMER_H
#define DW4_GAME_PARTICLETIMER_H

#include "dw4/scenegraph/igGeometry.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* Gives the particles below it a clock that can be started and stopped. 64 bytes. */
class ParticleTimer : public igGeometry {
public:
    bool _timeRunning;                             /* +44 */
    char _pad45[3];
    long long _timeBias;                           /* +48 */
    long long _time;                               /* +56 */
    IG_OBJECT_DEFINE(ParticleTimer)
    static igMetaField *k_timeRunning;
    static igMetaField *k_timeBias;
    static igMetaField *k_time;
    virtual void userResetFields(bool resetPersistent);
    Gap::Sg::IG_TRAVERSAL_RETURN traverse(igCommonTraversal *traversal);
    static void userRegister();
private:
    static Gap::Sg::IG_TRAVERSAL_RETURN traversalFunction(igTraversal *traversal, igObject *node);
public:
    static void arkRegisterUser();
};
}
}

#endif
