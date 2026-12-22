#ifndef DW4_GAME_BELOADINGNODE_H
#define DW4_GAME_BELOADINGNODE_H

#include "dw4/game/beNodeAnim.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* The scene shown while a stage loads: an animation that repeats, may end once it has played long enough, and is then
 * stopped. 128 bytes. */
class beLoadingNode : public beNodeAnim {
public:
    long long _lockTime;                           /* +112 */
    long long _playLimitTime;                      /* +120 */
    IG_OBJECT_DEFINE(beLoadingNode)
    static igMetaField *k_lockTime;
    static igMetaField *k_playLimitTime;
    void lock();
    bool isPastPlayLimit() const;
    static void userRegister();
private:
    static Gap::Sg::IG_TRAVERSAL_RETURN traversalFunction(igTraversal *traversal, igObject *node);
public:
    static void arkRegisterUser();
};
}
}

#endif
