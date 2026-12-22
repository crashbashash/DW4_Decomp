#ifndef DW4_CORE_LIBRARY_H
#define DW4_CORE_LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMemoryPoolList.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igEventData.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igSystemMemory.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igOutput.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igPsx2MediaFile.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igStringMetaField.h"
typedef igArenaMemoryPool igArenaMemoryPoolView;
typedef igAliasMemoryPool igAliasMemoryPoolView;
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
        ((igDataList *)list)->setCapacity(capacity, sizeof(T));
    }
}

#include "dw4/core/igobject_release.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/runtime/init_cpp.h"
#include "dw4/sony/libcdvd_calls.h"
/* Releases a reference field through a copy, so the field is read once. */
#define RELEASE_REF(p) do { igObject *t_ = (igObject *)(p); if (t_ != 0) { t_->release(); } } while (0)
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
        else IG_PRINTF((__VA_ARGS__)) \
    } while (0)
#define RESERVED(n) virtual void reserved_##n()
#define PAGE_POOL_ALIGNMENT 0x1000

extern "C" void CoreLibrary_MarkRegistered(void);
#include "dw4/core/igCharList.h"
#include "dw4/core/igShortList.h"
#include "dw4/support/emptyString.h"
#include "dw4/core/igSemaphore.h"
extern "C" void igErrorHandler_ExitCallback(void);
class igResult;
extern "C" void __do_global_ctors();
extern "C" void __do_global_dtors();
class igResult;
class igFileView;
class igMediaFileView;

class igMetaFieldView;
class igMetaFieldView;
extern "C" void igObject_RegisterInstance(void **arg0, void *arg1);
extern "C" void igObject_FreeStorage(const igObject *object, void *storage);
class igObjectDirEntryView;
extern "C" char *igRefMetaField_SkipPastChar(char *s, char ch);
extern "C" bool igRegistry_ParseEnumFlags(const char *text, unsigned int *value, const igMetaEnum *metaEnum, const char *format);
extern "C" bool igRegistry_ParseEnumValue(const char *text, int *value, const igMetaEnum *metaEnum, const char *format);
extern "C" void igResource_AsyncLoadThreadProc(int *result, igDirectory *file);
extern "C" void igResource_WrapRootInSceneInfo(igDirectory *directory);
extern "C" char *igMetaEnum_GetNamesByMask(char *buffer, int size, int mask, int metaEnum);
extern "C" char *igMetaEnum_GetValueName(char *buffer, int size, int value, int metaEnum);
typedef struct ElfValueName { int value; const char *name; } ElfValueName;
/* sceOpen flags and sceLseek origins (Sony sifdev.h). */
enum { SCE_RDONLY = 0x1, SCE_WRONLY = 0x2, SCE_RDWR = 0x3, SCE_APPEND = 0x100, SCE_CREAT = 0x200, SCE_TRUNC = 0x400 };
enum { SCE_SEEK_SET = 0, SCE_SEEK_CUR = 1, SCE_SEEK_END = 2 };
extern "C" char *igPsx2_ResolveModulePath(char *name, int kind);
extern "C" igResult igPsx2_LoadIopModuleEx(char *name, int kind, int argLength, const char *args, int *moduleId);
extern "C" void igPsx2_BeforeRebootIop(void);
extern "C" void igPsx2_RebootIop(void);
extern "C" void igPsx2_InitializeIop(void);
extern "C" void igPsx2_SetupOutputFiles(void);
extern "C" int iPollSema(int);
extern "C" int iResumeThread(int);
extern "C" int iChangeThreadPriority(int, int);
/* igSmartPointer's deleting destructor as retail emitted it out of line, one copy per pointee
 * class; the deletion flag
 * is a signed short. */
extern "C" int text_size[4];
extern "C" char data[];

/* Class factory of igAliasMemoryPool. Once the object system is running it registers the class and
 * creates the pool through its metaobject on `allocator`. During bootstrap, before the object
 * system exists, it allocates the 184-byte pool by hand, constructs it, and then runs InitDefaults and
 * userConstruct(0) on it. Those calls are not guarded against a failed allocation. */
class igResult;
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
#include "dw4/core/igStringRef.h"
extern "C" igMetaField *g_igMetaObjectNameField;
/* Looks a registered metaobject up by class name. The object system's metadata registry (the
 * pointer list at +24) is searched on the `_name` field of igMetaObject; an inactive object system
 * (flag byte at +0 clear) finds nothing. */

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
class igDirEntryView : public igVirtualObject { public:
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10();
    virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18();
    virtual igDirEntryView *CloneViaMetadata(int copyMode);                     /* vfunc_21 */
    virtual void d20();
    virtual void SetRef(int ref);
    virtual void RetainRef(int ref);
    virtual void d25();
    virtual igDirEntryView *Resolve(igIGBFile *file);                /* vfunc_26 */
    virtual void SetReferenceIndex(int index);                                  /* vfunc_27 */
    virtual void ReleaseSharedRef(int ref);
    virtual void SetMemoryPool(int pool);                                       /* vfunc_29 */
    virtual int MemoryPoolIndex();                                              /* vfunc_30 */
    virtual void ReadFinished(igIGBFile *file);                      /* vfunc_31 */
    virtual void ResolveEntry(igIGBFile *file);
    virtual void ResolveRefOld(igIGBFile *file);
    virtual void ResolveRef(igIGBFile *file);
    virtual void ReadMemory(igIGBFile *file);
    virtual void RegisterRef(int flag);
    virtual void PostProcess(igIGBFile *file);
    virtual int PrepareWrite(igIGBFile *file);
    virtual int ComputeWriteSize(igIGBFile *file);
    virtual void WriteObject(igIGBFile *file);
    virtual int WriteMemory(igIGBFile *file);
    virtual void d42();
    virtual int ResolveDirectory(int loadFunction);
    int _name; int _index; int _resolveMethod; int _refType; int _ref;
};
/* Removes the object at `index`, releasing it, and clears the vacated last slot. */
static inline void objectListRemoveRetained(igTDataList<igObject *> *list, int index) {
    igObject *o = list->_data[index];
    IG_OBJECT_RELEASE(o);
    List_RemoveWordAt((igDataList *)list, index);
    list->_data[list->_count] = 0;
}
extern "C" int igDirectory_AddObjectCallback(int arg0, igMetaFieldView *arg1, igDirectory *arg2);
/* An object list's insert: the list takes its own reference, then copies the pointer word in. */
template <class T> static inline void insertObject(igDataList *list, int index, T *object) {
    RetainedWord<T> word(object);
    List_InsertWords(list, index, 1, &word);
}

struct LocationRecord { Gap::Core::igCodeAddress address; int name; int offset; int file; int line; };
/* The result type has a constructor, so the return writes straight through the saved hidden
 * pointer. */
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
static inline igObject *registeredMetaField(__internalObjectList *fields, int index) {
    return fields->get(index);
}
/* An .igb table section header: its byte size, a version word and the entry count. */
struct IgbSectionHeader { int size; int pad; int count; };
struct NameHeader { int size; int count; };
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
    bool _isBinary;
    bool _isOpen;
    unsigned char _write;
    unsigned char _read;
    int _bufSize;
    int _fileSize;
    int _bufPos;
    unsigned char *_fBuf;
    igMediaView *_media;
};
extern "C" Gap::Core::igPsx2SystemMemory g_igPsx2SystemMemory;
/* One slot of igMemoryDictionary's open-addressed table: the address of a block and the index of its pool,
 * which is kUnusedEntry for a slot never used and kRemovedEntry for a removed one. */
struct MemoryEntry { const void *address; int poolIndex; };
enum { kUnusedEntry = -1, kRemovedEntry = -2 };
/* matching construct: hand search — the list is the last parameter, evaluated after the stored object */
static inline void objectListSetRetained(int index, igObject *object, igObjectList *list) {
    if (object != 0) object->ref();
    igObject *old = ((igObject **)list->_data)[index];
    if (old != 0) {
        old->release();
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igObject **)list->_data)[index] = object;
    }
}
/* Allocator registry index lookup and encoded-index publication. An allocator is identified in
 * saved data by "registry index << 1 | which-registry": the primary list gives an even code, the
 * secondary list an odd one. */
extern "C" char *g_memoryContextNames[46];
extern "C" char *g_presetPoolClassName;
extern "C" char newline_2[];

/* A memory pool's virtuals: slot 31 is igMemoryPool's IsActive() (returns _isActive);
 * slot 32 is setAutoLockAllocationState(enable) (igArenaMemoryPool and igAliasMemoryPool create
 * or drop the pool's _allocationLock semaphore); slot 52 allocates. The callers take IsActive's
 * result at full width: declared unsigned char or bool, the `== 0` test in igMemoryPoolContext::activate gains the
 * `andi 0xff` of a byte-returning callee (156 bytes against retail's 152). */
/* Name-or-default is a ?: expression, not an if with an empty then-arm. */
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
extern "C" void igDirectory_ConvertObjectsOfType(igDirectory *directory, const char *fromName, const char *toName);
static inline igObjectRefMetaField *AsObjectRefMetaField(void *p) {
    if (p != 0 && ((igObject *)p)->isOfType(igObjectRefMetaField::getClassMeta()) != 0) { return (igObjectRefMetaField *)p; }
    return 0;
}
static inline void *AsObjectList(void *p) {
    if (p != 0 && ((igObject *)p)->isOfType(igObjectList::getClassMeta()) != 0) { return p; }
    return 0;
}
/* An Gap::Core::igStringObj's text: its buffer, or the shared empty text when it has none. */
struct SymbolRecord { int name; Gap::Core::igCodeAddress address; int size; int path; };
extern "C" int percent_u[4];
extern "C" int text_0x_08x[4];
extern "C" int text_space[];
#include "src/engine/core/igArenaChunk.h"
typedef struct ElfOperatorName { const char *mangled; const char *name; } ElfOperatorName;
/* Whether a pool-option bit is set, as 0 or 1. */
static inline int hasPoolOption(int flags, int mask) { return (flags & mask) != 0; }
/* The stack pool records each block's size in a word pushed down from _nextInt; the top bit marks
 * a freed block. */
struct StackBlockRecord { unsigned size : 31; unsigned freed : 1; };
extern "C" char text_Size[];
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
