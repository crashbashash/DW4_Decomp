#ifndef DW4_CORE_IGPSX2MEDIAFILE_H
#define DW4_CORE_IGPSX2MEDIAFILE_H

#include <string.h>
#include "dw4/core/igMemory.h"
#include "dw4/core/igStringRef.h"

/* What igPsx2Media asks of the file server on the IOP (igFileIO.irx). */
enum MediaCommand {
    kMediaOpen = 2,
    kMediaClose = 3,
    kMediaSeek = 4,
    kMediaRead = 6,
    kMediaWrite = 7,
    kMediaSetHeadAndTailBuffer = 19
};

/* One open file of igPsx2Media. */
struct MediaHandle {
    igStringRef name;   /* the path the server was given */
    int mode;           /* igFile::OpenMode */
    int descriptor;     /* the server's, negative when the file did not open */
};

/* A request in igPsx2Media's command buffer. Its first four words are what every command sends; the server's answer
 * to those overwrites `kind`, and the answer to a read, which sends eight, is `reply`. */
struct MediaIoRequest {
    int descriptor;
    int buffer;
    int size;
    int reserved;
    int kind;
    int callback;
    int token;
    int done;
    int reply;
};

/* What kMediaOpen sends: sceOpen's flags and the path. */
struct MediaOpenRequest {
    int flags;
    char path[1];   /* as long as it is */
};

/* What the server sends back while a read runs, as far as its command asks for it: the unaligned ends of the data, then the
 * result. */
enum { kCompletionEnds = 1, kCompletionFinished = 2 };
struct MediaRpcCompletion {
    char header[12];
    int kind;
    union {
        struct { int headSize; int tailSize; char *head; char *tail; } ends;
        struct { void (*callback)(int, int); int token; int result; int *done; } finished;
    } data;
};

/* igPsx2Media's open files: a handle is an index into `handles`, and `freeHandles` is the stack of the free ones. */
struct MediaHandlePool {
    unsigned short capacity;
    unsigned short freeCapacity;
    unsigned short freeCount;
    unsigned short *freeHandles;
    MediaHandle *handles;

    MediaHandlePool(int count) {
        capacity = count;
        freeCount = count;
        freeCapacity = count;
        handles = (MediaHandle *)Gap::Core::igMemory::igCalloc(capacity, sizeof(MediaHandle));
        freeHandles = (unsigned short *)Gap::Core::igMemory::igCalloc(freeCapacity, sizeof(unsigned short));
        for (int i = 0; i < freeCount; i++) {
            freeHandles[i] = i;
        }
    }
    ~MediaHandlePool() {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)handles);
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)freeHandles);
    }
    static void *operator new(unsigned int size) { return Gap::Core::igMemory::igMalloc(size); }
    static void operator delete(void *block) { Gap::Core::igMemory::operator delete(block); }

    /* Takes a free handle, adding four when none is left. */
    int getFreeElement() {
        if (freeCount == 0) {
            handles = (MediaHandle *)Gap::Core::igMemory::igRealloc(handles, (capacity + 4) * sizeof(MediaHandle));
            memset((char *)handles + capacity * sizeof(MediaHandle), 0, 4 * sizeof(MediaHandle));
            if (freeCapacity < 4) {
                freeHandles = (unsigned short *)Gap::Core::igMemory::igRealloc((Gap::igMemoryRef)freeHandles, 4 * sizeof(unsigned short));
                freeCapacity = 4;
            }
            int i = 0;
            do {
                freeHandles[i] = capacity + i;
                i++;
            } while (i < 4);
            freeCount = 4;
            capacity += 4;
        }
        int handle = freeHandles[freeCount - 1];
        freeCount = freeCount - 1;
        return handle;
    }

    /* Gives a handle back; the stack grows by eight when it is full. */
    void freeElement(int handle) {
        if (handle < capacity && handle >= 0) {
            if (freeCount >= freeCapacity) {
                freeCapacity += 8;
                freeHandles = (unsigned short *)Gap::Core::igMemory::igRealloc((Gap::igMemoryRef)freeHandles, freeCapacity * sizeof(unsigned short));
            }
            freeHandles[freeCount] = handle;
            freeCount++;
        }
    }

    MediaHandle *getElement(int handle) { return &handles[handle]; }
};

#endif
