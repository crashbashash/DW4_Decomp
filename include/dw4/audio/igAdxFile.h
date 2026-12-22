#ifndef DW4_AUDIO_IGADXFILE_H
#define DW4_AUDIO_IGADXFILE_H

#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

struct AdxfHandle;

namespace Gap {
/* A file read through CRI's file system, alone or out of an AFS archive. 104 bytes. */
class igAdxFile : public igFile {
public:
    bool _bIsOpen;                                 /* +44 */
    char _pad45[3];
    char *_pBuffer;                                /* +48 */
    char *_pBufferPtr;                             /* +52 */
    char *_pTmpBuffer;                             /* +56 */
    bool _bUseAsync;                               /* +60 */
    bool _bUseAlchemyAsync;                        /* +61 */
    bool _bUseBuffer;                              /* +62 */
    bool _bBufferFilled;                           /* +63 */
    int _iBufferSize;                              /* +64 */
    int _iBufferPos;                               /* +68 */
    int _iSeekPosition;                            /* +72 */
    int _iFileSize;                                /* +76 */
    int _iSectorSize;                              /* +80 */
    char _pad84[4];
    unsigned long long _lSleepTime;                /* +88 */
    struct AdxfHandle *_adxf;                      /* +96 */
    char _pad100[4];
    IG_OBJECT_DEFINE(igAdxFile)
private:
    static igMetaField *k_bIsOpen;
public:
    static igMetaField *k_pBuffer;
    static igMetaField *k_pBufferPtr;
    static igMetaField *k_pTmpBuffer;
    static igMetaField *k_bUseAsync;
    static igMetaField *k_bUseAlchemyAsync;
    static igMetaField *k_bUseBuffer;
    static igMetaField *k_bBufferFilled;
    static igMetaField *k_iBufferSize;
    static igMetaField *k_iBufferPos;
    static igMetaField *k_iSeekPosition;
    static igMetaField *k_iFileSize;
    static igMetaField *k_iSectorSize;
    static igMetaField *k_lSleepTime;
private:
    static void staticInitialize();
    static void staticFinalize();
public:
    static void userArkRegister();
    static void userArkUnregister();
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userDeallocateFields();
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void userResetFields(bool resetPersistent);
    virtual igResult open(OpenMode mode);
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
    int getReadStatus();
    int waitForReadEnd();
    void setUseBuffer(bool useBuffer);
    void setUseAsync(bool useAsync);
    int getFileSize();
};
}

#endif
