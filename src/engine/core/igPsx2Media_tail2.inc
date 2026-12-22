namespace Gap {
namespace Core {

igPsx2Media *igPsx2Media::_media;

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
    case 1:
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
        iSyncDCache(_media->_headAndTailBuffer, _media->_headAndTailBuffer + 0x80);
        break;
    case 2:
        callback = completion->data.finished.callback;
        finished = (MediaRpcCompletion *)(int)completion;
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

void igPsx2Media::constructFields(int flag)
{
    igMedia::constructFields(flag);
    _headAndTailBuffer = (char *)mallocAligned(0x80, 0x40);
    _commandBuffer = (MediaIoRequest *)mallocAligned(0x90, 0x10);
    char *buffer = _headAndTailBuffer;
    SyncDCache(buffer, buffer + 0x80);
    _handlePool = new MediaHandlePool(8);
}

void igPsx2Media::destructFields()
{
    delete _handlePool;
    _handlePool = 0;
    _media = 0;
    igMedia::destructFields();
}

void igPsx2Media::userConstruct(int flag)
{
    igMedia::userConstruct(flag);
    setDefaultMedia(this);
}

bool igPsx2Media::_prefixIsCdrom;
const char *igPsx2Media::_devicePrefix;

/* Loads the sound and igFileIO IOP modules, binds the file RPC server, hooks the SIF completion
 * handler and picks the host or cdrom device prefix. */
/* Loads the sound and file IOP modules, connects to the file server and picks the host or cdrom device. */
void igPsx2Media::resetFields(int flag)
{
    igMedia::resetFields(flag);
    if (igPsx2_LoadIopModule("libsd.irx", 1, 0, 0) != g_resultSuccess) {
        return;
    }
    if (igPsx2_LoadIopModule("igFileIO.irx", 2, 0, 0) != g_resultSuccess) {
        return;
    }
    _initialized = true;
    _connection->bind(0x12114);
    _connection->callWithData(kMediaSetHeadAndTailBuffer, (int)_headAndTailBuffer, 0, false);
    DIntr();
    sceSifAddCmdHandler(4, (sceSifCmdHandler)rpcCompletionHandler, 0);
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

static inline void appendPath(const char *text, igStringObj *buffer) {
    int length = buffer->_length;
    igStringObj_Insert(buffer, (char *)text, (unsigned int)length, (unsigned int)(strlen(text)));
}

namespace Gap {
namespace Core {

/* Names a handle with the path the server opens: a path without a known device gets the default one, and a disc's is
 * in capitals with backslashes and a version number. */
void igPsx2Media::setHandlePath(int fileHandle, igStringRef name)
{
    bool usePrefix = true;
    bool isDisc = _prefixIsCdrom;
    char *colon = strchr(name.p, ':');
    const char *text;
    int prefix;
    int end;
    int i;
    int stop;
    char *p;
    int j;
    if (colon != 0) {
        prefix = colon - name.p;
        for (i = 0; i < 5; i++) {
            char **device = &g_igPsx2Media_deviceNames[i];
            if (prefix == strlen(*device) && strncasecmp(name.p, *device, prefix) == 0) {
                if (i < 2) {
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
            igStringObj_Set(_conversionString, _devicePrefix);
            if (*name.p != '\\' && *name.p != '/') {
                appendPath("\\", _conversionString.p);
            }
            appendPath(name.p, _conversionString.p);
            end = strlen(name.p) + 6;
            for (i = 6; i < end; i++) {
                p = (char *)_conversionString->_buffer + i;
                if (*p == '/') {
                    *p = '\\';
                } else {
                    *p = _toupper(*p);
                }
            }
            appendPath(";1", _conversionString.p);
        } else {
            igStringObj_Set(_conversionString, _devicePrefix);
            appendPath(name.p, _conversionString.p);
        }
        text = igStringObj_Text(_conversionString);
    } else if (isDisc && strchr(name.p, ';') == 0) {
        igStringObj_Set(_conversionString, name.p);
        stop = strlen(name.p);
        for (j = 6; j < stop; j++) {
            p = (char *)_conversionString->_buffer + j;
            if (*p == '/') {
                *p = '\\';
            } else {
                *p = _toupper(*p);
            }
        }
        appendPath(";1", _conversionString.p);
        text = igStringObj_Text(_conversionString);
    } else {
        text = name.p;
    }
    _handlePool->getElement(fileHandle)->name = text;
    igStringObj_Clear(_conversionString);
}

/* Opens handle `slot` of the media on the IOP: names it, sends the open command with the mode's
 * sceOpen flags, and keeps the returned descriptor. */
igResult igPsx2Media::open(int fileHandle, igStringRef name, igFile::OpenMode openMode)
{
    MediaOpenRequest *request;
    int flags;
    MediaHandle *handle;
    int commandSize;
    int descriptor;
    int length;
    _sema->obtainResource(true);
    handle = _handlePool->getElement(fileHandle);
    setHandlePath(fileHandle, name);
    handle->mode = openMode;
    const char *path = handle->name;
    length = strlen(path) + 5;
    commandSize = (length + 15) & -16;
    request = (MediaOpenRequest *)&_commandBuffer->kind;
    flags = SCE_RDONLY;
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
    {
        int *reply = (int *)_commandBuffer;
        _connection->call(kMediaOpen, request, commandSize, reply, 16, true);
        descriptor = *reply;
        handle->descriptor = descriptor;
    }
    _sema->releaseResource();
    return descriptor < 0 ? g_resultFailure : g_resultSuccess;
}

/* Closes the IOP descriptor of handle `slot`. */
void igPsx2Media::close(int fileHandle)
{
    int reply;
    _sema->obtainResource(true);
    _connection->callWithData(kMediaClose, _handlePool->getElement(fileHandle)->descriptor, &reply, true);
    _sema->releaseResource();
}

/* Writes `size` bytes from `data` to handle `slot`. A buffer that is not 64-byte aligned is staged
 * through the 0x8000-byte write buffer chunk by chunk; returns the bytes written or the IOP's
 * negative error. */
/* The server reads the EE's memory in 64-byte lines: a buffer off that alignment is copied through the write buffer.
 * The bytes written, or the server's negative error. */
int igPsx2Media::write(int fileHandle, const void *mem, int numBytes)
{
    const char *data = (const char *)mem;
    int written;
    MediaIoRequest *request;
    int *reply;
    int result;
    int left;
    int chunk;
    _sema->obtainResource(true);
    request = _commandBuffer;
    reply = &request->kind;
    if ((int)data & 0x3F) {
        if (_writeBuffer == 0) {
            _writeBuffer = (char *)mallocAligned(0x8000, 0x40);
        }
        left = numBytes;
        while (left != 0) {
            chunk = 0x8000;
            if (left < 0x8001) {
                chunk = left;
            }
            memcpy(_writeBuffer, data, chunk);
            request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
            request->buffer = (int)_writeBuffer;
            request->size = chunk;
            request->reserved = 0;
            SyncDCache(_writeBuffer, _writeBuffer + chunk);
            _connection->call(kMediaWrite, request, 0x10, reply, 0x10, true);
            written = *reply;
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
    _connection->call(kMediaWrite, request, 0x10, reply, 0x10, true);
    result = *reply;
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
    SyncDCache(ends, ends + 0x80);
    _connection->call(kMediaRead, request, 0x20, reply, 0x10, true);
    return *reply;
}

/* Reads `size` bytes of handle `slot` into `buffer`, sleeping until the completion handler wakes
 * this thread; returns the byte count the IOP reported. */
/* Sleeps until the completion handler wakes this thread. */
int igPsx2Media::read(int fileHandle, void *mem, int numBytes)
{
    _sema->obtainResource(true);
    int done = 0;
    sendReadRequest(fileHandle, mem, numBytes, 0, 3, GetThreadId(), &done);
    _sema->releaseResource();
    SleepThread();
    return done;
}

void igPsx2Media::readAsynchronous(int fileHandle, void *mem, int numBytes, igIOCallbackFunction *function, int token)
{
    _sema->obtainResource(true);
    sendReadRequest(fileHandle, mem, numBytes, function, 3, token, 0);
    _sema->releaseResource();
}

/* Moves handle `slot`'s file position (lseek `whence`); returns 0 or -1. */
int igPsx2Media::seek(int fileHandle, int offset, int whence)
{
    MediaIoRequest *request;
    int *reply;
    int position;
    _sema->obtainResource(true);
    request = _commandBuffer;
    reply = &request->kind;
    request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
    request->buffer = offset;
    request->size = whence;
    _connection->call(kMediaSeek, request, 0x10, reply, 0x10, true);
    position = *reply;
    _sema->releaseResource();
    return -(position < 0);
}

/* Returns handle `slot`'s file position (an lseek of 0 from the current position). */
int igPsx2Media::tell(int fileHandle)
{
    MediaIoRequest *request;
    int *reply;
    int position;
    _sema->obtainResource(true);
    request = _commandBuffer;
    reply = &request->kind;
    request->descriptor = _handlePool->getElement(fileHandle)->descriptor;
    request->buffer = 0;
    request->size = 1; /* from the current position */
    _connection->call(kMediaSeek, request, 0x10, reply, 0x10, true);
    position = *reply;
    _sema->releaseResource();
    return position;
}

bool igPsx2Media::handlesPrefix(const char *filename, int prefixSize)
{
    return true;
}
}
}

