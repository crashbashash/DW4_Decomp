#ifndef DW4_ENBAYA_PGMEMORYMANAGEMENT_H
#define DW4_ENBAYA_PGMEMORYMANAGEMENT_H

/* What the codec allocates with; a program may hand it its own. */
class PgMemoryManagementInterface {
public:
    virtual ~PgMemoryManagementInterface() {}
    virtual void *allocate(unsigned int size) = 0;
    virtual void free(void *memory) = 0;
    virtual void *reallocate(void *memory, unsigned int size) = 0;
    virtual void *allocateArray(unsigned int count, unsigned int size) = 0;
    virtual void freeArray(void *memory) = 0;
};

extern "C" {
/* Prepares the codec, on the first call only: with `memory`, or the C library's functions when it is 0. */
void Enbaya_Initialize(PgMemoryManagementInterface *memory);
void Enbaya_InitMemoryManagement(PgMemoryManagementInterface *memory);
}

#endif
