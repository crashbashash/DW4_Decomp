#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beFileChkObj.h"
#include "dw4/game/beLuaState.h"
#include "dw4/audio/igAdxFile.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"

extern "C" int igLuaState_RunString(igLuaState *state, const char *source);
extern "C" int igLuaState_RunBuffer(igLuaState *state, const char *buffer, unsigned int size, const char *name);
extern "C" int beLuaState_RunString(beLuaState *self, const char *source);
extern "C" int beLuaState_RunBuffer(beLuaState *self, const char *buffer, unsigned int size, const char *name);
extern "C" igMetaObject *beLuaState_GetMeta(void);
extern "C" int igLuaState_Close(beLuaState *);
extern "C" void beLuaState_userDestruct(beLuaState *self);
#pragma push
#pragma readonly_strings on

/* Owning stack reference to the script locator; released on scope exit (reference count in the low
 * 23 bits of _refCount). */

/* Owning stack reference to the script reader; released on scope exit. */
class ReaderRef {
public:
    igObject *p;
    ReaderRef(igObject *o) : p(o) {}
    ~ReaderRef() { igObject *o = p; igObject::release(o); }
};
extern "C" int beLuaState_RunFile(beLuaState *self, const char *fileName);

void beLuaState_userDestruct(beLuaState *self) {
    int allocator;

    if (self->_lp != 0) {
        allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
        allocator = (g_useOwnerAllocator != 0) ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
        Memory_FreeBufferWithAllocator((void *)self->_lp, (igMemoryPoolView *)allocator);
    }
    igLuaState_Close(self);
}

int beLuaState_RunString(beLuaState *self, const char *source)
{
    return igLuaState_RunString((igLuaState *)self, source);
}

int beLuaState_RunFile(beLuaState *self, const char *fileName) {
    int allocator;
    int fileSize;
    char *buffer;
    int length;
    bool found;
    allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
    allocator = (g_useOwnerAllocator != 0) ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
    igSmartPointer<igObject> locator((igObject *)Gap::Bec::beFileChkObj::_instantiateFromPool((igMemoryPoolView *)allocator));
    if (beFileChkObj_FileExists((beFileChkObj *)locator.p, fileName) == 0) {
        return 2;
    }
    allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
    allocator = (g_useOwnerAllocator != 0) ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
    ReaderRef reader((::igObject *)Gap::igAdxFile::_instantiateFromPool((igMemoryPoolView *)allocator));
    if (((Gap::Core::igFile *)reader.p)->fopen(fileName, "rb") == 0) {
        return -1;
    }
    fileSize = ((Gap::igAdxFile *)reader.p)->getFileSize();
    if (self->_lp != 0) {
        allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
        allocator = (g_useOwnerAllocator != 0) ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
        Memory_FreeBufferWithAllocator((void *)self->_lp, (igMemoryPoolView *)allocator);
    }
    allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
    allocator = (g_useOwnerAllocator != 0) ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
    self->_lp = (int)Memory_AllocateAlignedWithAllocator(fileSize, 0x40, (igMemoryPoolView *)allocator);
    if (self->_lp == 0) {
        ((Gap::Core::igFile *)reader.p)->fclose();
        return -1;
    }
    ((Gap::igAdxFile *)reader.p)->setUseBuffer(0);
    ((Gap::igAdxFile *)reader.p)->setUseAsync(0);
    ((Gap::Core::igFile *)reader.p)->fread((void *)self->_lp, 1, fileSize);
    ((Gap::igAdxFile *)reader.p)->waitForReadEnd();
    ((Gap::igAdxFile *)reader.p)->setUseBuffer(1);
    ((Gap::igAdxFile *)reader.p)->setUseAsync(1);
    ((Gap::Core::igFile *)reader.p)->fclose();
    buffer = (char *)self->_lp;
    found = false;
    length = 0;
    for (; length < fileSize; length++) {
        char *p = buffer + length;
        if (p[0] == 0x5B && p[1] == 0x45 && p[2] == 0x4F && p[3] == 0x46 && p[4] == 0x5D) {
            found = true;
            p[0] = 0x30;
            break;
        }
    }
    if (!found) {
        return -1;
    }
    /* beLuaState extends igLuaState; the reflected layout flattens both onto igObject */
    fileSize = igLuaState_RunBuffer((igLuaState *)self, buffer, length, fileName);
    return fileSize;
}

int beLuaState_RunBuffer(beLuaState *self, const char *buffer, unsigned int size, const char *name)
{
    return igLuaState_RunBuffer((igLuaState *)self, buffer, size, name);
}

igMetaObject *beLuaState_GetMeta(void)
{
    return g_beLuaState_metaObject;
}

#pragma pop
