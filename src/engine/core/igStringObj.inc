namespace Gap {
namespace Core {

void igStringObj::set(const char *nstr, unsigned int count)
{
    char *previous = _buffer;
    if (nstr == 0 || count == 0) {
        _buffer = 0;
        _length = 0;
    } else {
        _buffer = (char *)malloc(count + 1);
        memcpy(_buffer, nstr, count);
        _buffer[count] = 0;
        _length = count;
    }
    if (previous != 0) {
        free(previous);
    }
}

void igStringObj::set(const char *nstr)
{
    if (nstr != 0) {
        set(nstr, strlen(nstr));
        return;
    }
    removeAll();
}

void igStringObj::removeAll()
{
    if (_buffer != 0) {
        free(_buffer);
    }
    _buffer = 0;
    _length = 0;
}

void igStringObj::insertBefore(const char *nstr, unsigned int index, unsigned int strLength)
{
    if (strLength == 0 || nstr == 0) {
        return;
    }
    if (_length == 0) {
        set(nstr, strLength);
        return;
    }
    unsigned int total = strLength + _length;
    char *buffer = (char *)malloc(total + 1);
    if (index >= _length) {
        memcpy(buffer, _buffer, _length);
        memcpy(buffer + _length, nstr, strLength);
        buffer[total] = 0;
    } else if (index == 0) {
        memcpy(buffer, nstr, strLength);
        memcpy(buffer + strLength, _buffer, _length + 1);
    } else {
        memcpy(buffer, _buffer, index);
        memcpy(buffer + index, nstr, strLength);
        memcpy(buffer + (index + strLength), _buffer + index, (_length - index) + 1);
    }
    if (_buffer != 0) {
        free(_buffer);
    }
    _buffer = buffer;
    _length = total;
}

void igStringObj::toLower()
{
    if (_buffer != 0) {
        strlwr(_buffer);
    }
}

bool igStringObj::asInt(int &i)
{
    return sscanf(getBuffer(), " %i ", &i) == 1;
}

bool igStringObj::asFloat(float &f)
{
    return sscanf(getBuffer(), " %f ", &f) == 1;
}

/* Reads the text by its first letter. */
bool igStringObj::asBool(bool &b)
{
    bool isBool = false;
    if (*getBuffer() == 't' || *getBuffer() == 'T') {
        b = true;
        isBool = true;
    } else if (*getBuffer() == 'f' || *getBuffer() == 'F') {
        b = false;
        isBool = true;
    }
    return isBool;
}

void igStringObj::formatInt(int i, const char *format)
{
    printf(format, i);
}

void igStringObj::formatFloat(float f, const char *format)
{
    printf(format, f);
}

void igStringObj::formatBool(bool b, bool upperCase)
{
    if (upperCase) {
        set(b ? "TRUE" : "FALSE");
    } else {
        set(b ? "true" : "false");
    }
}

int igStringObj::printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    return vprintf(format, args);
}

/* -1 when the text does not fit the buffer it is written to first. */
int igStringObj::vprintf(const char *format, va_list args)
{
    char buffer[2048];
    int length = vsprintf(buffer, format, args);
    if (length > 2047) {
        length = -1;
    } else {
        set(buffer, length);
    }
    return length;
}
}
}

static inline char *pick(char *a, char *d) { if (a == 0) { return d; } return a; }

namespace Gap {
namespace Core {

/* Keeps the text from its last dot on, or empties it when a directory separator comes first. */
void igStringObj::keepFileExtension()
{
    if (_buffer == 0) {
        return;
    }
    for (int i = _length - 1; i != 0; i--) {
        if (getBuffer()[i] == '.') {
            set(getBuffer() + i);
            return;
        }
        if (getBuffer()[i] == '/' || getBuffer()[i] == '\\') {
            break;
        }
    }
    set(EMPTY_STRING);
}

void igStringObj::keepPathFromFileName()
{
    if (_buffer == 0) {
        return;
    }
    char *start = _buffer;
    char *end = start + _length;
    while (end--, start < end) {
        if (*end == '\\' || *end == '/') {
            *end = 0;
            set(_buffer);
            break;
        }
    }
    if (end == _buffer) {
        set(EMPTY_STRING);
    }
}

void igStringObj::removePathFromFileName()
{
    if (_buffer == 0) {
        return;
    }
    char *end;
    char *start = _buffer;
    end = start + _length;
    while (--end, start < end) {
        if (*end == '\\' || *end == '/') {
            set(end + 1);
            return;
        }
    }
}

/* Whether the text ends in a dot and `extension`, whatever the case; `extension` may include the dot. */
bool igStringObj::checkFileExtension(const char *extension)
{
    unsigned int length = getLength();
    const char *string = getBuffer();
    unsigned int extensionLength = strlen(extension);
    int needsDot = 1;
    if (*extension == '.') {
        needsDot = 0;
    }
    if (length < extensionLength + needsDot) {
        return false;
    }
    int offset = length - extensionLength;
    if (string[offset - needsDot] != '.') {
        return false;
    }
    int order = strcasecmp(string + offset, extension);
    return order == 0;
}

bool igStringObj::checkFileExtension(const char *string, const char *extension)
{
    unsigned int length = strlen(string);
    unsigned int extensionLength = strlen(extension);
    int needsDot = 1;
    if (*extension == '.') {
        needsDot = 0;
    }
    if (length < extensionLength + needsDot) {
        return false;
    }
    int offset = length - extensionLength;
    if (string[offset - needsDot] != '.') {
        return false;
    }
    int order = strcasecmp(string + offset, extension);
    return order == 0;
}

/* Drops the `length` characters from `first` on. */
bool igStringObj::removeSub(unsigned int first, unsigned int length)
{
    unsigned int end;
    if (first > _length - 1 || (end = first + length) > _length) {
        return false;
    }
    igSmartPointer<igStringObj> joined = _instantiateRefFromPool(getMemoryPool());
    joined->set(_buffer + end);
    joined->insertBefore(_buffer, 0, first);
    set(joined->getBuffer());
    return true;
}

/* The parts of the text between the separators, empty ones included. */
void igStringObj::tokenize(char separator, igStringRefList *result)
{
    result->removeAll();
    if (_buffer == 0) {
        return;
    }
    char *text = strdup(_buffer);
    for (unsigned int i = 0; i < _length; i++) {
        if (separator == text[i]) {
            text[i] = 0;
        }
    }
    for (char *token = text; token < text + _length; token += strlen(token) + 1) {
        result->append(token);
    }
    igMemory::igFree((igMemoryRef)text);
}
}
}

int igStrcasecmp(const char *s1, const char *s2)
{
    return strcasecmp(s1, s2);
}

namespace Gap {
namespace Core {

/* Strips leading and trailing white space (ctype _S) from the string. */
/* Drops the leading and trailing white space. */
void igStringObj::trimSpace()
{
    if (_buffer == 0) {
        return;
    }
    char *text = strdup(_buffer);
    for (int i = strlen(text) - 1; i >= 0 && isspace(text[i]); i--) {
        text[i] = 0;
    }
    char *start = text;
    while (*start != 0 && isspace(*start)) {
        start++;
    }
    set(start);
    igMemory::igFree((igMemoryRef)text);
}

/* The index of the string that compares equal to `value`, in a list sorted by the same comparison; -1 when none does. */
int igStringObjList::sortedFindByValue(const char *value, int (*stringCompare)(const char *, const char *)) const
{
    int left = 0;
    int right = _count - 1;
    while (left < right) {
        int middle = (left + right) >> 1;
        int order = stringCompare(get(middle)->getBuffer(), value);
        if (order < 0) {
            left = middle + 1;
        } else if (order > 0) {
            right = middle - 1;
        } else {
            return middle;
        }
    }
    if (_count == 0) {
        return -1;
    }
    if (stringCompare(get(left)->getBuffer(), value) == 0) {
        return left;
    }
    return -1;
}
}
}
