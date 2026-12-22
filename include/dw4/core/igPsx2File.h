#ifndef DW4_CORE_IGPSX2FILE_H
#define DW4_CORE_IGPSX2FILE_H

#include "dw4/core/igResult.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

/* The PS2 file system's start-up settings, set before the object system starts. */
extern "C" {
extern int g_igPsx2_useCdrom;
extern const char *g_igPsx2_iopImagePath;
extern bool g_igPsx2_resetIopServices;

/* Takes the "atfile:<host>," prefix from a program argument as the default file prefix; fails for
 * any other argument. */
igResult igPsx2_SetAtfilePrefix(const char *path);
/* Resets the IOP and its services as the settings above say. */
void igPsx2_InitializeIop(void);
/* Sends the standard output and error files to stdout.txt and stderr.txt when the registry asks for it. */
void igPsx2_SetupOutputFiles(void);
/* Loads an IOP module from the directory `kind` selects, passing `argLength` bytes of `args`. */
/* Where igPsx2_LoadIopModule looks for a module: the name is a path, or a file of Sony's or of Alchemy's own modules. */
enum { kIopModulePath = 0, kIopModuleSony = 1, kIopModuleIntrinsic = 2 };
igResult igPsx2_LoadIopModule(const char *name, int kind, int argLength, const char *args);
}

namespace Gap {
namespace Core {
/* A file through Sony's file calls, with a buffer. 76 bytes. */
class igPsx2File : public igFile {
public:
    unsigned char *_fBuf;                          /* +44 */
    int _bufSize;                                  /* +48 */
    int _bufPos;                                   /* +52 */
    int _fileSize;                                 /* +56 */
    int _isBinary;                                 /* +60 */
    int _isOpen;                                   /* +64 */
    int _stringFile;                               /* +68 */
    igStringRef _prefix;                           /* +72 */
    IG_OBJECT_DEFINE(igPsx2File)
private:
    static igMetaField *k_fBuf;
    static igMetaField *k_bufSize;
    static igMetaField *k_bufPos;
    static igMetaField *k_fileSize;
    static igMetaField *k_isBinary;
    static igMetaField *k_isOpen;
    static igMetaField *k_stringFile;
    static igMetaField *k_prefix;
public:
    inline virtual void initDefaults() { _prefix = defaultPrefix; }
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
    virtual const char *generateFilename(const char *name);
    static void userRegister();
    static char *makeCompletePath(char *path);
    static igStringRef joinPrefix(char *prefix, char *path);
    static const char *defaultPrefix;
private:
    void growBuffer(int size);
    static void arkRegisterUser();
public:
    inline void setPrefix(const char *prefix) { _prefix = prefix; }
};
}
}

#endif
