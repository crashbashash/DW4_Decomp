#include "dw4/sony/sifdev.h"

namespace Gap {
namespace Core {

/* How many places a name is looked for in, and how often more the disc is asked for each. */
enum { kMostPathsTried = 256, kDiscRetries = 10 };

/* A relative name is tried under each entry of the search path list in turn. On the disc a name that does not open is
 * tried ten times more. A text file is read whole into the buffer. */
igResult igPsx2File::open(OpenMode mode)
{
    char path[kLongestPath];
    int flags;
    bool more;
    char *devicePath;
    int handle;

    flags = 0;
    if (mode == kDefaultOpenMode) {
        mode = _openMode;
    }
    if (_isOpen == true && _openMode == mode) {
        return g_resultSuccess;
    }
    switch (mode) {
    case kRead: case kWrite: case kAppend: case kReadWrite: case kDefaultOpenMode:
        _isBinary = false;
        break;
    case kReadBinary: case kWriteBinary: case kAppendBinary: case kReadWriteBinary:
        _isBinary = true;
        break;
    }
    switch (mode) {
    case kWrite: case kWriteBinary: flags = SCE_TRUNC | SCE_CREAT | SCE_WRONLY; break;
    case kAppend: case kAppendBinary: flags = SCE_CREAT | SCE_APPEND; break;
    case kReadWrite: case kReadWriteBinary: flags = SCE_CREAT | SCE_RDWR; break;
    case kRead: case kReadBinary: case kDefaultOpenMode: flags = SCE_RDONLY; break;
    }
    _bufSize = 0;
    /* matching construct: the path is cleared byte by byte */
    char *cursor = path;
    _bufPos = 0;
    unsigned int remaining = sizeof(path);
    _isOpen = false;
    if (cursor != 0) {
        do {
            *cursor = 0;
            remaining -= 1;
            cursor += 1;
        } while (remaining != 0);
    }
    more = true;
    bool absolute = isAbsolutePath(_fileName.p);
    int hasDirectory = containsRelativePath(_fileName.p);
    const char *searchPaths = getSearchPath();
    for (int attempt = 0; more && attempt < kMostPathsTried; attempt++) {
        if (absolute) {
            path[0] = 0;
            more = false;
        } else if (hasDirectory != 0) {
            path[0] = 0;
            hasDirectory = 0;
        } else {
            more = getNextPath(&searchPaths, path, sizeof(path));
            if (!more) {
                continue;
            }
        }
        strcat(path, _fileName.p);
        devicePath = (char *)generateFilename(path);
        if (*devicePath == 'c') {
            int retries = kDiscRetries;
            while ((handle = sceOpen(devicePath, flags)) < 0 && retries != 0) {
                retries -= 1;
            }
        } else {
            handle = sceOpen(devicePath, flags, 0666); /* a file it makes may be read and written by all */
        }
        _fileHandle = handle;
        if (!(0 > handle)) {
            break;
        }
    }
    if (_fileHandle < 0) {
        return g_resultFailure;
    }
    if (mode == kAppendBinary) {
        sceLseek(_fileHandle, 0, SCE_SEEK_END);
    }
    if (_isBinary == false) {
        int size = sceLseek(_fileHandle, 0, SCE_SEEK_END);
        growBuffer(size);
        sceLseek(_fileHandle, 0, SCE_SEEK_SET);
        if (size > 0) {
            handle = sceRead(_fileHandle, _fBuf, size);
            if (handle != size) {
                growBuffer(handle);
            }
        }
        if (mode == kAppend) {
            _bufPos = size;
        } else {
            _bufPos = 0;
        }
    }
    _openMode = mode;
    _isOpen = true;
    return g_resultSuccess;
}

void igPsx2File::close()
{
    if (_fileHandle >= 0) {
        fflush();
        sceClose(_fileHandle);
        _fileHandle = -1;
        if (_fBuf != 0) {
            free(_fBuf);
        }
        _fBuf = 0;
        _bufSize = 0;
        _bufPos = 0;
        _isOpen = false;
    }
}

igFile *igPsx2File::fopen(const char *path, const char *mode)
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

void igPsx2File::fclose()
{
    close();
}

/* From this size on a buffer grows by this much, below it to twice the size. */
enum { kLargeFile = 0x100000 };

void igPsx2File::growBuffer(int size)
{
    int newSize;

    if (_bufSize < size) {
        if (size > kLargeFile) {
            newSize = size + kLargeFile;
        } else {
            newSize = size * 2;
        }
        if (_fBuf != 0) {
            _fBuf = (unsigned char *)realloc(_fBuf, newSize);
        } else {
            _fBuf = (unsigned char *)malloc(newSize);
        }
        _bufSize = newSize;
    }
    _fileSize = size;
}

int igPsx2File::fread(void *ptr, int size, int nElts)
{
    if (_fileHandle < 0) {
        return -1;
    }
    int start = ftell();
    if (_isBinary == true) {
        int bytesRead = sceRead(_fileHandle, ptr, nElts * size);
        nElts = bytesRead / size;
        int wholeBytes = nElts * size;
        if (bytesRead != wholeBytes) {
            sceLseek(_fileHandle, start + wholeBytes, SCE_SEEK_SET);
        }
        return nElts;
    }
    int position = _bufPos;
    int bytes = size * nElts;
    int fileSize = _fileSize;
    if (fileSize < position + bytes) {
        nElts = (fileSize - position) / size;
        bytes = nElts * size;
    }
    memcpy(ptr, _fBuf + position, bytes);
    _bufPos = _bufPos + bytes;
    return nElts;
}

int igPsx2File::fwrite(const void *ptr, int size, int nElts)
{
    if (_fileHandle < 0) {
        return -1;
    }
    if (size == 0) {
        return 0;
    }
    if (_isBinary == true) {
        if (_openMode == kAppendBinary) {
            sceLseek(_fileHandle, 0, SCE_SEEK_END);
        }
        return sceWrite(_fileHandle, ptr, nElts * size) / size;
    }
    int bytes = size * nElts;
    if (_openMode == kAppend) {
        _bufPos = _fileSize;
    }
    growBuffer(_bufPos + bytes);
    memcpy(_fBuf + _bufPos, ptr, bytes);
    _bufPos = _bufPos + bytes;
    return bytes / size;
}

int igPsx2File::fflush()
{
    if (_isBinary) {
        return 0;
    }
    sceLseek(_fileHandle, 0, SCE_SEEK_SET);
    sceWrite(_fileHandle, _fBuf, _fileSize);
    return 0;
}

int igPsx2File::fscanf(const char *format, ...)
{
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
            sscanf((const char *)(_fBuf + _bufPos), piece, &consumed);
            _bufPos += consumed;
        } else {
            void *target = va_arg(args, void *);
            int consumed = 0;
            int matched = sscanf((const char *)(_fBuf + _bufPos), piece, target, &consumed);
            if (matched == -1) {
                break;
            }
            count += matched;
            _bufPos += consumed;
        }
    }
    return count;
}

int igPsx2File::fprintf(const char *format, ...)
{
    char text[16384];

    if (_isBinary) {
        return -1;
    }
    va_list args;
    va_start(args, format);
    int length = vsprintf(text, format, args);
    int end = _bufPos + length;
    if (end >= _fileSize) {
        growBuffer(end);
    }
    memcpy(_fBuf + _bufPos, text, length);
    _bufPos = _bufPos + length;
    return length;
}

int igPsx2File::fgetc()
{
    if (_isBinary) {
        /* A bug of the original: one byte is read into an int, whose other bytes stay what they were */
        int character;
        sceRead(_fileHandle, &character, 1);
        return character;
    }
    int position = _bufPos;
    if (position >= _fileSize) {
        return -1;
    }
    _bufPos = position + 1;
    return _fBuf[_bufPos - 1];
}

int igPsx2File::ungetc(int c)
{
    int result = c;
    if (_isBinary) {
        return -1;
    }
    int pos = _bufPos;
    if (pos == 0) {
        return -1;
    }
    _bufPos = pos - 1;
    if ((result & 0xFF) != _fBuf[_bufPos]) {
        result = -1;
    }
    return result;
}

int igPsx2File::fputc(int c)
{
    if (_isBinary) {
        return -1;
    }
    int end = _bufPos + 1;
    if (end >= _fileSize) {
        growBuffer(end);
    }
    _fBuf[_bufPos] = c;
    _bufPos = _bufPos + 1;
    return (unsigned char)c;
}

char *igPsx2File::fgets(char *s, int n)
{
    if (s == 0) {
        return 0;
    }
    if (_isBinary) {
        return 0;
    }
    if (_bufPos >= _fileSize) {
        return 0;
    }
    int i = 0;
    n = n - 1;
    if (n + _bufPos >= _fileSize) {
        n = _fileSize - _bufPos;
    }
    while (i < n) {
        unsigned char character = _fBuf[_bufPos];
        s[i] = character;
        i++;
        _bufPos = _bufPos + 1;
        if (character == '\n') {
            break;
        }
    }
    s[i] = 0;
    return s;
}

int igPsx2File::fputs(const char *s)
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
        growBuffer(end);
    }
    memcpy(_fBuf + _bufPos, s, length);
    _bufPos = _bufPos + length;
    return length;
}

int igPsx2File::fseek(int offset, int whence)
{
    int position;

    if (_isBinary) {
        switch (whence) {
        case SCE_SEEK_SET:
            position = sceLseek(_fileHandle, offset, SCE_SEEK_SET);
            return -(position != offset);
        case SCE_SEEK_CUR:
            position = ftell();
            return -(offset != sceLseek(_fileHandle, offset, SCE_SEEK_CUR) - position);
        case SCE_SEEK_END:
            sceLseek(_fileHandle, offset, SCE_SEEK_END);
            return 0;
        default:
            return -1;
        }
    } else {
        switch (whence) {
        case SCE_SEEK_SET:
            _bufPos = offset;
            break;
        case SCE_SEEK_CUR:
            _bufPos = _bufPos + offset;
            break;
        case SCE_SEEK_END:
            _bufPos = _fileSize + offset;
            break;
        default:
            return -1;
        }
        int fileSize = _fileSize;
        int newPosition = _bufPos;
        if (fileSize < newPosition) {
            _bufPos = fileSize;
        } else if (newPosition < 0) {
            _bufPos = 0;
        }
        return 0;
    }
}

int igPsx2File::ftell()
{
    if (_isBinary) {
        return sceLseek(_fileHandle, 0, SCE_SEEK_CUR);
    }
    return _bufPos;
}

const char *igPsx2File::defaultPrefix;
}
}
int g_igPsx2_useCdrom;

namespace Gap {
namespace Core {

void igPsx2File::userRegister()
{
    if (g_igPsx2_useCdrom == 0) {
        if (defaultPrefix == 0) {
            defaultPrefix = "host0:";
        }
    } else {
        defaultPrefix = "cdrom0:";
    }
}

char *igPsx2File::makeCompletePath(char *path) {
    igStringRef text = joinPrefix((char *)defaultPrefix, path);
    return igMemory::igStrdupFromPool(text.p, igGetMemoryPool(kIGMemoryPoolHandleString));
}

/* Joins the file's device prefix and `name`, keeps the result as _completeFilename and returns it. */
const char *igPsx2File::generateFilename(const char *name)
{
    igStringRef full = joinPrefix(_prefix.p, (char *)name);
    _completeFilename = full;
    return full.p;
}
}
}

static inline void appendText(const igSmartPointer<igStringObj> &ref, char *chars) {
    igStringObj *text = ref.p;
    int length = text->_length;
    text->insertBefore(chars, length, strlen(chars));
}

namespace Gap {
namespace Core {

/* The length of the disc's device name, "cdrom0:". */
enum { kDiscDeviceLength = 7 };

/* The whole name of a file: device and path. The disc wants a path from its root with backslashes and capitals and with
 * the file's version behind it: "cdrom0:" and "data/a.igb" give "cdrom0:\DATA\A.IGB;1". Other devices ("host0:") take
 * the path as it is, and so does a file without a device. */
igStringRef igPsx2File::joinPrefix(char *prefix, char *path) {
    int limit;
    igSmartPointer<igStringObj> text = igStringObj::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
    if (prefix == 0) {
        text->set(path);
    } else if (*prefix == 'c') { /* "cdrom0:" */
        text->set(prefix);
        char first = *path;
        if (first != '\\' && first != '/') {
            appendText(text, "\\");
        }
        appendText(text, path);
        appendText(text, ";1");
        limit = strlen(path) + (kDiscDeviceLength + 1); /* with the backslash put before the path */
        for (int i = kDiscDeviceLength; i < limit; i++) {
            char *chars = text->_buffer + i;
            if (*chars == '/') {
                *chars = '\\';
            } else {
                *chars = _toupper(*chars);
            }
        }
    } else {
        text->set(prefix);
        appendText(text, path);
    }
    igStringRef result(text->getBuffer());
    return result;
}
}
}
