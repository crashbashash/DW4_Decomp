#ifndef DW4_CORE_LIBRARY_H
#define DW4_CORE_LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObjectDispatchView.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMemoryPoolList.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igReport.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igDependencyOrderedList.h"
#include "dw4/core/igPsx2MediaFile.h"
#include "dw4/core/igDirEntry.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
typedef Gap::Core::igArenaMemoryPool igArenaMemoryPoolView;
typedef Gap::Core::igAliasMemoryPool igAliasMemoryPoolView;
extern "C" {
#include "dw4/support/eekernel.h"
#include "dw4/sony/sif.h"
#define __extension__
#undef __extension__
}
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libdma.h"
#include "dw4/support/softfloat.h"
#include "dw4/p2/p2timer.h"
#include "dw4/game/beFont.h"

/* Reallocates the list to hold `capacity` elements; a capacity below the count is ignored. */
template <class T> static inline void setCapacity(igTDataList<T> *list, int capacity) {
    if (capacity >= list->_count) {
        ((Gap::Core::igDataList *)list)->setCapacity(capacity, sizeof(T));
    }
}

#include "dw4/core/igobject_release.h"
#include "dw4/core/igCharArrayMetaField.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectStringMap.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igResource.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/core/igUnsignedCharArrayMetaField.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/runtime/init_cpp.h"
#include "dw4/sony/libcdvd_calls.h"
/* Releases a reference field through a copy, so the field is read once. */
#define RELEASE_REF(p) do { ::igObject *t_ = (::igObject *)(p); if (t_ != 0) { t_->_refCount = t_->_refCount - 1; if (((unsigned long long)((long long)(int)t_->_refCount << 0x29) >> 0x29) == 0) { igObject_Destroy(t_); } } } while (0)
/* igObject::_refCount as the fields packed into it: the reference count in the low 23 bits, a flag
 * bit, and the owning memory pool's index in the top byte. The views differ only in the width of
 * the access the compiler emits: a word bitfield, a byte store of the pool index, or byte
 * bitfields over the third byte. */
union igRefCountWord {
    int word;
    struct { unsigned count : 23; unsigned rest : 9; } bits;
    struct { unsigned count : 23; unsigned flag : 1; unsigned char poolIndex; } header;
    struct { unsigned count : 23; unsigned flag : 1; unsigned poolIndex : 8; } pooled;
    struct { unsigned char low[2]; unsigned char high : 7; unsigned char flag : 1; unsigned char poolIndex; } bytes;
};
#define EMIT(...) \
    do { \
        if (file) { file->fprintf(__VA_ARGS__); } \
        else { igReport_Printf(__VA_ARGS__); igReport_Flush(); } \
    } while (0)
#define CONTEXT_RECORD_COUNT 46
#define CONTEXT_RECORD_SIZE 0x90
#define CONTEXT_RECORDS_OFFSET 0x14
#define CONTEXT_RECORD_NAME_MAX 0x7F
#define NEW_LARGE_POOL(p) { p = newLargePool(); }
#define NEW_SMALL(p) { p = newSmallPool(); }
#define NEW_POOL(p) { if (g_presetPoolClassName != 0) { if (strcmp(g_presetPoolClassName, "igArenaMemoryPool") == 0) { NEW_LARGE_POOL(p) } else if (strcmp(g_presetPoolClassName, "igMallocMemoryPool") == 0) { NEW_SMALL(p) } else { NEW_LARGE_POOL(p) } } else { NEW_LARGE_POOL(p) } }
#define CONTEXT_NAME_LIMIT 0x7F
#define RC(o) ((unsigned long long)(long long)(int)(o)->_refCount & 0x7fffffULL)
#define RC2(o) ((unsigned long long)(long long)((igObject *)(o))->_refCount & 0x7fffffULL)
#define RESERVED(n) virtual void reserved_##n()
#define OFF(p) (((igArenaChunk *)(p))->big == 0 ? 4 : 12)
#define NEXT(p) (*(int *)((char *)(p) + OFF(p) + 4))
#define PREV(p) (*(int *)((char *)(p) + OFF(p)))
#define PAGE_POOL_ALIGNMENT 0x1000
#define SYSTEM_PAGE_SIZE 0x1000
#define SYSTEM_BLOCK_SIZE 0x10000

struct StringTable;
struct StringChunk;
/* 16-byte string intern pool (g_stringPool). */
typedef struct StringPool {
    StringTable *table; /* +0   sorted table of the interned strings */
    StringChunk *chunks; /* +4  head chunk of the storage chain */
    int chunkSize;  /* +8   bytes per new chunk (0x4000) */
    int pool;       /* +12  igMemoryPool the table and chunks come from */
} StringPool;
extern "C" void CoreLibrary_MarkRegistered(void);
#include "dw4/core/igBoolArrayMetaField.h"
#include "dw4/core/igEnumArrayMetaField.h"
#include "dw4/core/igFloatArrayMetaField.h"
#include "dw4/core/igIntArrayMetaField.h"
#include "dw4/core/igObjectRefArrayMetaField.h"
#include "dw4/core/igShortArrayMetaField.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/core/igUnsignedShortArrayMetaField.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igShortList.h"
#include "dw4/support/emptyString.h"
#include "dw4/core/igSemaphore.h"
extern "C" void **igSmartPointer_igIntListNoClean_Destruct(void **arg0, short arg1);
extern "C" void **igSmartPointer_igLocationTable_Destruct(void **arg0, int arg1);
extern "C" void **igSmartPointer_igCallStackTable_Destruct(void **arg0, short arg1);
extern "C" void *igMetaObject_Clone(int arg0, int arg1);
extern "C" int igMetaObject_GetVTable(void);
extern "C" CallbackArray *igMetaObject_Register(void);
extern "C" void igMetaObject_GetMetaObjectFunction(void);
extern "C" void igMetaObject_InitFields(void);
extern "C" void * igMemoryPoolContextInfo_Create(int arg0);
extern "C" int igMemoryPoolContextInfo_GetVTable(void);
extern "C" void igMemoryPoolContextInfo_EnsureRegistered(void);
extern "C" CallbackArray *igMemoryPoolContextInfo_Register(void);
extern "C" void igMemoryPoolContextInfo_GetMetaObjectFunction(void);
extern "C" void igMemoryPoolContextInfo_InitFields(void);
extern "C" void * igEventTracker_Create(int arg0);
extern "C" igMetaObject *igEventTracker_GetOrCreateMetaObject(void);
extern "C" int igEventTracker_GetVTable(void);
extern "C" void igEventTracker_EnsureRegistered(void);
extern "C" CallbackArray *igEventTracker_Register(void);
extern "C" void igEventTracker_GetMetaObjectFunction(void);
extern "C" void igEventTracker_InitFields(void);
extern "C" void igErrorHandler_ExitCallback(void);
class igResult;
extern "C" void __do_global_ctors();
extern "C" void __do_global_dtors();
extern "C" void FUN_002d1660(void);
extern "C" void FUN_002d1690(int extra0);
extern "C" void igObjectSystem_Initialize(struct ObjectSystemView *self);
extern "C" void igObjectSystem_Finalize(struct ObjectSystemView *self);
extern "C" void igObjectSystem_CheckHeaderVersion(void *arg0, int arg1);
extern "C" void *igObjectSystem_Construct(struct ObjectSystemView *self);
extern "C" int igObjectSystem_GetRootPath(int *p);
extern "C" int igObjectSystem_GetBasePath(int *p);
extern "C" int igObjectSystem_AppendMetaEnum(int *p, int extra1);
extern "C" void igObjectSystem_AddExitCallback(int *p, int extra1);
extern "C" void igObjectSystem_RunRegistrationCallbacks(int *arg0, int arg1);
extern "C" void igObjectSystem_SetEventTrackerFileName(char *arg0, char *arg1);
extern "C" void igObjectSystem_SetSystemPoolEventTrackerFileName(char *a, char *b);
extern "C" void igObjectSystem_SetSymbolsFileName(void *arg0, int arg1);
extern "C" void *igObjectSystem_OperatorNew(unsigned int size);
extern "C" void igObjectSystem_OperatorDelete(void *block);
class igResult;
extern "C" void igEventTracker_CodeReference(void);
extern "C" void igEventTracker_SetCapacity(int a0, int a1);
extern "C" int igEventTracker_GetCount(int *p);
extern "C" void igEventTracker_ReadEventType(int *arg0, char *arg1, char *arg2, int *arg3);
extern "C" void igEventTracker_ReadEventKey(int *arg0, char *arg1, char *arg2, int *arg3);
extern "C" void igEventTracker_ReadEventValue(int *result, igEventTracker *self, char *record, int *value);
extern "C" int igEventTracker_GetNextEventOffset(class igEventTrackerView *self, int offset);
extern "C" int igEventTracker_GetEventFormat(void *arg0, int arg1);
extern "C" int igEventTracker_GetEventTypeName(void *arg0, int arg1);
extern "C" int igEventTracker_GetNotificationCodeName(void *arg0, int arg1);
extern "C" int igEventTracker_InitEvent(int arg0);
struct EventRecord;
extern "C" EventRecord *igEventTracker_CopyEvent(EventRecord *copy, const EventRecord *source);
extern "C" void *igEventTracker_InitMemoryEvent(void *record, int type, void *address, int size, int alignment, int group, int className, int memberName, int annotation, int sourceFile, int line, int poolName);
extern "C" void *igEventTracker_InitMarkerEvent(void *record, int markerType, int markerValue, int markerName, int group, int className, int memberName, int annotation, int sourceFile, int line);
extern "C" void *igEventTracker_DestructEvent(void *arg0, long long arg1);
extern "C" void igEventTracker_ClearEvent(int arg0);
extern "C" int igEventTracker_FindFreeEventDataSlot(void *arg0);
extern "C" int igEventTracker_GetEventDataInt(const EventRecord *record, int slot);
extern "C" void igEventTracker_SetEventDataInt(void *arg0, int arg1, int arg2);
extern "C" unsigned int igEventTracker_GetEventDataUnsigned(const EventRecord *record, int slot);
extern "C" void igEventTracker_SetEventDataUnsigned(void *arg0, int arg1, int arg2);
extern "C" char *igEventTracker_GetEventDataString(const EventRecord *record, int slot);
extern "C" void igEventTracker_SetEventDataString(void *arg0, int arg1, int arg2);
extern "C" void igEventTracker_GetEventDataUnsigned3(const EventRecord *record, int slot, unsigned int *values);
class igFileView;
extern "C" struct StringPool *StringPool_Destroy(struct StringPool *self, long long delete_flag);
extern "C" void StringPool_OperatorDelete(int arg0);
class igMediaFileView;
extern "C" void *Memory_AllocateAligned(unsigned int size, unsigned short alignment);
extern "C" void *Memory_DuplicateBuffer(void *source);
extern "C" void Memory_FreeOwnedBufferUnchecked(void *buffer);
extern "C" void Memory_DumpMemory(unsigned int size, unsigned int perLine, unsigned int digits, unsigned int addr, long long length, const char *name);
extern "C" void Memory_SystemFree(void *block);
extern "C" void * Memory_GetDefaultAllocator(void);
extern "C" int Memory_GetNonTrackedAllocator(void);
extern "C" int igMemoryPoolContextInfo_GetPoolInfo(int arg0, int arg1);
extern "C" void igMemoryPoolContextInfo_SetPoolName(int self, int recordIndex, int name);
extern "C" int igMemoryPoolContextInfo_FindPoolIndexByName(int arg0, char *arg1);
extern "C" int igMemoryPoolContextInfo_GetPoolIndexByName(int arg0, char *arg1);
extern "C" int igMemoryPoolContextInfo_FindPoolIndex(int arg0, int arg1);
extern "C" void igMemoryPoolContextInfo_SetDirectory(igMemoryPoolContextInfo *self, int directory);
class MemoryContext;
extern "C" void igMemoryPoolContextInfo_ResetPools(MemoryContext *self);
extern "C" void igMemoryPoolContextInfo_TrimCapacity(void **arg0);
extern "C" void Gap__Core__igMemoryPoolContextInfo__resetFields(void **arg0, int arg1);
extern "C" void Gap__Core__igMemoryPoolContextInfo__destructFields(void **arg0);
extern "C" void MemoryContext_OnStartupComplete(void);
extern "C" void igMemoryPoolContextInfo_Shutdown(char *arg0);
extern "C" void igMemoryPoolContextInfo_ReleaseContextInfo(void *arg0);
extern "C" void FUN_002f5cc0(int *arg0);
extern "C" void MemoryContext_RemoveAllocator(void *arg0, int arg1);
extern "C" void igMemoryPoolContextInfo_CompareNames(const char **a, const char **b);

extern "C" int Memory_GetCurrentContext(void);
extern "C" void * igMemoryPoolContextInfo_Allocate(int arg0);
extern "C" void igMemoryPoolContextInfo_DeleteAllocation(void *allocation);
extern "C" void Memory_PrintPoolStatistics(int arg0, void *pool);
extern "C" int Memory_GetPoolNameByIndex(int arg0);
extern "C" void * Memory_GetPoolName(int arg0);
extern "C" int igMemoryPoolContextInfo_GetMemoryPoolHandle(int arg0);
extern "C" int igMemoryPoolContextInfo_GetMemoryPoolInfoCount(void *arg0);
extern "C" int igMemoryPoolContextInfo_GetMemoryPoolInfo(void *arg0, int arg1);
extern "C" void igMemoryPoolContextInfo_AdoptMemoryPoolInfo(void *arg0, void *arg1);
extern "C" void igMemoryPoolContextInfo_AddMemoryPoolInfo(igMemoryPoolContextInfo *self, int poolInfo);
extern "C" void igMemoryPoolContextInfo_ClearMemoryPoolInfos(void *arg0);
class igMetaFieldView;
class igMetaFieldView;
extern "C" void igMetaObject_FinalizeAndAppendField(void *meta,void *field);
extern "C" void igMetaObject_FinalizeFieldLayoutTree(int arg0);
extern "C" int igMetaObject_GetPersistentFieldCount(int arg0);
extern "C" int igMetaObject_GetPoolName(int *object);
extern "C" void igObject_RegisterInstance(void **arg0, void *arg1);
class igObjectDispatchView;
extern "C" int igObject_CloneViaMetadata(void **source, int copyMode);
extern "C" void igObject_FreeStorage(const Gap::Core::igObject *object, void *storage);
class igObjectDirEntryView;
extern "C" void igReport_VPrintf(const char *arg0, int arg1);
extern "C" void igReport_ErrorPrintf(int arg0, ...);
extern "C" void igReport_VErrorPrintf(int arg0, int arg1);
extern "C" void igReport_FlushError(void);
extern "C" char *igRefMetaField_SkipPastChar(char *s, char ch);
extern "C" bool igRegistry_ParseEnumFlags(const char *text, unsigned int *value, const Gap::Core::igMetaEnum *metaEnum, const char *format);
extern "C" bool igRegistry_ParseEnumValue(const char *text, int *value, const Gap::Core::igMetaEnum *metaEnum, const char *format);
extern "C" int igReport_Detail(const char *arg0, ...);
extern "C" int igReport_DefaultHandler(int arg0, int arg1);
extern "C" int igReport_VReport(int arg0, const char *arg1, int arg2);
extern "C" void igReport_ReadSettings(void);
extern "C" void igReport_RestoreDefaults(void);
extern "C" void igResource_AsyncLoadThreadProc(int *result, Gap::Core::igDirectory *file);
extern "C" void igResource_WrapRootInSceneInfo(Gap::Core::igDirectory *directory);
extern "C" void StringChunk_ReturnBlock(StringChunk *self, char *block, unsigned int bytes);
extern "C" StringTable *StringTable_Construct(StringTable *table, StringPool *pool, int capacity);
extern "C" void StringTable_SetSynchronization(int arg0);
extern "C" int StringTable_Find(StringTable *table, int text);
struct StringTokenHeader;
extern "C" StringTokenHeader *StringTable_Register(StringTable *table, StringTokenHeader *header, StringChunk *chunk, int text);
extern "C" void StringTable_RemoveHeader(StringTable *table, int header);
extern "C" void StringTable_DeleteObject(int object);
extern "C" void StringChunk_DeleteObject(int object);
extern "C" char *igMetaEnum_GetNamesByMask(char *buffer, int size, int mask, int metaEnum);
extern "C" char *igMetaEnum_GetValueName(char *buffer, int size, int value, int metaEnum);
typedef struct ElfValueName { int value; const char *name; } ElfValueName;
extern "C" int **SystemAllocatorBase_Construct(int **arg0);
class SystemAllocator;
extern "C" void SystemAllocatorBase_ReleasePageTables(SystemAllocator *self);
extern "C" int SystemAllocatorBase_Allocate(void *arg0, int arg1);
extern "C" int SystemAllocatorBase_Memalign(int self, int size);
extern "C" void SystemAllocatorBase_Callocate(int unused, int a, int b);
extern "C" void SystemAllocatorBase_Reallocate(int arg0, int arg1, int arg2);
extern "C" int SystemAllocatorBase_DuplicateString(SystemAllocator *self, int *arg1);
extern "C" void SystemAllocatorBase_Free(int a0, int a1);
extern "C" void SystemAllocatorBase_FreeSized(SystemAllocator *self, int arg1, int arg2);
extern "C" int SystemAllocatorBase_ReallocateSized(SystemAllocator *self, int arg1, unsigned int arg2, unsigned int arg3);
extern "C" int SystemAllocatorBase_GetRangeStart(void);
extern "C" int SystemAllocatorBase_GetRawRangeStart(void);
extern "C" int SystemAllocatorBase_GetRangeEnd(void);
extern "C" int SystemAllocatorBase_IsRangeFree(void *self, unsigned int addr, unsigned int len);
extern "C" unsigned int SystemAllocatorBase_FindFreeRange(void *self, int size);
extern "C" int FUN_00329b00(void);
extern "C" int FUN_00329b10(void);
extern "C" void FUN_00329b20(void *arg0, int *arg1, int *arg2, int *arg3);
extern "C" int FUN_00329b40(void *arg0, void *arg1, int *arg2, int *arg3);
extern "C" void SystemAllocatorBase_DumpPageRange(int unused, unsigned int addr, int len);
struct DumpRegion;
extern "C" DumpRegion *DumpRegion_Destruct(DumpRegion *row, short flags);
extern "C" void DumpRegion_SetAnnotation(DumpRegion *row, const char *annotation);
extern "C" void DumpRegion_SetPoolName(DumpRegion *row, const char *poolName);
extern "C" void DumpRegion_Free(void *block);
extern "C" int DumpRegion_CompareStart(DumpRegion **a, DumpRegion **b);
extern "C" void SystemAllocatorBase_CollectHardwareRegions(int extra0);
extern "C" void SystemAllocatorBase_CollectPoolRegions(int a0, int a1);
extern "C" int SystemAllocatorBase_Sbrk(void);
extern "C" void SystemAllocatorBase_ReserveRange(int *arg0, SystemAllocator *self, int arg2, int arg3);
extern "C" void SystemAllocatorBase_MarkRange(int *status);
extern "C" int PageTable_GetState(int arg0, unsigned int arg1);
extern "C" void PageTable_SetState(int arg0, unsigned int arg1, int arg2);
extern "C" void PageTable_SetStateRange(int arg0, int arg1, int arg2, int arg3);
extern "C" int PageTable_CountRun(int arg0, unsigned int arg1, int arg2, int arg3, int arg4);
extern "C" void PageTable_CountStates(int arg0, void *arg1);
extern "C" void SystemAllocator_EnsureCreated(void);
extern "C" void SystemAllocator_EnsureDestroyed(void);
/* sceOpen flags and sceLseek origins (Sony sifdev.h). */
enum { SCE_RDONLY = 0x1, SCE_WRONLY = 0x2, SCE_RDWR = 0x3, SCE_APPEND = 0x100, SCE_CREAT = 0x200, SCE_TRUNC = 0x400 };
enum { SCE_SEEK_SET = 0, SCE_SEEK_CUR = 1, SCE_SEEK_END = 2 };
extern "C" char *igPsx2_ResolveModulePath(char *name, int kind);
extern "C" igResult igPsx2_LoadIopModuleEx(char *name, int kind, int argLength, const char *args, int *moduleId);
extern "C" void FUN_0032d070(void);
extern "C" void igPsx2_RebootIop(void);
extern "C" void igPsx2_InitializeIop(void);
extern "C" void igPsx2_SetupOutputFiles(void);
extern "C" int iPollSema(int);
extern "C" void SystemAllocator_Activate(void);
extern "C" void SystemAllocator_Deactivate(void);
extern "C" int FUN_0032f370(void);
extern "C" int SystemAllocator_Sbrk(int arg0, int arg1);
extern "C" int iResumeThread(int);
extern "C" int iChangeThreadPriority(int, int);
extern "C" int Memory_GetAllocatorOrDefault(int extra0);
extern "C" igMetaObject *igMemoryPoolContextInfo_GetMeta(void);
extern "C" int MemoryContext_GetMeta(void);
extern "C" int igEventTracker_GetMeta(void);
/* igSmartPointer's deleting destructor as retail emitted it out of line, one copy per pointee
 * class; the deletion flag
 * is a signed short. */
extern "C" igSmartPointer<igObject> *igSmartPointer_igStringTable_Destruct(igSmartPointer<igObject> *self,int delete_storage);
extern "C" int text_size[4];
extern "C" igObject **igSmartPointer_igCharListNoClean_Destruct(igObject **arg0, short arg1);
extern "C" igSmartPointer<igObject> *igSmartPointer_igCallStackTracer_Destruct(igSmartPointer<igObject> *self,int delete_storage);
extern "C" void **igSmartPointer_igSemaphore_Destruct(igObject **self, short flag);
extern "C" char data[];
extern "C" igMetaObject *igMetaObject_GetMetaObject(void);
extern "C" int g_igMetaObject_vtable[4];
extern "C" igMetaObject *g_igMemoryPoolContextInfo_metaObject;
extern "C" igMetaObject *igMemoryPoolContextInfo_GetMetaObject(void);
extern "C" int g_igMemoryPoolContextInfo_vtable[4];

extern "C" igMetaObject *g_igEventTracker_metaObject;
extern "C" igMetaObject *igEventTracker_GetMetaObject(void);
extern "C" int g_igEventTracker_vtable[4];
struct igErrorHandler : public igObject { };
/* Class factory of igAliasMemoryPool. Once the object system is running it registers the class and
 * creates the pool through its metaobject on `allocator`. During bootstrap, before the object
 * system exists, it allocates the 184-byte pool by hand, constructs it, and then runs InitDefaults and
 * userConstruct(0) on it. Those calls are not guarded against a failed allocation. */
class igResult;
/* igReport_Printf is declared variadic, so the first call passes only the format. */
/* igFile's virtuals (vfunc_N at vtable byte 4 * N; the slot symbols are unnamed) and fields; the
 * view igMediaFileView, igPsx2FileView and igAdxFileView derive from. ABI view only: never instantiated. */
class igFileView : public igVirtualObject { public:
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10();
    virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual igResult OpenWithMode(int mode);                                            /* +92: open in a mode number */
    virtual void CloseHandle();                                                        /* +96: close the handle */
    /* Names the file and opens it in a mode string ("r", "wb", ...); nonzero (the file) on success. */
    virtual int Open(const char *name, const char *mode);                           /* +100 */
    virtual void Close();                                                           /* +104 */
    virtual int Read(void *buffer, int size, int count);                            /* +108 */
    virtual void ReadAsync(void *buffer, int count, int (*done)(int, int), int context); /* +112 */
    virtual int Write(const void *buffer, int size, int count);                     /* +116 */
    virtual void vfunc_30();
    virtual void Print(const char *format, ...);                                    /* +124: printf */
    virtual void Flush();                                                        /* +128: flush */
    virtual int GetChar();                                                         /* +132: getc */
    virtual void UngetChar(); virtual void PutChar(); virtual void GetString(); virtual void PutString();
    virtual int Seek(int offset, int whence);                                       /* +152: -1 on failure */
    virtual int Tell();                                                         /* +156: tell */
    virtual void SkipToChar();
    /* Prefixes the device of the file's folder (cdrom0:, host0:) and keeps the result as _completeFilename. */
    virtual char *MakeCompleteFilename(const char *name);                           /* +164 */
    char *_name;
    char *_fileName;
    int _readMode;
    int _openMode;
    int _fileHandle;
    int _optimalReadChunkSize;
    int _optimalWriteChunkSize;
    unsigned short _pageSize; /* an int field; its readers load the low halfword */
    char *_completeFilename;
};
extern "C" int DAT_00530d80[4];
class igEventTrackerView;
extern "C" void igObjectSystem_Startup(ObjectSystemView *self);
#include "dw4/core/igStringRef.h"
extern "C" void igObjectSystem_InitPaths(ObjectSystemView *arg0);
extern "C" void igObjectSystem_PreExit(ObjectSystemView *arg0);
extern "C" void igObjectSystem_Exit(ObjectSystemView *arg0);
class MemoryContext;
extern "C" void igObjectSystem_Shutdown(ObjectSystemView *arg0);
extern "C" void igObjectSystem_AppendMetaObject(void *system,igMetaObject *meta);
/* Looks a registered metaobject up by class name. The object system's metadata registry (the
 * pointer list at +24) is searched on the `_name` field of igMetaObject; an inactive object system
 * (flag byte at +0 clear) finds nothing. */

extern "C" igMetaField *g_igMetaObjectNameField;
extern "C" int igObjectSystem_FindMetaByName(ObjectSystemView *objectSystem, const char *className);
extern "C" void igObjectSystem_AddRegistrationCallback(ObjectSystemView *arg0, int (*arg1)(int));
extern "C" void igObjectSystem_SetMemoryEventFormat(ObjectSystemView *objectSystem, char *format);
extern "C" void igObjectSystem_SetMarkerEventFormat(ObjectSystemView *objectSystem, char *format);
extern "C" void igObjectSystem_SetNotificationEventFormat(ObjectSystemView *objectSystem, char *format);
extern "C" CallbackArray *igArray_Construct(CallbackArray *array);
extern "C" CallbackArray *igArray_Destruct(CallbackArray *array,short deleteFlag);
extern "C" void igArray_Append(CallbackArray *array,int item);
extern "C" int percent_s[4];
/* igMetaField's virtual functions: slot n sits at vtable byte offset 4 * n (the first two words are
 * the class header). The reflected igMetaField is the same object seen as data. Named slots carry
 * the root-class symbol names (igMetaField_<Name>, or the igMemoryRefMetaField override that names
 * the slot); vfunc_NN slots have no name yet. Slots 2-22 are igObject's. ABI view only: never
 * instantiated. */
class igMetaFieldView {
public:
    RESERVED(0); RESERVED(1); RESERVED(2); RESERVED(3); RESERVED(4); RESERVED(5); RESERVED(6);
    RESERVED(7); RESERVED(8); RESERVED(9); RESERVED(10); RESERVED(11); RESERVED(12); RESERVED(13);
    RESERVED(14); RESERVED(15); RESERVED(16); RESERVED(17); RESERVED(18); RESERVED(19); RESERVED(20);
    virtual igCompoundMetaField *GetDescriptor();                                    /* +92 */
    virtual void SetValue(int object, int value);                               /* +96 */
    virtual int GetSize();                                                      /* +100 */
    virtual unsigned int GetElementSize();                                            /* +104 */
    virtual int GetAlignment();                                                     /* +108 */
    virtual int SetToDefault(int object);                                       /* +112 */
    virtual int IgnoreReset(int object);                                        /* +116 */
    virtual int CopyDefaultToValue(int object);                                 /* +120 */
    virtual int ConstructValue(int object);                                     /* +124 */
    virtual int DestructValue(int object);                                      /* +128 */
    virtual void ZeroValue(int object);                                         /* +132 */
    virtual void ClearValue(int object);                                        /* +136 */
    virtual int SetDefault(const void *value);                                          /* +140 */
    virtual void DeepCopy(int dest, int source);                                /* +144 */
    virtual int CopyReference(int dest, int source);                                 /* +148 */
    virtual void ShallowCopy(int dest, int source);                             /* +152 */
    virtual int ResetValue(int dest, int source);                                 /* +156 */
    virtual void IgnoreCopy(int dest, int source);                                /* +160 */
    virtual void Print(int object, int a2, int a3);                             /* +164 */
    virtual int ReleaseElements(int object, int a2, int a3);                    /* +168 */
    virtual int Write(int object, int file);                                    /* +172 */
    virtual int Compare(int a, int b);                                         /* +176 */
    virtual int IsAlikeExactly(int a, int b);                                         /* +180 */
    virtual int IsAlikeDeep(int a, int b);                                      /* +184 */
    virtual int IsAlikeShallow(int a, int b);                                   /* +188 */
    virtual int IsAlikeIgnore(int a, int b);                                         /* +192 */
    virtual int GetRawFieldMemSize(int object);                                           /* +196 */
    virtual int WriteRawFieldMem(int dest, int source, int a3, unsigned char swap); /* +200 */
    virtual int ReadRawFieldMem(int dest, int source, int a3, unsigned char swap); /* +204 */
    virtual int SwapBytes(void *buffer, int count);                               /* +208 */
    virtual void SwapValue(int object);                                         /* +212 */
    RESERVED(52); RESERVED(53);                                                 /* +216, +220 */
    virtual int ValueFromString(int object, int text, int directory);                  /* +224 */
    virtual igStringRef ValueToString(int object, int directory);                    /* +228 */
    RESERVED(56); RESERVED(57);                                                 /* +232, +236 */
    virtual int IsConstruct();                                                  /* +240 */
    unsigned int _refCount;
    int _offset; int _fieldName; short _typeIndex; short _internalIndex; unsigned short _size; char _pad22[2];
    int _parentMetaObject; int _externalEnumStorage; int _default;
    char _resetMethod; unsigned char _isRunTime; unsigned char _persistent; char _shallowCopyMethod;
    char _deepCopyMethod; char _constructCopyMethod; char _isAlikeExactlyMethod; char _isAlikeDeepMethod;
    char _isAlikeShallowMethod; char _pad45[3];
    int _invarianceFunction;
};
extern "C" int percent_d_7[4];
/* igContextExt's own virtual functions past igObject's (slot n at vtable byte offset 4 * n): IsSupported
 * decides whether the extension can serve the context, SetContext binds it. ABI view only: never instantiated. */
class igContextExtView {
public:
    RESERVED(0); RESERVED(1); RESERVED(2); RESERVED(3); RESERVED(4); RESERVED(5); RESERVED(6);
    RESERVED(7); RESERVED(8); RESERVED(9); RESERVED(10); RESERVED(11); RESERVED(12); RESERVED(13);
    RESERVED(14); RESERVED(15); RESERVED(16); RESERVED(17); RESERVED(18); RESERVED(19); RESERVED(20);
    RESERVED(21); RESERVED(22); RESERVED(23); RESERVED(24); RESERVED(25);
    virtual int IsSupported(igVisualContext *context);                          /* +112 */
    virtual int SetContext(igVisualContext *context);                           /* +116 */
};
extern "C" void List_AppendBytes(igDataList *l, int cnt, const void *src, int sz);
typedef int (*Cmp)(int *, void *);
class igDirEntryView : public igVirtualObject { public:
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10();
    virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18();
    virtual igDirEntryView *CloneViaMetadata(int copyMode);                     /* vfunc_21 */
    virtual void d20();
    virtual void SetRef(int ref);
    virtual void RetainRef(int ref);
    virtual void d25();
    virtual igDirEntryView *Resolve(Gap::Core::igIGBFile *file);                /* vfunc_26 */
    virtual void SetReferenceIndex(int index);                                  /* vfunc_27 */
    virtual void ReleaseSharedRef(int ref);
    virtual void SetMemoryPool(int pool);                                       /* vfunc_29 */
    virtual int MemoryPoolIndex();                                              /* vfunc_30 */
    virtual void ReadFinished(Gap::Core::igIGBFile *file);                      /* vfunc_31 */
    virtual void ResolveEntry(Gap::Core::igIGBFile *file);
    virtual void ResolveRefOld(Gap::Core::igIGBFile *file);
    virtual void ResolveRef(Gap::Core::igIGBFile *file);
    virtual void ReadMemory(Gap::Core::igIGBFile *file);
    virtual void RegisterRef(int flag);
    virtual void PostProcess(Gap::Core::igIGBFile *file);
    virtual int PrepareWrite(Gap::Core::igIGBFile *file);
    virtual int ComputeWriteSize(Gap::Core::igIGBFile *file);
    virtual void WriteObject(Gap::Core::igIGBFile *file);
    virtual int WriteMemory(Gap::Core::igIGBFile *file);
    virtual void d42();
    virtual int ResolveDirectory(int loadFunction);
    int _name; int _index; int _resolveMethod; int _refType; int _ref;
};
class igExternalInfoEntryView : public igDirEntryView { public:
    char *_key; int _directoryIndex; char *_infoName;
    void setDirectoryIndex(int index) { _directoryIndex = index; }
    void setKey(char *key) { char *interned = (char *)StringPool_Intern(InternedStrings::get(), key); releaseString(_key); _key = interned; }
    void setInfoName(char *name) { char *interned = (char *)StringPool_Intern(InternedStrings::get(), name); releaseString(_infoName); _infoName = interned; }
};
/* Removes the object at `index`, releasing it, and clears the vacated last slot. */
static inline void objectListRemoveRetained(igTDataList<igObject *> *list, int index) {
    igObject *o = list->_data[index];
    IG_OBJECT_RELEASE(o);
    List_RemoveWordAt((igDataList *)list, index);
    list->_data[list->_count] = 0;
}
extern "C" int igDirectory_AddObjectCallback(int arg0, igMetaFieldView *arg1, Gap::Core::igDirectory *arg2);
/* An object list's insert: the list takes its own reference, then copies the pointer word in. */
template <class T> static inline void insertObject(igDataList *list, int index, T *object) {
    RetainedWord<T> word(object);
    List_InsertWords(list, index, 1, &word);
}

class igEventTrackerView;
extern "C" void igEventTracker_SetThreadSafe(igEventTrackerView *self, int open);
class igEventTrackerView;
extern "C" void igEventTracker_SetEventTag(igEventTrackerView *tracker, int tag);
struct LocationRecord { Gap::Core::igCodeAddress address; int name; int offset; int file; int line; };
/* One igEventTracker event (148 bytes): cleared by igEventTracker_ClearEvent, built by igEventTracker_InitMemoryEvent/igEventTracker_InitMarkerEvent,
 * stored by igEventTrackerView::AddEvent and decoded back by igEventTrackerView::ReadEvent. slotStates holds a 2-bit state for each of the
 * 16 words in slots (igEventTracker_FindFreeEventDataSlot..igEventTracker_GetEventDataUnsigned3). */
enum igEventType {
    kEventTypeAny, kMemoryAllocation, kMemoryDetach, kMemoryDeallocation, kMemoryRead, kMemoryWrite, kObjectAllocation,
    kObjectDetach, kObjectDeallocation, kObjectRead, kObjectWrite, kMemberRead, kMemberWrite, kMarker, kNotification, kCustom
};
struct EventRecord { int type; int index; int address; int val; int alignment; int markerType; int markerValue; const char *markerName; int notificationType; int notificationCode; const char *notificationText; const char *group; const char *str; const char *memberName; const char *annotation; const char *eventTag; const char *poolName; int sourceFile; int line; int *callStack; unsigned int slotStates; int slots[16]; int getType() const { return type; } int getVal() const { return val; } const char *getSourceFile() const { return (const char *)sourceFile; } int *getCallStack() const { return callStack; } int getAddress() const { return address; } int getIndex() const { return index; } int getAlignment() const { return alignment; } int getLine() const { return line; } int getNotificationCode() const { return notificationCode; } };
/* igEventTracker (reflected layout in dw4/support/reflected.h) with the virtuals its callers use. */
class igEventTrackerView : public igVirtualObject {
public:
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
    virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual void Initialize();
    virtual void Shutdown();  /* closes what Initialize began */
    virtual void d23();
    virtual void AddEvent(EventRecord *record, int mode);
    virtual igResult ReadEvent(int offset, EventRecord *record);
    virtual igResult ReadEventType(int offset, int *type);
    virtual igResult ReadEventKey(int offset, int *value);
    virtual igResult ReadEventValue(int offset, int *size);
    virtual int FindIndex(int address);
    virtual void GetStatistics(int, int, int *total, int *counts, int *, int *, int *, int *, int *, int *, int *, int, int, int *, int, int);  /* leak summary */
    virtual void GetStatisticsByName(int, int, int name, int *, int *, int *, int *);  /* per-name sizes */
    virtual int GetNextEventOffset(int offset);
    virtual int GetLeakCount();
    virtual void d34(); virtual void d35();
    virtual void FormatEvent(EventRecord *record, char *buffer, int size);
    virtual igResult FormatAddress(int addr, char *format, char *output, int outputSize);
    virtual igResult ResolveAddress(int addr, char *buf, int size, int *offset, char *name, int nameSize, int *line);
    virtual void PrintEvent(int offset);
    virtual void d40();
    virtual void PrintLeaks();
    virtual igResult WriteFile(char *name);
    virtual void ResolveAllCallStackSymbols();
    virtual int PreExit();
    virtual int Exit();
    virtual int GetHashBucketIndex(int hash);
    virtual void InsertHashIndex(int value, int offset);
    virtual void RebuildHashIndex(int capacity);
    Gap::Core::igSemaphore *_lock;
    int _flags;
    unsigned int _eventTypeFilterFlags;
    unsigned int _memoryFieldFilterFlags;
    unsigned int _markerTypeFilterFlags;
    unsigned int _notificationTypeFilterFlags;
    unsigned int _notificationCodeFilterFlags;
    int _capacity;
    int _count;
    int _detachAllocationsCounter;
    Gap::Core::igStringTable *_names;
    Gap::Core::igStringTable *_groups;
    Gap::Core::igStringTable *_classNames;
    Gap::Core::igStringTable *_memberNames;
    Gap::Core::igStringTable *_annotations;
    Gap::Core::igStringTable *_sourceFileNames;
    Gap::Core::igCallStackTable *_callStacks;
    Gap::Core::igLocationTable *_locations;
    igTDataList<signed char> *_eventRecords;
    igTDataList<int> *_hashIndex;
    int _codeReferenceAddress;
    Gap::Core::igCallStackTracer *_callStackTracer;
    int _eventFormatOffsets[32];
    int _defaultMemoryEventFormat;
    int _eventTypeNameOffsets[32];
    int _markerTypeNameOffsets[32];
    int _notificationTypeNameOffsets[16];
    int _notificationCodeNameOffsets[64];
    char _formatBuffer[8196];
    char _eventTag[256];
    int _eventTagOffset;
    char _eventClassName[256];
    int _eventClassNameOffset;
    int getFlags() const { return _flags; }
    bool isBusy() const { return _flags & 2; }
};
extern "C" void igEventTracker_SetEventClassName(igEventTrackerView *tracker, int className);
extern "C" void igEventTracker_Initialize(igEventTrackerView *self);
extern "C" void igEventTracker_Shutdown(igEventTrackerView *self);
extern "C" void igEventTracker_Reset(igEventTrackerView *self);
extern "C" void igEventTracker_GetStatistics(igEventTrackerView *self, int first, int last, int *eventCount, int *typeCounts, int *outstandingCount, unsigned int *allocatedBytes, unsigned int *freedBytes, unsigned int *netBytes, unsigned int *peakNetBytes, unsigned int *largestAllocation, unsigned int *netAtMarkerA, int markerA, int markerAOccurrence, unsigned int *netAtMarkerB, int markerB, int markerBOccurrence);
extern "C" void igEventTracker_GetStatisticsByName(igEventTrackerView *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5, int *arg6, int *arg7);
extern "C" int igEventTracker_FindIndex(igEventTrackerView *self, int value);
extern "C" char text_main[];
extern "C" void igEventTracker_IgnoreEventsInFunction(igEventTrackerView *self, char *wanted);
extern "C" unsigned int igEventTracker_GetHashBucketIndex(igEventTracker *self, unsigned int hash);
extern "C" void igEventTracker_InsertHashIndex(igEventTrackerView *self, int arg1, int arg2);
extern "C" void igEventTracker_RebuildHashIndex(igEventTrackerView *self, int n);
extern "C" int igEventTracker_GetMarkerTypeName(igEventTrackerView *tracker, int type);
extern "C" int igEventTracker_GetNotificationTypeName(igEventTrackerView *tracker, int type);
extern "C" igResult igEventTracker_FormatAddress(igEventTrackerView *self, int addr, const char *format, char *output, int outputSize);
/* The result type has a constructor, so the return writes straight through the saved hidden
 * pointer. */
extern "C" igResult igEventTracker_ResolveAddress(igEventTrackerView *self, int addr, char *buf, int size, int *offset, char *name, int nameSize, int *line);
extern "C" int igEventTracker_GetLeakCount(igEventTrackerView *self);
extern "C" int igEventTracker_FindNextLeak(igEventTrackerView *self, int *cursor);
extern "C" void igEventTracker_PrintLeaks(igEventTrackerView *self);
extern "C" void igEventTracker_PrintEvent(igEventTrackerView *self, int offset);
extern "C" void igEventTracker_PrintAllEvents(igEventTrackerView *self);
extern "C" igResult igEventTracker_WriteFile(igEventTrackerView *self, int arg2);
extern "C" void igEventTracker_ResolveAllCallStackSymbols(igEventTrackerView *self);
extern "C" void igEventTracker_PreExit(igEventTrackerView *self);
extern "C" void igEventTracker_Exit(igEventTrackerView *self);
extern "C" void Gap__Core__igEventTracker__resetFields(igEventTrackerView *self);
extern "C" int igEventTracker_GetEventDataType(EventRecord *record, int slot);
extern "C" int g_igIGBFile_inheritedFieldCountFill[4];
extern "C" int g_igIGBFile_persistentFieldCountFill[4];
/* One metaobject record of an .igb file's metaobject table. */
struct MetaTableRecord { int nameSize; int majorVersion; int minorVersion; int fieldCount; int parentIndex; int persistCount; };
/* A metaobject's parent reference as a one-word key passed by reference: the key is stored to the
 * stack and reloaded from there. */
struct MetaTableKey { int v; };
/* The 48-byte .igb header: the table sizes and counts, the magic cookie, then the version word whose
 * top bits carry the file's flags. */
struct IgbFileHeader {
    int entryBufferSize; int entryCount; int metaObjectBufferSize; int metaObjectCount; int objectBufferSize; int objectCount;
    int memoryRefBufferSize; int memoryRefCount; int metaFieldBufferSize; int metaFieldCount; int magicCookie; int magicVersion;
};
/* The registered meta-field descriptors Gap::Core::igMetaField::getMetaFieldTypes returns; each entry's getMeta is its meta object. */
static inline igObjectDispatchView *registeredMetaField(Gap::Core::__internalObjectList *fields, int index) {
    return (igObjectDispatchView *)fields->get(index);
}
/* An .igb table section header: its byte size, a version word and the entry count. */
struct IgbSectionHeader { int size; int pad; int count; };
struct NameHeader { int size; int count; };
extern "C" void StringPool_DestroyChunks(StringPool *pool);
/* The pointer difference is divided by 20 (the division is kept) and the capacity test is spelled
 * `arg1 <= cap`. */

/* igMedia's own virtual functions past igObject's (vfunc_N at vtable byte offset 4 * N); the slot
 * symbols are unnamed (Gap::Core::igPsx2Media::vfunc_NN). ABI view only: never instantiated. */
class igMediaView : public igVirtualObject {
public:
    RESERVED(1); RESERVED(2); RESERVED(3); RESERVED(4); RESERVED(5); RESERVED(6);
    RESERVED(7); RESERVED(8); RESERVED(9); RESERVED(10); RESERVED(11); RESERVED(12); RESERVED(13);
    RESERVED(14); RESERVED(15); RESERVED(16); RESERVED(17); RESERVED(18); RESERVED(19);
    virtual void vfunc_22();
    virtual int AllocateHandle();                                               /* +92 */
    virtual int FreeHandle(int handle);                                         /* +96 */
    virtual igResult Open(int handle, igStringRef path, int mode);              /* +100 */
    virtual int Close(int handle);                                              /* +104 */
    virtual int Write(int handle, const void *buffer, int size);                /* +108 */
    virtual int Read(int handle, void *buffer, int size);                       /* +112 */
    virtual int ReadAsync(int handle, void *buffer, int size, int (*done)(int, int), int context); /* +116 */
    virtual int Seek(int handle, int offset, int whence);                      /* +120 */
    virtual int Tell(int handle);                                               /* +124 */
    virtual int HandlesDevice(const char *path, int prefixLength);              /* +128: nonzero when the path prefix names this device */
};
/* igMediaFile: a file on an igMedia device, either read straight through the device (_isBinary)
 * or held whole in _fBuf. */
class igMediaFileView : public igFileView { public:
    unsigned char _isBinary;
    unsigned char _isOpen;
    unsigned char _write;
    unsigned char _read;
    int _bufSize;
    int _fileSize;
    int _bufPos;
    unsigned char *_fBuf;
    igMediaView *_media;
};
/* The statistics the system allocator reports (slot 23) and prints (slot 34, "System memory
 * statistics:"); the member names are the printed labels. */
struct SystemMemoryStatistics {
    int totalSystemMemorySize;
    int allocationSpan;
    int maximumSpan;
    int allocatedAndInUse;
    int allocatedAndAvailable;
    int freeFromTop;
    int codeStart;
    int codeSize;
    int dataStart;
    int dataSize;
    int initializedStart;
    int initializedSize;
    int uninitializedStart;
    int uninitializedSize;
    int stackStart;
    int stackSize;
    int fastStart;
    int fastSize;
    int virtualStart;
    int virtualSize;
    int heapTop;
};
/* The process's memory map and system allocator, built at start-up. Its base class's constructor and
 * destructor are compiled elsewhere in the library. Slot k sits at byte 8 + 4k; the page-map slots
 * (15-17, 25-27, 40-44) work on 4KB pages tracked two bits each in 64 tables of 64MB. */
class SystemAllocatorBase { public: SystemAllocatorBase(); virtual ~SystemAllocatorBase(); };
class SystemAllocator : public SystemAllocatorBase {
public:
    SystemAllocator();
    virtual ~SystemAllocator() {}
    virtual int ReleasePageTables();                      /* +12 */
    virtual void *Allocate(unsigned int size); /* +16 */
    virtual void d3();
    virtual void *AllocateAligned(unsigned int size, unsigned int alignment); /* +24 */
    virtual void *Reallocate(void *block, int size); /* +28 */
    virtual void d6();
    virtual void Free(void *block);            /* +36 */
    virtual void *AllocateSized(unsigned int size);                                      /* +40 */
    virtual void FreeSized(void *block, int size);                                       /* +44 */
    virtual void *ReallocateSized(void *block, unsigned int size, unsigned int old);     /* +48 */
    virtual void *AllocateAligned(unsigned int size);                                    /* +52 */
    virtual void FreeAligned(void *block, int size);                                     /* +56 */
    virtual void *ReallocateAligned(void *block, unsigned int size, unsigned int old);   /* +60 */
    virtual void d14();
    virtual int AllocateRange(int address, int size);
    virtual igResult FreeRange(int address, ...); /* size: an int from the page code, a long long from the context dump */
    virtual int GetStackSize();
    virtual void d18();
    virtual int GetPageSize();
    virtual void d20(); virtual void d21(); virtual void d22();
    virtual void GetStatistics(SystemMemoryStatistics *stats);                           /* +100 */
    virtual void d24();
    virtual igResult SetPageState(int state, unsigned int address, int size);                /* +108 */
    virtual int IsRangeFree(unsigned int address, int size);                                /* +112 */
    virtual unsigned int FindFreeRange(int size);                                             /* +116 */
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33();
    virtual void PrintStatistics();                                                             /* +144 */
    virtual void d35();
    virtual void CollectHardwareRegions(igPointerList *regions);                                       /* +152 */
    virtual void CollectProgramRegions(igPointerList *regions);                          /* +156 */
    virtual void CollectHeapRegions(igPointerList *regions);                             /* +160 */
    virtual void CollectPoolRegions(igPointerList *regions);                                       /* +164 */
    virtual int Sbrk(int delta);                                                     /* +168 */
    virtual igResult ReserveRange(int address, int size);                                    /* +172 */
    virtual void *AllocateTable(unsigned int size);                                           /* +176 */
    virtual void FreeTable(void *block);                                                  /* +180 */
    virtual igResult MarkRange(int address, int size, int set);                          /* +184 */
};
extern "C" SystemAllocator g_systemAllocator;
/* The allocator the memory services use; SystemAllocator_Activate installs g_systemAllocator here when it is empty. */
extern "C" void *Memory_AllocateBufferViaSharedTail(unsigned int size, igMemoryPoolView *pool);
extern "C" void *Memory_AllocateFromPool(int, unsigned int size, igMemoryPoolView *pool);
extern "C" int Memory_Reallocate(void *block, igMemoryPoolView *pool);
/* One slot of igMemoryDictionary's open-addressed table: the address of a block and the index of its pool,
 * which is kUnusedEntry for a slot never used and kRemovedEntry for a removed one. */
struct MemoryEntry { const void *address; int poolIndex; };
enum { kUnusedEntry = -1, kRemovedEntry = -2 };
/* Stores `object` at `index`, retaining it and releasing the entry it replaces; the store itself is
 * dropped outside the list. */
/* matching construct: hand search — the list is the last parameter, evaluated after the stored object */
static inline void objectListSetRetained(int index, igObject *object, igObjectList *list) {
    if (object != 0) object->_refCount = object->_refCount + 1;
    igObject *old = ((igObject **)list->_data)[index];
    if (old != 0) {
        old->_refCount = old->_refCount - 1;
        if ((old->_refCount & 0x7FFFFF) == 0) igObject_Destroy(old);
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igObject **)list->_data)[index] = object;
    }
}
/* The struct result is returned through the hidden pointer (a0 is the caller's return slot, this
 * is in a1), so the function returns the struct by value. */
/* Allocator registry index lookup and encoded-index publication. An allocator is identified in
 * saved data by "registry index << 1 | which-registry": the primary list gives an even code, the
 * secondary list an odd one. */
extern "C" char *g_memoryContextNames[46];
struct ContextRecord {
    void *allocator;       /* retained by the slot setter */
    char name[128];        /* 127 characters copied in plus an explicit terminator */
    Gap::Core::igMemoryPoolInfo *descriptor;
    unsigned storageFlags, flags;
};
/* igMemoryPoolContextInfo (reflected layout in dw4/support/reflected.h) with the virtuals its callers use. */
class igMemoryPoolContextInfoView : public igVirtualObject {
public:
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
    virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22();
    virtual igResult ReadFromRegistry(igRegistry *ini, char *section);
    virtual igResult ReadFromRegistrySection(igRegistry *ini, int index);
    int _name;
    int _directory;
    unsigned char _resolveState;
    int _memoryPoolInfos;
};
/* The memory context: 46 records, each an allocator slot with its name and descriptor. Its vtable
 * is g_MemoryContext_vtable; the slots past 20 are its own. */
class MemoryContext : public igVirtualObject {
public:
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
    virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual igMemoryPoolView *GetAllocatorBySelector(int index);
    virtual int GetAllocatorByName(int name);
    virtual void SetAllocator(int index, igObject *allocator);
    virtual int GetPoolInfo(int);
    virtual int GetPoolName(void *pool);
    virtual void d26();
    virtual int FindPoolIndexByName(const char *name);
    virtual int GetPoolIndexByName(const char *handleName);             /* record index for a pool handle name */
    virtual int IndexOfAllocator(void *pool);                 /* record index holding `pool`, -1 if none */
    virtual void d30(); virtual void d31(); virtual void d32();
    virtual igResult SetPoolInfos(int, int);
    virtual igResult FillMemoryPoolInfo(int index, Gap::Core::igMemoryPoolInfo *info);
    virtual igResult SetPoolInfo(int index, Gap::Core::igMemoryPoolInfo *info, int build);
    virtual void SetFlags(unsigned flags);
    virtual void d37(); virtual void d38(); virtual void d39();
    virtual void CreateDefaultPools();
    virtual void OnStartupComplete();
    virtual int Shutdown();
    virtual void InitializeRecordNames();
    virtual igResult Initialize();
    virtual int RemoveAllAllocators();
    virtual igResult CreateDefaultContextInfo(int config, char *name);
    virtual int ReleaseContextInfo();
    virtual igResult vfunc_50();                                /* slot 48: FUN_002f5cc0 */
    virtual igResult BuildAllocator(int index, int flag);
    virtual igResult BuildAndAttachEventTracker(int index);
    virtual void RemoveAllocator(int index);
    virtual void ConfigureEventTracking();
    virtual int ShutdownEventTrackers();
    virtual void SaveEventTrackers();
    virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60();
    virtual void d61(); virtual void d62();
    virtual void PrintPoolStatistics(int, int);
    virtual void PrintStatistics(int);
    virtual void Destruct(int flags);
    int usedRecords;
    unsigned flags;
    igMemoryPoolContextInfoView *contextInfo;
    ContextRecord records[46];
};
extern "C" char g_MemoryContext_vtable[];
extern "C" MemoryContext *igMemoryPoolContextInfo_Construct(MemoryContext *self);
extern "C" void *igMemoryPoolContextInfo_Destruct(MemoryContext *self, long long deleteFlags);
extern "C" void igMemoryPoolContextInfo_Activate(MemoryContext *self);
extern "C" void igMemoryPoolContextInfo_SetEventClassName(MemoryContext *self, int arg1);
extern "C" int igMemoryPoolContextInfo_GetAllocatorBySelector(MemoryContext *arg0, int arg1);
extern "C" void *igMemoryPoolContextInfo_GetMemoryPoolByName(MemoryContext *self, const char *name);
extern "C" void igMemoryPoolContextInfo_SetAllocator(MemoryContext *self, int index, igObject *value);
extern "C" int *igMemoryPoolContextInfo_GetPoolName(MemoryContext *arg0, void *pool);
extern "C" igResult igMemoryPoolContextInfo_ReadConfiguration(MemoryContext *self, int config, int section);
extern "C" igResult igMemoryPoolContextInfo_LoadFromRegistry(MemoryContext *self, int config, int index);
extern "C" igResult igMemoryPoolContextInfo_GetPoolInfos(MemoryContext *self, int file);
extern "C" igResult igMemoryPoolContextInfo_SetPoolInfos(MemoryContext *self, int file, int arg);
/* a token points at the interned text; its header precedes it */
extern "C" void igMemoryPoolContextInfo_FillMemoryPoolInfo(int *result, MemoryContext *context, int index, Gap::Core::igMemoryPoolInfo *info);
extern "C" igResult igMemoryPoolContextInfo_SetPoolInfo(MemoryContext *self, int index, Gap::Core::igMemoryPoolInfo *desc, int build);
extern "C" void igMemoryPoolContextInfo_DeactivatePools(MemoryContext *arg0);
extern "C" char *g_presetPoolClassName;
extern "C" void igMemoryPoolContextInfo_CreateDefaultPools(MemoryContext *self);
extern "C" void igMemoryPoolContextInfo_InitializeRecordNames(MemoryContext *self);
extern "C" igResult igMemoryPoolContextInfo_Initialize(MemoryContext *self);
extern "C" void igMemoryPoolContextInfo_RemoveAllAllocators(MemoryContext *arg0);
extern "C" void igMemoryPoolContextInfo_CreateDefaultContextInfo(int *out, MemoryContext *self, int config, char *name);
extern "C" void MemoryContext_BuildAllocator(int *out, igMemoryPoolContextInfo *arg1, int idx, int flag);
extern "C" void MemoryContext_BuildAndAttachEventTracker(igResult *out, MemoryContext *self, int idx);
typedef igObject Obj6;
extern "C" void igMemoryPoolContextInfo_ConfigureEventTracking(MemoryContext *self);
enum LeakKind { LeakKindFirst = 0, LeakKindCount = 32 };
extern "C" void igMemoryPoolContextInfo_ShutdownEventTrackers(MemoryContext *self);
extern "C" void igMemoryPoolContextInfo_SaveEventTrackers(MemoryContext *arg0);
extern "C" igResult igMemoryPoolContextInfo_UpdateAllocatorsOfKind(MemoryContext *self, unsigned int kind, int free);
extern "C" void igMemoryPoolContextInfo_SetEventTag(MemoryContext *arg0, int arg1);
extern "C" void igMemoryPoolContextInfo_GetEventTag(MemoryContext *self, int arg1, int *out, int n);
extern "C" void igMemoryPoolContextInfo_SetEventTags(MemoryContext *self, int *paths, int n);
extern "C" void igMemoryPoolContextInfo_GetEventClassName(MemoryContext *slots, int arg1, int *out, int n);
extern "C" void igMemoryPoolContextInfo_SetEventClassNames(MemoryContext *arg0, int *arg1, int arg2);
extern "C" void igMemoryPoolContextInfo_SendMarker(MemoryContext *arg0, int arg1, int arg2, int arg3);
extern "C" void igMemoryPoolContextInfo_PrintPoolStatistics(MemoryContext *arg0, char *arg1, igMemoryPoolView *arg2);
extern "C" char newline_2[];
extern "C" void igMemoryPoolContextInfo_PrintStatistics(MemoryContext *arg0, int *arg1);
extern "C" igResult igMemoryPoolContextInfo_PushContext(void *arg1);
extern "C" igObject *igMemoryPoolContextInfo_PopContext(void);
extern "C" void igMemoryPoolContextInfo_RemoveMemoryPoolInfo(igMemoryPoolContextInfo *info, Gap::Core::igMemoryPoolInfo *poolInfo);
extern "C" Gap::Core::igMemoryPoolInfo *igMemoryPoolContextInfo_FindMemoryPoolInfoByName(igMemoryPoolContextInfo *arg0, int arg1);
extern "C" Gap::Core::igMemoryPoolInfo *igMemoryPoolContextInfo_FindMemoryPoolInfoByHandle(igMemoryPoolContextInfo *arg0, char *arg1);
extern "C" igResult igMemoryPoolContextInfo_ReadFromRegistry(igMemoryPoolContextInfoView *self, igRegistry *ini, char *section);
extern "C" igResult igMemoryPoolContextInfo_ReadFromRegistrySection(igMemoryPoolContextInfo *self, igRegistry *ini, int index);
extern "C" void igMemoryPoolContextInfo_Print(igMemoryPoolContextInfoView *self);

/* A memory pool's virtuals: slot 31 is igMemoryPool's IsActive() (returns _isActive);
 * slot 32 is setAutoLockAllocationState(enable) (igArenaMemoryPool and igAliasMemoryPool create
 * or drop the pool's _allocationLock semaphore); slot 52 allocates. The callers take IsActive's
 * result at full width: declared unsigned char or bool, the `== 0` test in igMemoryPoolContextInfo_Activate gains the
 * `andi 0xff` of a byte-returning callee (156 bytes against retail's 152). */
extern "C" int g_igMetaObject_vtable[4];
extern "C" void *igMetaObject_Construct(igMetaObject *meta, int extra1);
extern "C" igMetaObject *igMetaObject_Init(igMetaObject *meta);
extern "C" void *igMetaObject_CopyConstruct(igMetaObject *meta,void *source);
extern "C" void igMetaObject_ReleaseLists(igMetaObject *meta);
extern "C" int igMetaObject_CreateInstanceWithPool(igMetaObject *arg0, igMemoryPoolView *arg1);
extern "C" void igMetaObject_InheritFromBase(igMetaObject *meta,igMetaObject *parent);
extern "C" void igMetaObject_SetName(igMetaObject *meta, int name);
extern "C" void igMetaObject_AppendField(igMetaObject *meta, igMetaField *field);
extern "C" void igMetaObject_FinalizeFieldLayout(igMetaObject *arg0);
extern "C" void igMetaObject_AddField(igMetaObject *self, void *object);
extern "C" int igMetaObject_AddToMetaObjectList(igTDataList<igMetaObject *> *list, igMetaObject *object);
extern "C" void igMetaObject_AssignTypeId(igMetaObject *meta);
extern "C" igResult igMetaObject_CopyVTable(igMetaObject *meta, igMemoryPoolView *pool);
/* Name-or-default is a ?: expression, not an if with an empty then-arm. */
extern "C" igObject *igObject_CopyConstructHeader(igObject *arg0, igObject *arg1);
/* Stamps the igObject vtable, runs igObject_InitHeader, then fills the header's allocator byte
 * (+7): with the object system active it is the result of the owning allocator's virtual slot 364
 * (the owner-derived encoded allocator index); otherwise zero. */
extern "C" igObject *igObject_ConstructHeader(igObject *self);
extern "C" void igObject_Construct(igObjectDispatchView *arg0, char *arg1);
extern "C" void igObject_ConstructPooled(igObject *arg0, char *arg1);
/* Storage for a new object. Reserves size + prefix_size bytes from the given allocator, falls back
 * to the default allocator (looked up by selector) when none is passed, and to the global heap
 * when there is no allocator at all. It returns the address prefix_size bytes into the block, so a
 * header can precede the object. The allocator method called is vtable offset 216 (vfunc_54), the
 * allocate-bytes slot. */
/* An object record in an .igb object section: its meta-object index and byte size, then (old format)
 * the count of persistent fields written. */
struct FieldRecordHead { int kind; int size; int fieldCount; };
/* An igObjectList of igObjectDirEntry, or of such lists (an igIGBFile's _entryPool, one per type meta). */
static inline igObjectDirEntry *objectDirEntryAt(const igObjectList *list, int index) { return ((igObjectDirEntry *const *)list->_data)[index]; }
/* igObjectDirEntry: a directory entry holding one object (_ref) of meta-object _typeMeta; the IGB
 * file stores the type as _typeMetaIndex into its meta-object list, or by _typeMetaName. */
class igObjectDirEntryView : public igDirEntryView { public:
    igMetaObject *_typeMeta;
    int _typeMetaName;
    int _majorVersion;
    int _minorVersion;
    int _memoryPoolHandle;
    int _typeMetaIndex;
};
extern "C" void igReport_SetOutputFile(Gap::Core::igFile *arg0);
extern "C" void igReport_SetErrorFile(Gap::Core::igFile *arg0);
/* igResource (reflected.h) with its asynchronous-loading fields: the queue the loader thread
 * serves and the thread. */

extern "C" void igDirectory_ConvertObjectsOfType(Gap::Core::igDirectory *directory, const char *fromName, const char *toName);
static inline igObjectRefMetaField *AsObjectRefMetaField(void *p) {
    if (p != 0 && ((Gap::Core::igObject *)p)->isOfType((igMetaObject *)((void *)Gap::Core::igObjectRefMetaField::getClassMeta())) != 0) { return (igObjectRefMetaField *)p; }
    return 0;
}
static inline void *AsObjectList(void *p) {
    if (p != 0 && ((Gap::Core::igObject *)p)->isOfType((igMetaObject *)((void *)Gap::Core::igObjectList::getClassMeta())) != 0) { return p; }
    return 0;
}
/* An Gap::Core::igStringObj's text: its buffer, or the shared empty text when it has none. */
/* The intern pool's sorted string table (24 bytes): `entries` holds the token headers in strcmp
 * order of their text, and the lookup halves `step` (a power of two not above `count`). */
struct StringTable {
    StringPool *pool;            /* +0  owning intern pool */
    unsigned int count;          /* +4  live entries */
    unsigned int step;           /* +8  first binary-search step */
    unsigned int capacity;       /* +12 entry slots allocated */
    StringTokenHeader **entries; /* +16 */
    int emptyChunks;             /* +20 empty chunks seen while only the head chunk exists */
};
/* 36-byte storage chunk of the intern pool. Blocks are carved from the free blocks, which are
 * chained by their end addresses (StringBlockHeader footers). */
struct StringChunk {
    StringTable *table;     /* +0  table of the owning pool */
    StringChunk *next;      /* +4  next chunk in the chain */
    StringChunk *previous;  /* +8  previous chunk in the chain */
    unsigned int capacity;  /* +12 storage size in bytes */
    char *storage;          /* +16 allocator-provided storage base */
    char *storageEnd;       /* +20 end of the storage */
    char *freeHead;         /* +24 end address of the first free block, 0 when full */
    int largestFree;        /* +28 cached largest free size in bytes, -1 = unknown */
    unsigned char isEmpty;  /* +32 no strings live in the chunk */
};
typedef struct StringBlockHeader { unsigned short next; unsigned short size; } StringBlockHeader;
extern "C" void *StringTable_Destroy(StringTable *self, long long delete_flag);
extern "C" void StringTable_NotifyEmptyChunk(StringTable *table, StringChunk *chunk);
extern "C" int StringTable_SearchRetained(StringTable *table, int text, int *found, unsigned int *index);
extern "C" void StringTable_EraseAt(StringTable *self, unsigned index);
extern "C" void StringTable_InsertAt(StringTable *table, int header, int index);
extern "C" void *StringTable_AllocateObject(unsigned int size, igMemoryPoolView *pool);
extern "C" StringChunk *StringChunk_Construct(StringChunk *chunk, StringChunk *previous, StringTable *table, int capacity);
extern "C" StringChunk *StringChunk_Destroy(StringChunk *chunk, long long deleteFlags);
extern "C" int StringChunk_AllocateToken(StringChunk *head, int size, StringChunk **chunkOut, int *headerOut);
extern "C" void StringChunk_InitializeStorage(StringChunk *chunk);
extern "C" void StringChunk_FreeStorage(StringChunk *chunk);
extern "C" char *StringChunk_TakeBlock(StringChunk *self, unsigned int bytes);
extern "C" int StringChunk_MergeBlocks(StringChunk *chunk, unsigned short *previous, unsigned short *left, unsigned short *right);
extern "C" void *StringChunk_AllocateObject(unsigned int size, igMemoryPoolView *pool);
struct SymbolRecord { int name; Gap::Core::igCodeAddress address; int size; int path; };
extern "C" int percent_u[4];
extern "C" int text_0x_08x[4];
extern "C" int (*g_arenaTriggerHandler[4])(void *, int, int, int, int, int, int);
extern "C" void igArenaMemoryPool_CheckTriggerEvent(igArenaMemoryPoolView *arg0, int arg1, int arg2, int arg3);
struct igArenaChunk;
struct igArenaState;
extern "C" int text_space[];
/* A free chunk's link pair sits past its header, at +4 or +12 as the header is short or `big`;
 * `big == 0 ? 4 : 12` gives the movn form. */
struct igArenaChunk {
    unsigned char used : 1;
    unsigned char words : 4;
    unsigned size : 19;
    unsigned char poolLow : 5;
    unsigned char marked : 1;
    unsigned char relocated : 1;
    unsigned char big : 1;
    int previous;
    unsigned short sizeHigh : 12;
    unsigned poolHigh : 12;
    unsigned char extraUsed : 1;
    unsigned char extraMarked : 1;
    unsigned char extraTag : 5;
    unsigned char extraBig : 1;
};
/* A bin of the arena: a chunk header that only anchors a free list, with room after it for the two
 * links in either header form. */
struct ArenaBin {
    igArenaChunk header;
    int linkRoom[2];
};
/* The arena's 0x814-byte state record, dlmalloc's malloc_state: the fast-bin size limit with two
 * flag bits, the fast bins, the top chunk and the last remainder, 96 bins that are each a chunk
 * header with its two links, the bin map and the tuning values (bit 0 of the flags at 2016 marks
 * the system memory contiguous and makes the chunk checks test the used address range). Then the
 * list of system blocks it has taken (count / 2 peaks in maxBlockPairs, their bytes sum in
 * systemBytes), the raw memory it was given and the address range its system blocks cover. */
struct igArenaState {
    unsigned int maxFast;
    igArenaChunk *fastBins[10];
    igArenaChunk *top;
    igArenaChunk *lastRemainder;
    ArenaBin bins[96];
    unsigned int binMap[4];
    unsigned int trimThreshold;
    int topPad;
    unsigned int mmapThreshold;
    int mmapCount;
    int mmapLimit;
    int mmapPeak;
    unsigned int pageSize;
    int flags;
    int *blocks; int blockCapacity; int blockCount; int maxBlockPairs;
    int rawMemory; char _pad2040[4]; int sbrkedMem; int maxSbrkedMem; char _pad2052[4]; int systemBytes;
    unsigned int lowestAddress; unsigned int highestAddress;
};
typedef struct ElfOperatorName { const char *mangled; const char *name; } ElfOperatorName;
/* An arena chunk's payload size rounded up to a word; its header words follow in the chunk's bytes. */
static inline unsigned int alignedPayloadSize(igArenaChunk *h) {
    unsigned int size = h->size;
    if (h->big == 1) {
        size += h->sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    return size;
}
/* Chunk size in bytes: the 19-bit size (12 more bits in the third word when `big`), rounded to a word, plus the
 * header words. */
static inline unsigned int chunkBytes(igArenaChunk *h) {
    unsigned int size = h->size;
    if (h->big == 1) {
        size += h->sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    return size + (h->words + 1) * 4;
}
/* A free chunk's list links follow its header: after one word in the short form, after three in the
 * 12-byte form. */
struct ChunkLinks {
    igArenaChunk *forward;
    igArenaChunk *back;
};
static inline ChunkLinks *chunkLinks(igArenaChunk *h) {
    return (ChunkLinks *)((char *)h + (h->big == 0 ? 4 : 12));
}
/* A chunk's payload size as its header gives it. */
static inline unsigned int payloadSize(igArenaChunk *h) {
    if (h->big == 0) {
        return h->size;
    }
    return h->size + (h->sizeHigh << 19);
}
/* The index of the pool that owns a chunk, as igMemoryPool::GetPoolIndex returns it. */
static inline int chunkPoolIndex(igArenaChunk *h) {
    if (h->big == 0) {
        return h->poolLow * 2;
    }
    return (h->poolLow + (h->poolHigh << 5)) * 2;
}
/* Whether a pointer can be one of this arena's chunks: inside the pool's address range, tagged with
 * its pool index, and of a size that ends inside the range. */
#define IS_ARENA_CHUNK(self, p) ((char *)(p) >= (char *)(self)->getLowestAddress() && (char *)(p) < (char *)(self)->getHighestAddress() && chunkPoolIndex(p) == (self)->_poolIndex && payloadSize(p) < 0x20000000 && (char *)(p) + payloadSize(p) <= (char *)(self)->getHighestAddress())
/* dlmalloc's largebin_index: the bin of a chunk of 256 bytes or more. */
static inline unsigned int largeBinIndex(unsigned int size) {
    unsigned int x = size >> 8;
    unsigned int m;
    if (x >= 0x10000) {
        return 95;
    }
    {
        unsigned int n = ((x - 0x100) >> 16) & 8;
        x <<= n;
        m = ((x - 0x1000) >> 16) & 4;
        n += m;
        x <<= m;
        m = ((x - 0x4000) >> 16) & 2;
        n += m;
        x = (x << m) >> 14;
        m = 13 - n + (x & ~(x >> 1));
    }
    return 32 + (m << 2) + ((size >> (m + 6)) & 3);
}
/* Whether the system mapped a chunk on its own (dlmalloc's IS_MMAPPED), which only the 12-byte
 * header can say. */
static inline int chunkIsMapped(igArenaChunk *h) {
    if (h->big == 1) {
        return h->extraUsed;
    }
    return 0;
}
/* Whether a chunk was taken straight from the system allocator instead of the arena, which only the
 * 12-byte header can say. */
static inline int chunkIsExternal(igArenaChunk *h) {
    if (h->big == 1) {
        return h->extraMarked;
    }
    return 0;
}
/* The `used` bit of a chunk's header says the chunk before it is in use (dlmalloc's PREV_INUSE). */
static inline int chunkUsedBit(igArenaChunk *h) {
    return h->used;
}
/* The memory a chunk hands out, after its header. */
static inline char *chunkMemory(igArenaChunk *h) {
    return (char *)h + (h->big == 0 ? 4 : 12);
}
/* The chunk `offset` bytes from `h` (dlmalloc's chunk_at_offset). */
static inline igArenaChunk *chunkAtOffset(igArenaChunk *h, int offset) {
    return (igArenaChunk *)((char *)h + offset);
}
/* The bin after `bin` (dlmalloc's next_bin). */
static inline igArenaChunk *nextBin(igArenaChunk *bin) {
    return (igArenaChunk *)((char *)bin + sizeof(ArenaBin));
}
/* The header a payload of `size` bytes needs in pool `pool`. */
static inline unsigned int headerBytesFor(unsigned int size, unsigned int pool) {
    if (size >= 0x80000 || pool >= 32) {
        return 12;
    }
    return 4;
}
static inline void setForwardLink(igArenaChunk *h, igArenaChunk *to) {
    chunkLinks(h)->forward = to;
}
/* Records the payload size of a chunk that keeps its `total` bytes, growing a short header's size
 * field into the 12-byte form's when the payload needs it. */
static inline void setChunkPayload(igArenaChunk *h, unsigned int size, unsigned int total) {
    h->size = size;
    if (size >= 0x80000) {
        h->sizeHigh = size >> 19;
        if (h->big == 0) {
            h->big = 1;
            h->extraBig = 1;
            h->extraUsed = 0;
            h->extraMarked = 0;
            h->extraTag = 0;
            h->poolHigh = 0;
        }
    } else if (h->big == 1) {
        h->sizeHigh = 0;
    }
    h->words = ((total - ((size + 3) & ~3)) >> 2) - 1;
}
/* Takes a free chunk out of its bin's list. */
static inline void unlinkChunk(igArenaChunk *p) {
    igArenaChunk *fwd = chunkLinks(p)->forward;
    igArenaChunk *bck = chunkLinks(p)->back;
    chunkLinks(fwd)->back = bck;
    chunkLinks(bck)->forward = fwd;
}
/* Gives an existing chunk a new size of `total` bytes, keeping its pool and flags: a 12-byte header
 * drops its size extension when the size fits 19 bits and nothing else needs the extension word, and
 * a short header grows to the 12-byte form when the size no longer fits. */
static inline void setChunkBytes(igArenaChunk *h, unsigned int total) {
    if (h->big == 1) {
        if (total - 4 < 0x80000 && h->poolHigh == 0 && !h->extraUsed && !h->extraMarked) {
            h->size = total - 4;
            h->words = 0;
            h->extraBig = 0;
        } else {
            h->size = total - 12;
            h->sizeHigh = (total - 12) >> 19;
            h->words = 2;
        }
    } else {
        if (total - 4 >= 0x80000) {
            h->size = total - 12;
            h->sizeHigh = (total - 12) >> 19;
            h->big = 1;
            h->extraBig = 1;
            h->extraUsed = 0;
            h->extraMarked = 0;
            h->extraTag = 0;
            h->poolHigh = 0;
            h->words = 2;
        } else {
            h->size = total - 4;
            if (h->big == 1) {
                h->sizeHigh = 0;
                h->words = 2;
            } else {
                h->words = 0;
            }
        }
    }
}
/* Writes a fresh header for a chunk of the arena `self`, tagged with the pool's index: the 12-byte
 * form when the payload size needs more than 19 bits, the pool index more than 5, or the chunk is
 * system-mapped, else the short form. A caller that knows the chunk's `total` bytes but not its
 * payload passes a size of -1; one that knows the payload may pass a total of 0 to take the
 * header's own size. */
static inline void initChunkHeader(igArenaMemoryPoolView *self, igArenaChunk *h, unsigned int size, unsigned int total, int mapped) {
    unsigned int pool = (unsigned int)self->_poolIndex >> 1;
    h->poolLow = pool;
    h->relocated = 0;
    h->marked = 0;
    h->used = 0;
    if (size == (unsigned int)-1 && total != 0) {
        if (total >= 0x80004 || pool >= 32 || mapped) {
            size = total - 12;
            h->sizeHigh = size >> 19;
            h->poolHigh = pool >> 5;
            h->big = 1;
            h->extraBig = 1;
            h->extraUsed = mapped;
            h->extraMarked = 0;
            h->extraTag = 0;
            h->words = 2;
        } else {
            size = total - 4;
            h->big = 0;
            h->words = 0;
        }
    } else {
        if (size >= 0x80000 || pool >= 32 || mapped) {
            h->sizeHigh = size >> 19;
            h->poolHigh = pool >> 5;
            h->big = 1;
            h->extraBig = 1;
            h->extraUsed = mapped;
            h->extraMarked = 0;
            h->extraTag = 0;
            if (total == 0) {
                total = ((size + 3) & ~3) + 12;
            }
        } else {
            h->big = 0;
            if (total == 0) {
                total = ((size + 3) & ~3) + 4;
            }
        }
        h->words = ((total - ((size + 3) & ~3)) >> 2) - 1;
    }
    h->size = size;
}
/* An empty in-use header: the two fenceposts that close off a top chunk the arena can no longer
 * extend are written this way. */
static inline void initFencepost(igArenaChunk *h) {
    h->poolLow = 0;
    h->relocated = 0;
    h->marked = 0;
    h->used = 0;
    h->big = 0;
    h->words = 0;
    h->size = 0;
}
/* Set when the answer to a notice asks not to see it again. */
/* Checks the whole heap when it is made and again when it goes out of scope; the allocator entry
 * points make one at integrity level 3. */
struct ArenaHeapCheck {
    igArenaMemoryPoolView *pool;
    ArenaHeapCheck(igArenaMemoryPoolView *p) : pool(p) { pool->checkHeapInternal(); }
    ~ArenaHeapCheck() { pool->checkHeapInternal(); }
};
struct TaggedTailByte { unsigned char low : 7; unsigned char extended : 1; };
/* Each member of a gang allocation is preceded by this record: its byte distance from the first
 * member's record, and (first member only) the number of members still allocated. */
struct GangRecord {
    unsigned short offset;
    unsigned short count;
    int reserved;
};
/* chunkBytes in signed arithmetic, used where the gang allocators find a member's guard word. Retail
 * loads a second -4 there instead of reusing the unsigned mask of the header code, which a signed
 * mask gives. */
static inline int signedChunkBytes(igArenaChunk *h) {
    int size = h->size;
    if (h->big == 1) {
        size += h->sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    return size + (h->words + 1) * 4;
}

/* Rounds a byte count up to 8. The signed parameter keeps the caller's own addition apart from the
 * rounding one (retail adds 12 and then 7). */
static inline int roundUp8(int bytes) { return (bytes + 7) & ~7; }

/* Writes the tagged header of a block a pool hands out whole: owner pool, payload size, and the
 * 12-byte form when the size or the pool index does not fit the short one or the block is `external`
 * (taken straight from the system allocator; the header then carries `extraMarked`). `total` is the
 * block's byte count when the caller knows it, else 0 and the header's own bytes are added to the
 * rounded payload. Gang members are `marked`. */
static inline void initBlockHeader(igMemoryPoolView *self, igArenaChunk *h, unsigned size, unsigned total, bool marked, bool external) {
    int id = self->getMemoryPoolIndex() >> 1;
    h->poolLow = id;
    h->relocated = 0;
    h->marked = marked;
    h->used = 0;
    if (size >= 0x80000 || id >= 32 || external) {
        h->sizeHigh = size >> 19;
        h->poolHigh = id >> 5;
        h->big = 1;
        h->extraBig = 1;
        h->extraUsed = 0;
        h->extraMarked = external;
        h->extraTag = 0;
        if (total == 0) {
            total = ((size + 3) & ~3) + 12;
        }
    } else {
        h->big = 0;
        if (total == 0) {
            total = ((size + 3) & ~3) + 4;
        }
    }
    h->words = ((total - ((size + 3) & ~3)) >> 2) - 1;
    h->size = size;
}

/* Whether a pool-option bit is set, as 0 or 1. */
static inline int hasPoolOption(int flags, int mask) { return (flags & mask) != 0; }
/* Disable step of the stack pool: run virtual slot 124 (vfunc_31, which copies +116 to +132 and
 * recomputes +136 as the 4-byte-aligned end: +132 plus the 64-bit size at +120, less 4), then
 * clear _isActive. The alias pool has the same pair: its slot 128 calls the receiver's slot 124
 * and then clears the active byte. */
/* The stack pool records each block's size in a word pushed down from _nextInt; the top bit marks
 * a freed block. */
struct StackBlockRecord { unsigned size : 31; unsigned freed : 1; };
extern "C" int g_vtable[4];
/* Pages counted by state (the two-bit page-table values the memory map prints as "Heap: Unknown",
 * "Free", "Blocked" and "Allocated"). */
struct PageStateCounts { int unknown; int available; int blocked; int allocated; };
/* One row of the memory map: a region's first address and size, its annotation and its pool name.
 * Rows are allocated from the non-tracked pool (DumpRegion_Allocate), zeroed (DumpRegion_Init) and freed
 * (DumpRegion_Destruct -> DumpRegion_Free). */
struct DumpRegion { unsigned start; unsigned size; char annotation[80]; char poolName[80]; };
extern "C" int g_vtable[4];
extern "C" char text_Size[];
extern "C" void SystemAllocatorBase_AllocateSized(SystemAllocator *self, unsigned int size);
extern "C" void SystemAllocatorBase_AllocateAligned(SystemAllocator *self, unsigned int size);
extern "C" void SystemAllocatorBase_FreeAligned(SystemAllocator *self, void *block, int size);
extern "C" void SystemAllocatorBase_ReallocateAligned(SystemAllocator *self, void *block, unsigned int size, unsigned int old);
extern "C" void SystemAllocatorBase_AdjustHeap(SystemAllocator *self, int n);
extern "C" unsigned SystemAllocatorBase_AllocateRange(SystemAllocator *self, unsigned a, int n);
extern "C" igResult SystemAllocatorBase_FreeRange(SystemAllocator *self, int arg2, int arg3);
extern "C" int SystemAllocatorBase_GetStackSize(SystemAllocator *self);
extern "C" int SystemAllocatorBase_GetPageSize(SystemAllocator *self);
extern "C" igObject *SystemAllocatorBase_Destruct(igObject *self, long long deleteFlags);
extern "C" int SystemAllocatorBase_GetBlockSize(SystemAllocator *self);
extern "C" void SystemAllocatorBase_GetStatistics(SystemAllocator *self, int *out);
extern "C" int FUN_003296d0(SystemAllocator *self);
extern "C" igResult SystemAllocatorBase_SetPageState(SystemAllocator *self, int state, unsigned int addr, int len);
extern "C" void SystemAllocatorBase_DumpPageTables(SystemAllocator *self);
extern "C" void SystemAllocatorBase_PrintStatistics(SystemAllocator *self);
extern "C" DumpRegion *DumpRegion_Init(DumpRegion *row);
extern "C" DumpRegion *DumpRegion_Allocate(int size);
extern "C" void SystemAllocatorBase_PrintMemoryMap(SystemAllocator *self, char *title, char *path, int a, int b, int c, int d);
extern "C" void SystemAllocatorBase_CollectProgramRegions(SystemAllocator *self, int arg1);
extern "C" void SystemAllocatorBase_CollectHeapRegions(SystemAllocator *self, int arg1);
extern "C" void *SystemAllocatorBase_AllocateTable(SystemAllocator *self, unsigned int size);
extern "C" void SystemAllocatorBase_FreeTable(SystemAllocator *self, void *block);
/* sceGetstat's sce_stat and sceDread's sce_dirent (Sony sifdev.h). */
struct FolderFileStat { int mode; char rest[60]; };
struct FolderEntry { FolderFileStat stat; char name[256]; void *reserved; };
enum { SCE_STM_FMT = 0xF000, SCE_STM_FDIR = 0x1000 };
struct FolderEntryWide { char bytes[328]; };
extern "C" char *g_igPsx2Media_deviceNames[];
extern "C" char _stack_size[];
extern "C" char __code_start__[];
extern "C" char __data_start__[];
extern "C" char __initialized_data_size__[];
extern "C" char __uninitialized_data_start__[];
extern "C" char __uninitialized_data_size__[];
extern "C" char __fast_memory_start__[];
extern "C" char __fast_memory_size__[];
extern "C" void SystemAllocator_GetStatistics(SystemAllocator *self, SystemMemoryStatistics *stats);
extern "C" void SystemAllocator_CollectHardwareRegions(SystemAllocator *self, igDataList *regions);
extern "C" void SystemAllocator_CollectProgramRegions(SystemAllocator *self, igDataList *regions);
extern "C" char text_Memory_Main[];
extern "C" char text_Platform[];
extern "C" char text_Memory_Fast[];
extern "C" char text_Section_Static_Cons[];
extern "C" char text_Section_VTables[];
extern "C" char text_Section_Small_Data[];
#include "dw4/runtime/exception.h"
extern "C" char __small_data_start__[];
extern "C" char __small_data_size__[];

#endif
