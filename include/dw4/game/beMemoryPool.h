#ifndef DW4_GAME_BEMEMORYPOOL_H
#define DW4_GAME_BEMEMORYPOOL_H

#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igMemoryPoolHandles.h"

/* The pool `handle` names, or `own` when objects allocate from their owner's pool. */
static inline igMemoryPool *choosePool(const igMemoryPoolHandle &handle, igMemoryPool *own) {
    if (g_useOwnerAllocator) {
        return own;
    } else {
        return igGetMemoryPool(handle.value);
    }
}

/* The pool `owner` makes its objects in: its own, or the one `handle` names. */
static inline igMemoryPool *poolFor(const igObject *owner, const igMemoryPoolHandle &handle) {
    igMemoryPool *own = owner->getMemoryPool();
    return g_useOwnerAllocator ? own : igGetMemoryPool(handle);
}

/* The pool a game object makes its objects in: its own, or the first of the game's when objects do not allocate from
 * their owner's pool. */
static inline igMemoryPool *userPool(const igObject *owner) {
    igMemoryPool *own = owner->getMemoryPool();
    return g_useOwnerAllocator ? own : igGetMemoryPool(kIGMemoryPoolHandleUser1);
}

/* The pool a runtime plugin makes its managers in: its own, or the game's pool 0. */
static inline igMemoryPool *pluginPool(const igObject *plugin) {
    igMemoryPool *own = plugin->getMemoryPool();
    return g_useOwnerAllocator ? own : igGetMemoryPool(kIGMemoryPoolHandleUser0);
}

#endif
