#ifndef DW4_CORE_IGMEMORYFILE_H
#define DW4_CORE_IGMEMORYFILE_H

#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap {
namespace Core {
/* A file that lies in memory; the ones there are have names. 60 bytes. */
class igMemoryFile : public igFile {
public:
    bool _bIsOpen;                                 /* +44 */
    char _pad45[3];
    char *_buffer;                                 /* +48 */
    int _iBufferSize;                              /* +52 */
    int _iSeekPosition;                            /* +56 */
    IG_OBJECT_DEFINE(igMemoryFile)
private:
    static igMetaField *k_bIsOpen;
    static igMetaField *k_buffer;
    static igMetaField *k_iBufferSize;
    static igMetaField *k_iSeekPosition;
public:
    static void userRegister();
    static void userUnregister();
    static void setMemoryFile(const char *filename, const void *pFileBuffer, int iBufferSize);
    static void getMemoryFile(const char *filename, const void *&pOutBuffer, int &iBufferSize);
    virtual igResult open(OpenMode e = kDefaultOpenMode);
    virtual void close();
    virtual igFile *fopen(const char *path, const char *mode);
    virtual void fclose();
    virtual int fread(void *ptr, int size, int nElts);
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
    static class igMemoryFileEntryList *_entryList;
    static void arkRegisterUser();
    static void _classDestructor();
};
}
}

#endif
