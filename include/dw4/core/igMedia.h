#ifndef DW4_CORE_IGMEDIA_H
#define DW4_CORE_IGMEDIA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A device with files, chosen by the prefix of a path. 8 bytes. */
class igMedia : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igMedia)
    virtual int createFile() = 0;
    virtual void deleteFile(int fileHandle) = 0;
    virtual igResult open(int fileHandle, igStringRef name, igFile::OpenMode openMode) = 0;
    virtual void close(int fileHandle) = 0;
    virtual int write(int fileHandle, const void *mem, int numBytes) = 0;
    virtual int read(int fileHandle, void *mem, int numBytes) = 0;
    virtual void readAsynchronous(int fileHandle, void *mem, int numBytes, igIOCallbackFunction *function, int token) = 0;
    virtual int seek(int fileHandle, int offset, int whence) = 0;
    virtual int tell(int fileHandle) = 0;
    virtual bool handlesPrefix(const char *filename, int prefixSize) = 0;
    static igMedia *findMedia(const char *filename);
    static void setDefaultMedia(igMedia *media);
    static void registerMedia(igMedia *media);
private:
    static void arkRegisterUser();
    static void userRegister();
    static void userUnregister();
    static igMedia *gDefaultMedia;
    static igSmartPointer<igMediaList> gRegisteredMedia;
    static void _classDestructor();
};
}
}

#endif
