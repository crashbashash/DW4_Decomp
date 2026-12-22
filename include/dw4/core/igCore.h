#ifndef DW4_CORE_IGCORE_H
#define DW4_CORE_IGCORE_H

/* The core library's shared types (alchemy-kit_202309 include/igCore/igCore.h). */
#ifdef __cplusplus
namespace Gap {
/* An enumeration's value (alchemy-kit_202309 include/igGap.h). */
typedef int igEnum;
/* A list's element comparison: each argument points at an element (or the searched item), and the result is 0
 * for equal ones, negative when the first sorts before the second. This engine's form takes no user data. */
typedef int (igCompareFunction)(const void *argument1, const void *argument2);
namespace Core {
/* A dependency pair, igDependencyList's element (alchemy-kit_202309 igCore/igDependencyOrderedList.h). */
class igDependency {
public:
    const void *_before;
    const void *_after;
    inline igDependency() : _before(0), _after(0) {}
    inline igDependency(const void *before, const void *after) : _before(before), _after(after) {}
    inline bool operator==(const igDependency &other) const {
        return _before == other._before && _after == other._after;
    }
};
/* Why a pool cannot serve a request (alchemy-kit_202309 igCore/igMemoryPool.h). */
enum igAllocationFailureReason {
    kAllocationFailureUnknown,
    kAllocationFailureMaxSizeExceeded,
    kAllocationFailurePoolExhausted,
    kAllocationFailureSystemMemoryExhausted,
    kAllocationFailureMemoryOperationInhibited,
    kAllocationFailurePreSizeReached
};
/* Asked when a pool cannot serve a request: nonzero when there is room now and the pool shall try again. */
typedef int (*igAllocationFailureCallback)();
class igInternalMemoryPoolList;
/* A block of a pool (the kit's igMemoryRef is a pointer to it), and a memory event as the tracker records it. */
class igMemory;
class igEventData;
/* A code address, and a call stack: return addresses ended by a zero (alchemy-kit_202309
 * igCore/igCallStackTracer.h). */
typedef unsigned int igCodeAddress;
typedef const igCodeAddress *igCallStack;

class igExternalDirEntry;
/* An external entry's load callback (alchemy-kit_202309 igCore/igExternalDirEntry.h). */
typedef bool igResolveFunction(igExternalDirEntry *externalEntry);
/* A library's registration function (alchemy-kit_202309 igCore/igLibrary.h). */
typedef void igRegisterFunction();
typedef igRegisterFunction *igRegisterFunctionPtr;
/* An asynchronous call's completion callback (alchemy-kit_202309 igCore/igFile.h): the id the call was given
 * and its result. */
typedef void igIOCallbackFunction(int requestID, int result);
}
namespace Insight {
class igMessage;
}
namespace Core {
class igObject;
}
namespace Insight {
/* A default receiver's handler (alchemy-kit_202309 igInsight/igMessageDefaultReceiver.h). */
typedef void (Core::igObject::*igMessageHandlerFunction)(igMessage *msg);
}
}
#endif

#endif
