#ifndef DW4_CORE_IGPSX2MEDIA_H
#define DW4_CORE_IGPSX2MEDIA_H

#include "dw4/core/igMedia.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPsx2IopRpcConnection.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringRef.h"

struct MediaHandlePool;
struct MediaIoRequest;
struct MediaRpcCompletion;

namespace Gap {
namespace Core {
/* Files that a server on the IOP reads and writes. 40 bytes. */
class igPsx2Media : public igMedia {
public:
    char *_headAndTailBuffer;                      /* +8 */
    igSmartPointer<igPsx2IopRpcConnection> _connection; /* +12 */
    igSmartPointer<igSemaphore> _sema;             /* +16 */
    MediaIoRequest *_commandBuffer;                /* +20 */
    char *_writeBuffer;                            /* +24 */
    MediaHandlePool *_handlePool;                  /* +28 */
    igSmartPointer<igStringObj> _conversionString; /* +32 */
    bool _initialized;                             /* +36 */
    char _pad37[3];
    IG_OBJECT_DEFINE(igPsx2Media)
private:
    static igMetaField *k_headAndTailBuffer;
public:
    static igMetaField *k_connection;
    static igMetaField *k_sema;
    static igMetaField *k_commandBuffer;
    static igMetaField *k_writeBuffer;
    static igMetaField *k_handlePool;
    static igMetaField *k_conversionString;
    static igMetaField *k_initialized;
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userDeallocateFields();
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userResetFields(bool resetPersistent);
    virtual int createFile();
    virtual void deleteFile(int fileHandle);
    virtual igResult open(int fileHandle, igStringRef name, igFile::OpenMode openMode);
    virtual void close(int fileHandle);
    virtual int write(int fileHandle, const void *mem, int numBytes);
    virtual int read(int fileHandle, void *mem, int numBytes);
    virtual void readAsynchronous(int fileHandle, void *mem, int numBytes, igIOCallbackFunction *function, int token);
    virtual int seek(int fileHandle, int offset, int whence);
    virtual int tell(int fileHandle);
    virtual bool handlesPrefix(const char *filename, int prefixSize);
    static void setDevicePrefix(const char *prefix);
private:
    void setHandlePath(int fileHandle, igStringRef name);
public:
    int sendReadRequest(int fileHandle, void *mem, int numBytes, igIOCallbackFunction *function, int kind, int token, int *done);
    static void rpcCompletionHandler(MediaRpcCompletion *completion);
    static bool _prefixIsCdrom;
    static const char *_devicePrefix;
    static igPsx2Media *_media;
};
}
}

#endif
