extern "C" {
#include "dw4/support/eekernel.h"
#include "dw4/sony/sif.h"
}
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sifdev.h"

namespace Gap {
namespace Core {

igPsx2Media *igPsx2Media::_media;

/* The file server on the IOP (igFileIO.irx), and the SIF command it sends back while a read runs. */
enum { kFileServerId = 0x12114, kFileSifCompletion = 4 };

/* What a command and an answer take, a read's command being longer, and the buffers: for commands and paths, for the two
 * ends of a read, and for what a write copies at a time. */
enum { kCommandSize = 16, kReadCommandSize = 32, kReplySize = 16 };
enum { kCommandBufferSize = 144, kHeadAndTailBufferSize = 128, kWriteBufferSize = 0x8000 };

enum { kCacheLineSize = 64 };

/* Runs in an interrupt: puts the ends of a read into the caller's buffer, or reports a finished one. */
void igPsx2Media::rpcCompletionHandler(MediaRpcCompletion *completion)
{
    int headSize;
    int tailSize;
    char *head;
    char *tail;
    int gap;
    int kind = completion->kind;
    MediaRpcCompletion *finished;
    void (*callback)(int, int);
    int token;
    switch (kind) {
    case kCompletionEnds:
        headSize = completion->data.ends.headSize;
        tailSize = completion->data.ends.tailSize;
        head = completion->data.ends.head;
        tail = completion->data.ends.tail;
        memcpy(head, _media->_headAndTailBuffer, headSize);
        gap = (4 - (int)head) & 3;
        if (gap != 0) {
            memmove(head + headSize, head + headSize + gap, tail - (head + headSize));
        }
        memcpy(tail, _media->_headAndTailBuffer + headSize, tailSize);
        iSyncDCache(_media->_headAndTailBuffer, _media->_headAndTailBuffer + kHeadAndTailBufferSize);
        break;
    case kCompletionFinished:
        callback = completion->data.finished.callback;
        /* matching construct: `completion` itself is read from one register throughout; retail copies it here (47 words) */
        finished = (MediaRpcCompletion *)completion;
        token = finished->data.finished.token;
        if (callback == 0) {
            *finished->data.finished.done = finished->data.finished.result;
            iWakeupThread(token);
        } else {
            callback(token, finished->data.finished.result);
        }
        break;
    }
}

/* The server writes the ends of a read past the cache, so their buffer has cache lines of its own, written back first. */
void igPsx2Media::userAllocateFields(bool allocatePersistentFields)
{
    igMedia::userAllocateFields(allocatePersistentFields);
    _headAndTailBuffer = (char *)mallocAligned(kHeadAndTailBufferSize, kCacheLineSize);
    _commandBuffer = (MediaIoRequest *)mallocAligned(kCommandBufferSize, 16);
    char *buffer = _headAndTailBuffer;
    SyncDCache(buffer, buffer + kHeadAndTailBufferSize);
    _handlePool = new MediaHandlePool(8); /* it grows when more files are open */
}

void igPsx2Media::userDeallocateFields()
{
    delete _handlePool;
    _handlePool = 0;
    _media = 0;
    igMedia::userDeallocateFields();
}

void igPsx2Media::userInstantiate(bool fromPersistentObject)
{
    igMedia::userInstantiate(fromPersistentObject);
    setDefaultMedia(this);
}

bool igPsx2Media::_prefixIsCdrom;
const char *igPsx2Media::_devicePrefix;

/* Loads the sound and file IOP modules, connects to the file server and picks the host or cdrom device. */
void igPsx2Media::userResetFields(bool resetPersistent)
{
    igMedia::userResetFields(resetPersistent);
    if (igPsx2_LoadIopModule("libsd.irx", kIopModuleSony, 0, 0) != g_resultSuccess) {
        return;
    }
    if (igPsx2_LoadIopModule("igFileIO.irx", kIopModuleIntrinsic, 0, 0) != g_resultSuccess) {
        return;
    }
    _initialized = true;
    _connection->bind(kFileServerId);
    _connection->callWithData(kMediaSetHeadAndTailBuffer, (int)_headAndTailBuffer, 0, false);
    DIntr();
    sceSifAddCmdHandler(kFileSifCompletion, (sceSifCmdHandler)rpcCompletionHandler, 0);
    EIntr();
    _media = this;
    _sema->activate();
    if (g_igPsx2_useCdrom == 0) {
        _prefixIsCdrom = false;
        if (_devicePrefix == 0) {
            _devicePrefix = "host0:";
        }
    } else {
        _prefixIsCdrom = true;
        _devicePrefix = "cdrom0:";
    }
}

void igPsx2Media::setDevicePrefix(const char *prefix)
{
    if (strncasecmp(prefix, "cdrom", 5) == 0) {
        _prefixIsCdrom = true;
    } else {
        _prefixIsCdrom = false;
    }
    _devicePrefix = prefix;
}

int igPsx2Media::createFile()
{
    _sema->obtainResource(true);
    int fileHandle = _handlePool->getFreeElement();
    _sema->releaseResource();
    return fileHandle;
}

void igPsx2Media::deleteFile(int fileHandle)
{
    _sema->obtainResource(true);
    _handlePool->freeElement(fileHandle);
    _sema->releaseResource();
}
}
}

/* The prefixes setHandlePath leaves as they are, the disc's first. */
enum { DISC_DEVICE_NAMES = 2, DEVICE_NAMES = 5 };
static const char *deviceNames[DEVICE_NAMES] = { "cdrom", "cdrom0", "host", "host0", "atfile" };

static inline void appendPath(const char *text, igStringObj *buffer) {
    int length = buffer->_length;
    buffer->insertBefore((char *)text, length, strlen(text));
}

/* The disc's form of a path from its seventh character on, the colon of "cdrom0:": in capitals, with backslashes. */
static inline void toDiscPath(igStringObjRef &path, int end) {
    for (int i = 6; i < end; i++) {
        char *character = path->_buffer + i;
        if (*character == '/') {
            *character = '\\';
        } else {
            *character = _toupper(*character);
        }
    }
}

namespace Gap {
namespace Core {

/* Names a handle with the path the server opens: a path without a known device gets the default one, and a disc's is
 * in capitals with backslashes and a version number.
 * A bug of the original: when the disc's device is put before a path, the path's last character keeps its form, and the
 * last two do when a backslash is put between them. */
void igPsx2Media::setHandlePath(int fileHandle, igStringRef name)
{
    bool usePrefix = true;
    bool isDisc = _prefixIsCdrom;
    char *colon = strchr(name.p, ':');
    const char *text;
    int prefix;
    if (colon != 0) {
        prefix = colon - name.p;
        for (int i = 0; i < DEVICE_NAMES; i++) {
            const char **device = &deviceNames[i];
            if (prefix == strlen(*device) && strncasecmp(name.p, *device, prefix) == 0) {
                if (i < DISC_DEVICE_NAMES) {
                    isDisc = true;
                } else {
                    isDisc = false;
                }
                usePrefix = false;
                break;
            }
        }
    }
    if (usePrefix) {
        if (isDisc) {
            _conversionString->set(_devicePrefix);
            if (*name.p != '\\' && *name.p != '/') {
                appendPath("\\", _conversionString.p);
            }
            appendPath(name.p, _conversionString.p);
            int end = strlen(name.p) + 6; /* "cdrom0:" alone has 7 */
            toDiscPath(_conversionString, end);
            appendPath(";1", _conversionString.p);
        } else {
            _conversionString->set(_devicePrefix);
            appendPath(name.p, _conversionString.p);
        }
        text = _conversionString->getBuffer();
    } else if (isDisc && strchr(name.p, ';') == 0) {
        _conversionString->set(name.p);
        int stop = strlen(name.p);
        toDiscPath(_conversionString, stop);
        appendPath(";1", _conversionString.p);
        text = _conversionString->getBuffer();
    } else {
        text = name.p;
    }
    _handlePool->getElement(fileHandle)->name = text;
    _conversionString->removeAll();
}

/* Names the handle, sends the server the open command with the mode's sceOpen flags and keeps the descriptor. The command
 * is the flags and the path with its end, rounded up to 16 bytes; the answer goes into the same buffer. */
igResult igPsx2Media::open(int fileHandle, igStringRef name, igFile::OpenMode openMode)
{
    int descriptor;
    _sema->obtainResource(true);
    MediaHandle *handle = _handlePool->getElement(fileHandle);
    setHandlePath(fileHandle, name);
    handle->mode = openMode;
    const char *path = handle->name;
    int length = strlen(path) + ((int)sizeof(int) + 1); /* the flags and the end */
    int commandSize = (length + 15) & ~15;
    MediaOpenRequest *request = (MediaOpenRequest *)&_commandBuffer->kind;
    int flags = SCE_RDONLY;
    switch (handle->mode) {
    case igFile::kRead:
    case igFile::kReadBinary:
    case igFile::kDefaultOpenMode:
        break;
    case igFile::kWrite:
    case igFile::kWriteBinary:
        flags = SCE_TRUNC | SCE_CREAT | SCE_WRONLY;
        break;
    case igFile::kAppend:
    case igFile::kAppendBinary:
        flags = SCE_CREAT | SCE_APPEND | SCE_WRONLY;
        break;
    case igFile::kReadWrite:
    case igFile::kReadWriteBinary:
        flags = SCE_CREAT | SCE_RDWR;
        break;
    }
    request->flags = flags;
    strcpy(request->path, path);
    int *reply = (int *)_commandBuffer;
    _connection->call(kMediaOpen, request, commandSize, reply, kReplySize, true);
    descriptor = *reply;
    handle->descriptor = descriptor;
    _sema->releaseResource();
    return descriptor < 0 ? g_resultFailure : g_resultSuccess;
}

void igPsx2Media::close(int fileHandle)
{
    int reply;
    _sema->obtainResource(true);
    _connection->callWithData(kMediaClose, _handlePool->getElement(fileHandle)->descriptor, &reply, true);
    _sema->releaseResource();
}

/* The server reads the EE's memory in 64-byte lines: a buffer off that alignment is copied through the write buffer.
 * The bytes written, or the server's negative error. */
int igPsx2Media::write(int fileHandle, const void *mem, int numBytes)
{
    const char *data = (const char *)mem;
    _sema->obtainResource(true);
    MediaIoRequest *request = _commandBuffer;
    int *reply = &request->kind;
    if ((int)data & 63) {
        if (_writeBuffer == 0) {
            _writeBuffer = (char *)mallocAligned(kWriteBufferSize, 64);
        }
        int left = numBytes;
        while (left != 0) {
            int chunk = kWriteBufferSize;
            if (left <= kWriteBufferSize) {
                chunk = left;
            }
            memcpy(_writeBuffer, data, chunk);
            request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
            request->buffer = (int)_writeBuffer;
            request->size = chunk;
            request->reserved = 0;
            SyncDCache(_writeBuffer, _writeBuffer + chunk);
            _connection->call(kMediaWrite, request, kCommandSize, reply, kReplySize, true);
            int written = *reply;
            if (written != chunk) {
                if (written < 0) {
                    _sema->releaseResource();
                    return *reply;
                }
                _sema->releaseResource();
                return *reply + (numBytes - left);
            }
            left -= chunk;
            data += chunk;
        }
        _sema->releaseResource();
        return numBytes;
    }
    request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
    request->buffer = (int)data;
    request->size = numBytes;
    request->reserved = 0;
    SyncDCache((void *)data, (void *)(data + numBytes));
    _connection->call(kMediaWrite, request, kCommandSize, reply, kReplySize, true);
    int result = *reply;
    _sema->releaseResource();
    return result;
}

/* The server answers at once; the completion handler gets the data's ends and the result later. */
int igPsx2Media::sendReadRequest(int fileHandle, void *mem, int numBytes, igIOCallbackFunction *function, int kind, int token, int *done)
{
    MediaIoRequest *request = _commandBuffer;
    int *reply = &request->reply;
    request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
    request->buffer = (int)mem;
    request->size = numBytes;
    request->reserved = 0;
    request->kind = kind;
    request->callback = (int)function;
    request->token = token;
    request->done = (int)done;
    SyncDCache(mem, (char *)mem + numBytes);
    char *ends = _headAndTailBuffer;
    SyncDCache(ends, ends + kHeadAndTailBufferSize);
    _connection->call(kMediaRead, request, kReadCommandSize, reply, kReplySize, true);
    return *reply;
}

/* Sleeps until the completion handler wakes this thread. */
int igPsx2Media::read(int fileHandle, void *mem, int numBytes)
{
    _sema->obtainResource(true);
    int done = 0;
    sendReadRequest(fileHandle, mem, numBytes, 0, kCompletionEnds | kCompletionFinished, GetThreadId(), &done);
    _sema->releaseResource();
    SleepThread();
    return done;
}

void igPsx2Media::readAsynchronous(int fileHandle, void *mem, int numBytes, igIOCallbackFunction *function, int token)
{
    _sema->obtainResource(true);
    sendReadRequest(fileHandle, mem, numBytes, function, kCompletionEnds | kCompletionFinished, token, 0);
    _sema->releaseResource();
}

/* 0, or -1 when the server refuses the position. */
int igPsx2Media::seek(int fileHandle, int offset, int whence)
{
    _sema->obtainResource(true);
    MediaIoRequest *request = _commandBuffer;
    int *reply = &request->kind;
    request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
    request->buffer = offset;
    request->size = whence;
    _connection->call(kMediaSeek, request, kCommandSize, reply, kReplySize, true);
    int position = *reply;
    _sema->releaseResource();
    return -(position < 0);
}

int igPsx2Media::tell(int fileHandle)
{
    _sema->obtainResource(true);
    MediaIoRequest *request = _commandBuffer;
    int *reply = &request->kind;
    request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
    request->buffer = 0;
    request->size = SCE_SEEK_CUR;
    _connection->call(kMediaSeek, request, kCommandSize, reply, kReplySize, true);
    int position = *reply;
    _sema->releaseResource();
    return position;
}

bool igPsx2Media::handlesPrefix(const char *filename, int prefixSize)
{
    return true;
}
}
}
