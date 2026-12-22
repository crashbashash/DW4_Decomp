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
    char current;
    do {
        current = (char)fgetc();
    } while (c != current && current != -1);
}

void igFile::setOpenMode(OpenMode openMode)
{
    _openMode = openMode;
}

bool igFile::isAbsolutePath(const char *path) {
    if (path == 0) {
        return 0;
    }
    char first = *path;
    if (first == '/' || first == '\\') {
        return 1;
    }
    return strchr(path, ':') != 0;
}

bool igFile::containsRelativePath(const char *path) {
    if (path == 0) {
        return 0;
    }
    if (strchr(path, '/') == 0 && strchr(path, '\\') == 0) {
        return 0;
    }
    return 1;
}

/* A bug of the original: no path frees the holder, but the pointer to it stays, and the next use writes into freed memory. */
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
    const char *defaultPath = g_searchFilePathDefault;
    igRegistry *registry = ArkCore->getRegistry();
    if (registry != 0) {
        igStringObj *text = igStringObj::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
        registry->getValue(igRegistry::SECTION_CORE, "searchFilePath", *(igStringObjRef *)&text, defaultPath, 0);
        setSearchPath(text->getBuffer());
        igObject::release(text);
    }
}

const char *igFile::getSearchPath() {
    return *getSearchPathHolder();
}

/* Copies the next path of the list at `*cursor`, whose paths are parted by commas, to `out` with a separator at its end
 * ("." becomes the empty path), and moves the cursor on, to null after the last. False when there is none or it is too long. */
bool igFile::getNextPath(const char **cursor, char *out, unsigned int outSize) {
    const char *start;
    unsigned int length;

    start = *cursor;
    *out = 0;
    if (start == 0 || *start == 0) {
        return 0;
    }
    const char *comma = strchr(start, ',');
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
    if (strcmp(out, ".") == 0) {
        *out = 0;
    } else {
        char last = out[length - 1];
        if (last != '/' && last != '\\') {
            strcat(out, "/");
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
