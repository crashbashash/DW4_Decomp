#ifndef DW4_IGMEMORYPOOLVIEW_H
#define DW4_IGMEMORYPOOLVIEW_H
/* igMemoryPoolView is a view of the Alchemy pool (the reflected layout is igMemoryPool in dw4/support/reflected.h)
 * that adds its virtuals, slots 0-96 of the igMemoryPool table, under the kit's names (alchemy-kit_202309
 * igCore/igMemoryPool.h). MWCC keeps two header words ahead of the slots, so slot N sits at 8 + 4 * N and is the
 * pool classes' vfunc_(N + 2). The pool classes append their own slots from 97 on. */
#include "dw4/core/igMemoryPoolType.h"
#include "dw4/core/igMemoryPoolType.h"
class igResult;
struct igMetaObject;
namespace Gap { namespace Core { class igMemoryPoolInfo; } }
class igMemoryPoolView {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6();
    virtual void userConstruct(int flag);                                        /* slot 7, byte 36: igObject's */
    virtual void d8();
    virtual void initDefaults();                                                     /* slot 9, byte 44: igObject's */
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual igMetaObject *getMeta();                                             /* slot 20, byte 88 */
    virtual int allocationFailure(unsigned int size, int attempt);                        /* slot 21, byte 92: out-of-memory hook */
#ifndef long
    virtual igResult setRawMemoryForPool(int buffer, long long size, int owned);            /* slot 22, byte 96 */
#else
    virtual void setRawMemoryForPool();
#endif
    virtual void usesAlchemyRawMemory();
    virtual int getRawMemoryForPool(...);                                                   /* slot 24, byte 104: the raw memory block; callers pass a stray argument or none */
    virtual int trim(int);                                                       /* slot 25, byte 108 */
    virtual int trimAll(int level);                                         /* slot 26, byte 112: asked for memory back when the system has none; nonzero when it freed some */
    virtual int usesRawMemory();                                          /* slot 27, byte 116 */
    virtual void activate();                                                     /* slot 28, byte 120 */
    virtual void reset();                                                     /* slot 29, byte 124 */
    virtual int deactivate();                                                      /* slot 30, byte 128 */
    virtual int isActive();                                                      /* slot 31, byte 132 */
    virtual igResult setAutoLockAllocationState(int);                                              /* slot 32, byte 136 */
#ifndef long
    virtual igResult setPoolSize(long long size);                                      /* slot 33, byte 140 */
    virtual long long getPoolSize();                                                /* slot 34, byte 144 */
#else
    virtual void setPoolSize(); virtual void getPoolSize();
#endif
    virtual void setAlignment();
    virtual unsigned short getAlignment();                                           /* slot 36, byte 152 */
    virtual void setElementSize(); virtual void getElementSize();
#ifndef long
    virtual igResult setMaxSize(long long maxSize);                                /* slot 39, byte 164 */
    virtual long long getMaxSize();                                                /* slot 40, byte 168 */
#else
    virtual void setMaxSize(); virtual void getMaxSize();
#endif
    virtual igResult setPreSize(int size);                                         /* slot 41, byte 172 */
    virtual unsigned int getPreSize();                                             /* slot 42, byte 176 */
    virtual igResult configureFromInfo(Gap::Core::igMemoryPoolInfo *info);                           /* slot 43, byte 180 */
    virtual void getLargestAvailableAllocationSize();
#ifndef long
    virtual long long getTotalAllocatedSize();                                                /* slot 45, byte 188 */
    virtual long long getTotalAllocatedSizeWithOverhead();                                                /* slot 46, byte 192 */
    virtual long long getTotalFreeSize();                                                /* slot 47, byte 196 */
#else
    /* The Lua units build with -Dlong=int, which cannot spell the 64-bit return; they never call these. */
    virtual void getTotalAllocatedSize(); virtual void getTotalAllocatedSizeWithOverhead(); virtual void getTotalFreeSize();
#endif
    virtual void updateUserStatistics(int, int, int);                                        /* slot 48, byte 200 */
    virtual void clearLocalStatistics();                                                     /* slot 49, byte 204 */
#ifndef long
    virtual void updateLocalStatistics(long long, long long, int);                            /* slot 50, byte 208: global statistics update */
#else
    virtual void updateLocalStatistics(int, int, int);
#endif
    virtual void *allocElement();                                                    /* slot 51, byte 212: allocate one element */
    virtual void *malloc(unsigned int size);                                   /* slot 52, byte 216 */
    virtual void *mallocAligned(unsigned int size, unsigned short alignment);  /* slot 53, byte 220 */
    virtual void *calloc(int count, int size);                                 /* slot 54, byte 224 */
    virtual void *callocAligned(int count, int size, unsigned short alignment);       /* slot 55, byte 228 */
    virtual void *realloc(void *block, unsigned int size);                    /* slot 56, byte 232 */
    virtual void *reallocAligned(void *block, unsigned int size, unsigned short alignment); /* slot 57, byte 236 */
    virtual int strdup(void *block);
    virtual void *strdupAligned(const char *string, unsigned short alignment);        /* slot 59, byte 244: aligned string copy */
    virtual igResult gangAlloc(int count, unsigned int *sizes, void **blocks);                                  /* slot 60, byte 248 */
    virtual igResult gangAllocAligned(int count, unsigned int *sizes, void **blocks, unsigned short *alignments); /* slot 61, byte 252 */
    virtual void gangFree(int count, void **blocks);                                                            /* slot 62, byte 256 */
    virtual int selfContiguousMalloc(int size);                                    /* slot 63, byte 260 */
    virtual void free(void *block);                                              /* slot 64, byte 264 */
    virtual void igRecordEvent(void *, int, int);                                     /* slot 65, byte 268 */
    virtual void allocElementTracked(); virtual void mallocTracked(); virtual void mallocAlignedTracked(); virtual void callocTracked(); virtual void callocAlignedTracked(); virtual void reallocTracked(); virtual void reallocAlignedTracked();
    virtual void strdupTracked(); virtual void strdupAlignedTracked(); virtual void gangAllocTracked(); virtual void gangAllocAlignedTracked(); virtual void gangFreeTracked(); virtual void selfContiguousMallocTracked(); virtual void freeTracked(); virtual void freeRawTracked();
    virtual void implementsGetMemorySize();
    virtual unsigned int getMemorySize(void *block);                         /* slot 82, byte 336 */
    virtual int contains(void *block);                                     /* slot 83, byte 340 */
    virtual void dump();
    virtual int displayPoolStatistics(int);                                                   /* slot 85, byte 348 */
    virtual void displayOutstandingAllocations();                                                     /* slot 86, byte 352 */
    virtual void *getEventTracker();                                             /* slot 87, byte 356 */
    virtual void setEventTracker(void *tracker);                                        /* slot 88, byte 360 */
    virtual int getMemoryPoolIndex();                                                  /* slot 89, byte 364 */
    virtual void setMemoryPoolIndex(int index);                                        /* slot 90, byte 368 */
    virtual igResult setContainingMemoryPool(char *block, igMemoryPoolView *pool);              /* slot 91, byte 372 */
    virtual unsigned char isReassignable(igMemoryPoolView *pool);                      /* slot 92, byte 376: may `pool` alias this pool */
    virtual void getMemoryBlockMemoryPoolIndex();
    virtual void loadPoolMemoryMap(int list);                                             /* slot 94, byte 384 */
    virtual void bootstrapInit();                                                     /* slot 95, byte 388: prepares a new pool before activate */
    virtual void bootstrapReset();                                                     /* slot 96, byte 392 */
};
#endif
