const char *g_searchFilePathDefault = ".";
igStringRef *g_searchFilePath;

/* The search path's holder, made with the default path on first use. */
static igStringRef *&getSearchPathHolder() {
    if (g_searchFilePath == 0) {
        igMemoryPool *current = Memory_GetCurrentAllocator();
        igMemoryPool *pool = g_useOwnerAllocator ? current : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
        igStringRef *created;
        igStringRef *holder = created = (igStringRef *)pool->malloc(sizeof(igStringRef));
        if (created != 0) {
            created->p = 0;
        }
        g_searchFilePath = holder;
        *holder = g_searchFilePathDefault;
    }
    return g_searchFilePath;
}

namespace Gap {
namespace Core {

void igFile::setFileName(const char *fname)
{
    _fileName = fname;
}

void igFile::readPastChar(char c)
{
    char ch;
    do {
        ch = (char)fgetc();
    } while (c != ch && ch != -1);
}

void igFile::setOpenMode(OpenMode openMode)
{
    _openMode = openMode;
}

bool igFile::isAbsolutePath(const char *path) {
    char c;

    if (path == 0) {
        return 0;
    }
    c = *path;
    if (c == '/' || c == '\\') {
        return 1;
    }
    return ((int)strchr(path, ':')) != 0;
}

bool igFile::containsRelativePath(const char *path) {
    if (path == 0) {
        return 0;
    }
    if ((((int)strchr(path, '/')) == 0) && (((int)strchr(path, '\\')) == 0)) {
        return 0;
    }
    return 1;
}

void igFile::setSearchPath(const char *path) {
    if (path == 0) {
        igStringRef *holder = getSearchPathHolder();
        if (holder != 0) {
            holder->~igStringRef();
            igMemory::igFree((Gap::igMemoryRef)holder);
        }
    } else {
        *getSearchPathHolder() = path;
    }
}

void igFile::freadAsynchronous(void *ptr, int sizeInBytes, igIOCallbackFunction *callback, int token)
{
    callback(fread(ptr, 1, sizeInBytes), token);
}

void igFile::setSearchPathFromRegistry() {
    const char *searchPathKey = g_searchFilePathDefault;
    int registry = (int)ArkCore->getRegistry();
    igStringObj *text;
    const char *path;
    if (registry != 0) {
        text = igStringObj::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
        ((igRegistry *)registry)->getValue(igRegistry::SECTION_CORE, (const char *)"searchFilePath", *(igStringObjRef *)&text, searchPathKey, 0);
        path = text->getBuffer();
        setSearchPath(path);
        igObject::release(text);
    }
}

const char *igFile::getSearchPath() {
    return *getSearchPathHolder();
}

bool igFile::getNextPath(const char **cursor, char *out, unsigned int outSize) {
    const char *start;
    const char *comma;
    char last;
    unsigned int length;

    start = *cursor;
    *out = 0;
    if ((start == 0) || (*start == 0)) {
        return 0;
    }
    comma = strchr(start, 0x2C);
    if (comma == 0) {
        length = strlen(start);
        if (outSize - 2 <= length) {
            return 0;
        }
        strcpy(out, start);
        *cursor = 0;
    } else {
        length = comma - start;
        if (outSize - 2 <= length) {
            return 0;
        }
        strncpy(out, start, length);
        out[length] = 0;
        *cursor = comma + 1;
    }
    if (strcmp(out, ((char *)".")) == 0) {
        *out = 0;
    } else {
        last = out[length - 1];
        if (last != 0x2F) {
            if (last != 0x5C) {
                strcat(out, ((char *)"/"));
            }
        }
    }
    return 1;
}

const char *igFile::generateFilename(const char *name)
{
    _completeFilename = name;
    return name;
}
}
}
