#ifndef DW4_CORE_IGFILE_H
#define DW4_CORE_IGFILE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A file with the functions of the C library, and the search path along which names are found. 44 bytes. */
class igFile : public igNamedObject {
public:
    enum OpenMode { kRead, kWrite, kAppend, kReadWrite, kReadBinary, kWriteBinary, kAppendBinary, kReadWriteBinary, kDefaultOpenMode };
    enum ReadMode { kDefaultReadMode, kSequentialReadMode, kChunkReadMode };
    igStringRef _fileName;                         /* +12 */
    ReadMode _readMode;                            /* +16 */
    OpenMode _openMode;                            /* +20 */
    int _fileHandle;                               /* +24 */
    int _optimalReadChunkSize;                     /* +28 */
    int _optimalWriteChunkSize;                    /* +32 */
    int _pageSize;                                 /* +36 */
    igStringRef _completeFilename;                 /* +40 */
    IG_ABSTRACT_OBJECT_DEFINE(igFile)
    static igMetaEnum *getOpenModeMetaEnum();
private:
    static igMetaEnum *OpenMode_Meta;
public:
    static igMetaEnum *getReadModeMetaEnum();
private:
    static igMetaEnum *ReadMode_Meta;
public:
    static igMetaField *k_fileName;
    static igMetaField *k_readMode;
    static igMetaField *k_openMode;
    static igMetaField *k_fileHandle;
private:
    static igMetaField *k_optimalReadChunkSize;
    static igMetaField *k_optimalWriteChunkSize;
    static igMetaField *k_pageSize;
protected:
    static igMetaField *k_completeFilename;
public:
    void setFileName(const char *fname);
    void setOpenMode(OpenMode openMode);
    virtual igResult open(OpenMode e = kDefaultOpenMode) = 0;
    virtual void close() = 0;
    virtual igFile *fopen(const char *path, const char *mode) = 0;
    virtual void fclose() = 0;
    virtual int fread(void *ptr, int size, int nElts) = 0;
    virtual void freadAsynchronous(void *ptr, int sizeInBytes, igIOCallbackFunction *callback, int token);
    virtual int fwrite(const void *ptr, int size, int nElts) = 0;
    virtual int fscanf(const char *format, ...) = 0;
    virtual int fprintf(const char *format, ...) = 0;
    virtual int fflush() = 0;
    virtual int fgetc() = 0;
    virtual int ungetc(int c) = 0;
    virtual int fputc(int c) = 0;
    virtual char *fgets(char *s, int n) = 0;
    virtual int fputs(const char *s) = 0;
    virtual int fseek(int offset, int whence) = 0;
    virtual int ftell() = 0;
    virtual void readPastChar(char c);
    static bool isAbsolutePath(const char *path);
    static bool containsRelativePath(const char *path);
    static void setSearchPath(const char *path);
    static void setSearchPathFromRegistry();
    static const char *getSearchPath();
    static bool getNextPath(const char **path, char *buffer, unsigned int size);
    virtual const char *generateFilename(const char *name);
};
}
}

#endif
