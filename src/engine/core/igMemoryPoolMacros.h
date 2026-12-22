#ifndef DW4_IGMEMORYPOOLMACROS_H
#define DW4_IGMEMORYPOOLMACROS_H

#include "dw4/core/igReportHandler.h"

/* What kFillMemory writes into a new block, and into a freed one. */
enum { kNewMemoryFill = 0xCD, kFreedMemoryFill = 0xFD };

/* The memory pools' reports and checks: the kit's macros (alchemy-kit_202309 igCore/igMemoryPool.h), with this
 * version's bodies and messages. An error prints the pool's statistics first; a check is only made when the pool's heap
 * integrity level asks for it. */
#define IG_MEMORY_POOL_REPORT_ERROR(msg) \
    if (testMessageLevel(kErrorMessages)) { \
        igDisplayMemoryPoolStatistics(0, (igMemoryPool *)this); \
        IG_REPORT_ALWAYS(NOTICE, msg); \
    }
#define IG_MEMORY_POOL_REPORT_WARNING(msg) \
    if (testMessageLevel(kWarningMessages)) { \
        IG_REPORT_ALWAYS(NOTICE, msg); \
    }
#define IG_MEMORY_POOL_REPORT_NOTIFICATION(msg) \
    if (testMessageLevel(kNotifications)) { \
        IG_REPORT_ALWAYS(NOTICE, msg); \
    }

#define IG_MEMORY_POOL_ASSERT(condition) IG_MEMORY_POOL_ASSERT_MESSAGE(condition, (#condition))
#define IG_MEMORY_POOL_ASSERT_MESSAGE(condition, message) \
    if (testHeapIntegrityCheckLevel(kLightChecking) && testMessageLevel(kErrorMessages)) { \
        if (!(condition)) \
            IG_MEMORY_POOL_REPORT_ERROR(message) \
    }

/* Whether `p` can be one of the pool's blocks: in its address range, with its index, and ending inside the range. */
#define IG_MEMORY_POOL_QUICK_BLOCK_CHECK(p) \
    ((char *)(p) >= (char *)getLowestAddress() \
        && (char *)(p) < (char *)getHighestAddress() \
        && (p)->getMemoryPoolIndex() == _poolIndex \
        && (p)->getSize() < 0x20000000U \
        && (char *)(p) + (p)->getSize() <= (char *)getHighestAddress())
#define IG_MEMORY_POOL_ASSERT_QUICK_BLOCK_CHECK(p, msg) \
    IG_MEMORY_POOL_ASSERT_MESSAGE(IG_MEMORY_POOL_QUICK_BLOCK_CHECK(p), \
        ("igArenaMemoryPool::%s - Possibly corrupt memory block at: 0x%x", msg, p))

#define IG_MEMORY_POOL_ERROR_MESSAGE(msg) \
    ("igArenaMemoryPool: %s", msg)
#define IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE(msg, address) \
    ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", address, msg)
#define IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS(msg, address, arg) \
    ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", address, msg, arg)

#define IG_MEMORY_POOL_CHECK_LIGHT(call) \
    if (testHeapIntegrityCheckLevel(kLightChecking)) call
#define IG_MEMORY_POOL_CHECK_MODERATE(call) \
    if (testHeapIntegrityCheckLevel(kModerateChecking)) call
#define IG_MEMORY_POOL_CHECK_HEAVY(call) \
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) call

/* This version only tests the callback; the kit's calls it. */
#define IG_MEMORY_TRIGGER_CHECK(pool, allocationFlag, address, size) \
    if (_triggerCheckCallback) \
        { igArenaTriggerCheck(pool, allocationFlag, address, size); }

/* Whether a pool-option bit is set, as 0 or 1. */
static inline int hasPoolOption(int flags, int mask) { return (flags & mask) != 0; }

#endif
