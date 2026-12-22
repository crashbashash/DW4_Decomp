bool g_igMediaFile_openNoticeIgnored;

namespace Gap {
namespace Core {
/* A relative name is tried under each entry of the search path list until a medium opens it. A text file is read whole
 * into the buffer. */
igResult igMediaFile::open(OpenMode mode)
{
    char path[512];

    if (_isOpen == 1) {
        return g_resultFailure;
    }
    _openMode = mode;
    switch (_openMode) {
    case kRead: case kWrite: case kAppend: case kReadWrite: case kDefaultOpenMode:
        _isBinary = 0;
        break;
    case kReadBinary: case kWriteBinary: case kAppendBinary: case kReadWriteBinary:
        _isBinary = 1;
        break;
    }
    switch (_openMode) {
    case kWrite: case kWriteBinary: _write = 1; _read = 0; break;
    case kAppend: case kAppendBinary: _write = 1; _read = 0; break;
    case kReadWrite: case kReadWriteBinary: _write = 1; _read = 1; break;
    case kRead: case kReadBinary: case kDefaultOpenMode: _write = 0; _read = 1; break;
    }
    _bufSize = 0;
    char *cursor = path;
    _bufPos = 0;
    unsigned int remaining = sizeof(path);
    if (cursor != 0) {
        do {
            *cursor = 0;
            remaining--;
            cursor++;
        } while (remaining != 0);
    }
    bool absolute = igFile::isAbsolutePath(_fileName.p);
    const char *searchPaths = igFile::getSearchPath();
    igResult status = g_resultFailure;
    while (searchPaths != 0) {
        if (absolute) {
            path[0] = 0;
            searchPaths = 0;
        } else if (!igFile::getNextPath(&searchPaths, path, sizeof(path))) {
            continue;
        }
        strcat(path, _fileName.p);
        igMedia *previous = _media;
        _media = igMedia::findMedia(path);
        if (_media == 0) break;
        if (_media != previous) {
            if (previous != 0) {
                previous->deleteFile(_fileHandle);
            }
            _fileHandle = _media->createFile();
        }
        status = _media->open(_fileHandle, path, _openMode);
        if (status == g_resultSuccess) break;
    }
    if (status == g_resultFailure) {
        if (!g_igMediaFile_openNoticeIgnored) {
            int answer = igReportDetail("Could not open file \"%s\".", _fileName.p);
            if (answer != 1 && answer == 2) {
                g_igMediaFile_openNoticeIgnored = 1;
            }
        }
        if (_media != 0) {
            _media->deleteFile(_fileHandle);
            _media = 0;
        }
        return g_resultFailure;
    }
    _media->seek(_fileHandle, 0, 2);
    _fileSize = _media->tell(_fileHandle);
    _media->seek(_fileHandle, 0, 0);
    if (!_isBinary) {
        fit(_fileSize);
        if (_fileSize > 0) {
            int bytesRead = _media->read(_fileHandle, _fBuf, _fileSize);
            if (bytesRead != _fileSize) {
                _fileSize = bytesRead;
                fit(bytesRead);
            }
        }
    }
    if (_openMode == kAppend) {
        _bufPos = _fileSize;
    } else {
        _bufPos = 0;
    }
    _isOpen = 1;
    return g_resultSuccess;
}

void igMediaFile::close()
{
    if (_isOpen) {
        fflush();
        _media->close(_fileHandle);
        _media->deleteFile(_fileHandle);
        _media = 0;
        _fileHandle = -1;
        free(_fBuf);
        _fBuf = 0;
        _bufSize = 0;
        _bufPos = 0;
        _isOpen = 0;
    }
}

igFile *igMediaFile::fopen(const char *path, const char *mode)
{
    igResult result;
    setFileName(path);
    if (strcmp(mode, "r") == 0) {
        result = open(kRead);
    } else if (strcmp(mode, "rb") == 0) {
        result = open(kReadBinary);
    } else if (strcmp(mode, "w") == 0) {
        result = open(kWrite);
    } else if (strcmp(mode, "wb") == 0) {
        result = open(kWriteBinary);
    } else if (strcmp(mode, "r+") == 0 || strcmp(mode, "w+") == 0) {
        result = open(kReadWrite);
    } else if (strcmp(mode, "r+b") == 0 || strcmp(mode, "w+b") == 0) {
        result = open(kReadWriteBinary);
    } else if (strcmp(mode, "a") == 0 || strcmp(mode, "a+") == 0) {
        result = open(kAppend);
    } else if (strcmp(mode, "ab") == 0 || strcmp(mode, "a+b") == 0) {
        result = open(kAppendBinary);
    } else {
        return 0;
    }
    return result == g_resultFailure ? 0 : this;
}

void igMediaFile::fclose()
{
    close();
}

void igMediaFile::fit(int newSize)
{
    if (_bufSize < newSize) {
        int capacity = newSize * 2;
        if (newSize > 0x100000) {
            capacity = newSize + 0x100000;
        }
        unsigned char *buffer = _fBuf;
        if (buffer != 0) {
            buffer = (unsigned char *)realloc(buffer, capacity);
        } else {
            buffer = (unsigned char *)malloc(capacity);
        }
        _fBuf = buffer;
        _bufSize = capacity;
    }
    _fileSize = newSize;
}

int igMediaFile::fread(void *ptr, int size, int nElts)
{
    if (!_isOpen) {
        return -1;
    }
    int bytes = size * nElts;
    if (_isBinary == 1) {
        int bytesRead = _media->read(_fileHandle, ptr, (unsigned)nElts * size);
        int elementsRead = bytesRead / size;
        int wholeBytes = elementsRead * size;
        if (bytesRead != wholeBytes) {
            _media->seek(_fileHandle, wholeBytes - bytesRead, 1);
        }
        return elementsRead;
    }
    int elementCount = nElts;
    if (_fileSize < _bufPos + bytes) {
        elementCount = (_fileSize - _bufPos) / size;
        bytes = elementCount * size;
    }
    memcpy(ptr, _fBuf + _bufPos, bytes);
    _bufPos += bytes;
    return elementCount;
}

/* A bug of the original: it goes on after each case, so the callback runs again for a file that is not open, and a binary
 * file is read a second time. */
void igMediaFile::freadAsynchronous(void *ptr, int sizeInBytes, igIOCallbackFunction *callback, int token)
{
    if (!_isOpen) {
        callback(token, -1);
    }
    if (_isBinary == 1) {
        _media->readAsynchronous(_fileHandle, ptr, sizeInBytes, callback, token);
    }
    callback(token, fread(ptr, 1, sizeInBytes));
}

int igMediaFile::fwrite(const void *ptr, int size, int nElts)
{
    if (!_isOpen) {
        return -1;
    }
    if (size == 0) {
        return 0;
    }
    if (_isBinary == 1) {
        if (_openMode == kAppendBinary) {
            _media->seek(_fileHandle, 0, 2);
        }
        return _media->write(_fileHandle, ptr, nElts * size) / size;
    }
    int bytes = size * nElts;
    if (_openMode == kAppend) {
        _bufPos = _fileSize;
    }
    fit(_bufPos + bytes);
    memcpy(_fBuf + _bufPos, ptr, bytes);
    _bufPos += bytes;
    return bytes / size;
}

int igMediaFile::fflush()
{
    if (_isBinary) {
        return 0;
    }
    if (_write) {
        _media->seek(_fileHandle, 0, 0);
        _media->write(_fileHandle, _fBuf, _fileSize);
    }
    return 0;
}
}
}

static inline int isSpace(int character) { return _ctype_[character + 1] & _S; }

namespace Gap {
namespace Core {
int igMediaFile::fscanf(const char *format, ...) {
    if (_isBinary) {
        return -1;
    }
    va_list args;
    va_start(args, format);
    if (format == 0) {
        return 0;
    }
    int length = strlen(format);
    int i = 0;
    int count = 0;
    while (i < length) {
        char piece[512];
        int state = 0;
        int used = 0;
        while (!state) {
            if (i == length) {
                state = 1;
                continue;
            }
            if (format[i] != '%') {
                piece[used++] = format[i];
                i++;
            } else if (format[i] == '%' && format[i + 1] == '%') {
                piece[used] = format[i];
                piece[used + 1] = format[i + 1];
                i += 2;
                used += 2;
            } else if (format[i] == '%') {
                int space;
                int conversion;
                piece[used++] = format[i];
                i++;
                /* matching construct: the letters c to g and n to p tested as ranges; one test per letter changes most of the function */
                while (!(space = isSpace(conversion = format[i])) && conversion != 'u' && conversion != 'x' && conversion != 'i' && conversion != 's' &&
                       conversion != 'S' && (unsigned)(conversion - 'c') > 4 && conversion != 'C' && conversion != ']' && (unsigned)(conversion - 'n') > 2 &&
                       i != length) {
                    piece[used++] = conversion;
                    i++;
                }
                if (!space) {
                    piece[used++] = conversion;
                    i++;
                }
                state = 2;
            }
        }
        piece[used] = 0;
        strcat(piece, "%n");
        if (state == 1) {
            int consumed = 0;
            sscanf((const char *)_fBuf + _bufPos, piece, &consumed);
            _bufPos += consumed;
        } else {
            void *target = va_arg(args, void *);
            int consumed = 0;
            int matched = sscanf((const char *)_fBuf + _bufPos, piece, target, &consumed);
            if (matched == -1) {
                break;
            }
            count += matched;
            _bufPos += consumed;
        }
    }
    return count;
}

int igMediaFile::fprintf(char const *fmt, ...) {
    char text[16384];
    if (_isBinary) {
        return -1;
    }
    va_list args;
    va_start(args, fmt);
    int length = vsprintf(text, fmt, args);
    int end = _bufPos + length;
    if (end >= _fileSize) {
        fit(end);
    }
    memcpy(_fBuf + _bufPos, text, length);
    _bufPos += length;
    return length;
}

int igMediaFile::fgetc()
{
    if (_isBinary) {
        int character;
        unsigned int handle = _fileHandle;
        igMedia *media = _media;
        if (media->read(handle, &character, 1) != 0) {
            return character;
        }
        return -1;
    }
    int position = _bufPos;
    if (position >= _fileSize) {
        return -1;
    }
    _bufPos = position + 1;
    return _fBuf[_bufPos - 1];
}

int igMediaFile::ungetc(int c)
{
    if (_isBinary) return -1;
    int position = _bufPos;
    if (position == 0) return -1;
    _bufPos = position - 1;
    if ((c & 0xff) != _fBuf[_bufPos]) c = -1;
    return c;
}

int igMediaFile::fputc(int c)
{
    if (_isBinary) {
        return -1;
    }
    int end = _bufPos + 1;
    if (end >= _fileSize) {
        fit(end);
    }
    _fBuf[_bufPos] = c;
    _bufPos++;
    return (unsigned char)c;
}

char *igMediaFile::fgets(char *s, int n)
{
    if (s == 0) return 0;
    if (_isBinary) return 0;
    if (_bufPos >= _fileSize) return 0;
    int i = 0;
    n--;
    if (n + _bufPos >= _fileSize) n = _fileSize - _bufPos;
    while (i < n) {
        unsigned char character = _fBuf[_bufPos];
        s[i++] = character;
        _bufPos++;
        if (character == '\n') break;
    }
    s[i] = 0;
    return s;
}

int igMediaFile::fputs(const char *s)
{
    if (s == 0) {
        return -1;
    }
    if (_isBinary) {
        return -1;
    }
    int length = strlen(s);
    int end = _bufPos + length;
    if (end >= _fileSize) {
        fit(end);
    }
    memcpy(_fBuf + _bufPos, s, length);
    _bufPos += length;
    return length;
}

int igMediaFile::fseek(int offset, int whence)
{
    if (_isBinary) {
        int base = ftell();
        if (_media->seek(_fileHandle, offset, whence) != 0) {
            return 0;
        }
        int cur = ftell();
        switch (whence) {
        case 0:
            return -(cur != offset);
        case 1:
            return -(offset != cur - base);
        case 2:
            return 0;
        default:
            return -1;
        }
    } else {
        switch (whence) {
        case 0:
            _bufPos = offset;
            break;
        case 1:
            _bufPos = _bufPos + offset;
            break;
        case 2:
            _bufPos = _fileSize + offset;
            break;
        default:
            return -1;
        }
        if (_bufPos > _fileSize) {
            _bufPos = _fileSize;
        } else if (_bufPos < 0) {
            _bufPos = 0;
        }
        return 0;
    }
}

int igMediaFile::ftell()
{
    if (_isBinary) {
        unsigned int handle = _fileHandle;
        igMedia *media = _media;
        return media->tell(handle);
    }
    return _bufPos;
}
}
}
