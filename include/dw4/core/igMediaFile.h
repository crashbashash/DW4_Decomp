#ifndef DW4_CORE_IGMEDIAFILE_H
#define DW4_CORE_IGMEDIAFILE_H

#include "dw4/core/igFile.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igMedia.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* The file the engine makes when code asks for an igFile: buffered, on whichever igMedia its path belongs to.
 * 68 bytes. */
class igMediaFile : public igFile {
public:
    bool _isBinary;                                /* +44 */
    bool _isOpen;                                  /* +45 */
    bool _write;                                   /* +46 */
    bool _read;                                    /* +47 */
    int _bufSize;                                  /* +48 */
    int _fileSize;                                 /* +52 */
    int _bufPos;                                   /* +56 */
    unsigned char *_fBuf;                          /* +60 */
    igSmartPointer<igMedia> _media;                /* +64 */
    IG_OBJECT_DEFINE(igMediaFile)
private:
    static igMetaField *k_isBinary;
    static igMetaField *k_isOpen;
    static igMetaField *k_write;
    static igMetaField *k_read;
    static igMetaField *k_bufSize;
    static igMetaField *k_fileSize;
    static igMetaField *k_bufPos;
    static igMetaField *k_fBuf;
    static igMetaField *k_media;
public:
    virtual igResult open(OpenMode e = kDefaultOpenMode);
    virtual void close();
    virtual igFile *fopen(const char *path, const char *mode);
    virtual void fclose();
    virtual int fread(void *ptr, int size, int nElts);
    virtual void freadAsynchronous(void *ptr, int sizeInBytes, igIOCallbackFunction *callback, int token);
    virtual int fwrite(const void *ptr, int size, int nElts);
    virtual int fscanf(const char *format, ...);
    virtual int fprintf(const char *format, ...);
    virtual int fflush();
    virtual int fgetc();
    virtual int ungetc(int c);
    virtual int fputc(int c);
    virtual char *fgets(char *s, int n);
    virtual int fputs(const char *s);
    virtual int fseek(int offset, int whence);
    virtual int ftell();
private:
    void fit(int newSize);
};
}
}

#endif
