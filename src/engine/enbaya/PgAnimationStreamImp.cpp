#include "dw4/enbaya/PgAnimationStream.h"
#include "dw4/enbaya/PgMemoryManagement.h"
#include <stdlib.h>

PgAnimationStreamImp::PgAnimationStreamImp()
{
    _data = (char *)&this[1];
}

PgAnimationStreamImp::~PgAnimationStreamImp()
{
}

PgAnimationStreamImp *PgAnimationStreamImp::create(void *memory)
{
    return new (memory) PgAnimationStreamImp;
}

int PgAnimationStreamImp::getSize()
{
    return sizeof(PgAnimationStreamImp) + _firstKeyCodesSize + _firstKeyBytesSize + _firstKeyShortsSize
        + _firstKeyWordsSize + _changeCodesSize + _changeNibblesSize + _changeBytesSize + _changeShortsSize
        + _changeWordsSize + _runCodesSize + _runBytesSize + _runShortsSize + _runWordsSize + _changeMasksSize;
}

void PgAnimationStreamImp::reserved()
{
}

int PgAnimationStreamImp::getHeaderSize()
{
    return sizeof(PgAnimationStreamImp);
}

int PgAnimationStreamImp::getTrackCount()
{
    return _trackCount;
}

float PgAnimationStreamImp::getDuration()
{
    return _duration;
}

void PgAnimationStreamImp::operator delete(void *memory)
{
}

void *PgAnimationStreamImp::operator new(unsigned int size, void *memory)
{
    return memory;
}

/* The memory management in use: the program's, or one of the C library's functions. */
class PgMemoryManagement {
public:
    void initialize(PgMemoryManagementInterface *memory);

    PgMemoryManagementInterface *_memory;
};

class PgMemoryManagementDefault : public PgMemoryManagementInterface {
public:
    virtual ~PgMemoryManagementDefault();
    virtual void *allocate(unsigned int size);
    virtual void free(void *memory);
    virtual void *reallocate(void *memory, unsigned int size);
    virtual void *allocateArray(unsigned int count, unsigned int size);
    virtual void freeArray(void *memory);

    static void *operator new(unsigned int size, void *memory) { return memory; }
    static void operator delete(void *memory) {}
};

PgMemoryManagement *g_memoryManagement;

void Enbaya_InitMemoryManagement(PgMemoryManagementInterface *memory)
{
    if (g_memoryManagement == 0) {
        if (memory == 0) {
            g_memoryManagement = (PgMemoryManagement *)malloc(sizeof(PgMemoryManagement));
        } else {
            g_memoryManagement = (PgMemoryManagement *)memory->allocate(sizeof(PgMemoryManagement));
        }
        g_memoryManagement->initialize(memory);
    }
}

void PgMemoryManagement::initialize(PgMemoryManagementInterface *memory)
{
    if (memory != 0) {
        _memory = memory;
    } else {
        _memory = new (malloc(sizeof(PgMemoryManagementDefault))) PgMemoryManagementDefault;
    }
}

PgMemoryManagementDefault::~PgMemoryManagementDefault()
{
}

void *PgMemoryManagementDefault::allocate(unsigned int size)
{
    return ::malloc(size);
}

void PgMemoryManagementDefault::free(void *memory)
{
    ::free(memory);
}

void *PgMemoryManagementDefault::reallocate(void *memory, unsigned int size)
{
    return ::realloc(memory, size);
}

void *PgMemoryManagementDefault::allocateArray(unsigned int count, unsigned int size)
{
    return ::calloc(count, size);
}

void PgMemoryManagementDefault::freeArray(void *memory)
{
    ::free(memory);
}
