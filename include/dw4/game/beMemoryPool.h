#ifndef DW4_BEMEMORYPOOL_H
#define DW4_BEMEMORYPOOL_H

#include "dw4/support/reflected.h"
#include "dw4/core/igMemoryPoolContext.h"

/* The pool a game object makes its objects in: its own, or the first of the game's when objects do not allocate from
 * their owner's pool. */
static inline igMemoryPoolView *userPool(const Gap::Core::igObject *owner) {
    igMemoryPoolView *own = owner->getMemoryPool();
    return g_useOwnerAllocator != 0 ? own : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* The pool a runtime plugin makes its managers in: its own, or the game's pool 0. */
static inline igMemoryPoolView *pluginPool(const Gap::Core::igObject *plugin) {
    igMemoryPoolView *own = plugin->getMemoryPool();
    return g_useOwnerAllocator != 0 ? own : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0);
}

#endif
