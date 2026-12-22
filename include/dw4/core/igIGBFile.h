#ifndef DW4_CORE_IGIGBFILE_H
#define DW4_CORE_IGIGBFILE_H

#include "dw4/core/igDirectory.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igMetaFieldList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* An .igb file: a directory that is read from it and written to it, together with the descriptions of the classes in
 * it. 308 bytes. */
class igIGBFile : public igDirectory {
public:
    int _majorVersion;                             /* +72 */
    int _minorVersion;                             /* +76 */
    int _chunkPlace;                               /* +80 */
    int _bufferPlace;                              /* +84 */
    int _bufferSize;                               /* +88 */
    igSmartPointer<igObjectList> _entryPool;       /* +92 */
    int _magicCookie;                              /* +96 */
    int _magicVersion;                             /* +100 */
    igSmartPointer<igFile> _file;                  /* +104 */
    bool _hasTemplates;                            /* +108 */
    char _pad109[3];
    int _entryCount;                               /* +112 */
    int _indexBufferSize;                          /* +116 */
    char *_indexBuffer;                            /* +120 */
    int _entryBufferSize;                          /* +124 */
    int _metaObjectCount;                          /* +128 */
    int _metaObjectBufferSize;                     /* +132 */
    int _metaFieldCount;                           /* +136 */
    int _metaFieldBufferSize;                      /* +140 */
    int _objectCount;                              /* +144 */
    int _objectBufferSize;                         /* +148 */
    int _memoryRefCount;                           /* +152 */
    int _memoryRefBufferSize;                      /* +156 */
    void *_userLoadFunction;                       /* +160 */
    int _forceChunkSize;                           /* +164 */
    bool _endianSwap;                              /* +168 */
    char _pad169[3];
    char *_metaObjectBuffer;                       /* +172 */
    char *_dirBuf;                                 /* +176 */
    char *_objBuf;                                 /* +180 */
    char *_mfBuf;                                  /* +184 */
    igSmartPointer<igMetaFieldList> _metaFieldListInFile; /* +188 */
    igSmartPointer<igMetaObjectList> _metaObjectListInFile; /* +192 */
    int _autoOpened;                               /* +196 */
    char *_basePath;                               /* +200 */
    igSmartPointer<igMetaField> imf;               /* +204 */
    igSmartPointer<igMetaField> smf;               /* +208 */
    bool _hasInfo;                                 /* +212 */
    bool _hasExternal;                             /* +213 */
    bool _sharedEntries;                           /* +214 */
    bool _hasVersion1Cruft;                        /* +215 */
    int _version1CruftMultiply;                    /* +216 */
    int _infoListPlace;                            /* +220 */
    char *_externalDirectoryBuffer;                /* +224 */
    int _externalDirectoryBufferSize;              /* +228 */
    igStringRef _previousResourceFilePath;         /* +232 */
    char *_alignmentBuffer;                        /* +236 */
    int _alignmentBufferSize;                      /* +240 */
    igSmartPointer<igIntList> _alignmentListInFile; /* +244 */
    int _alignmentCount;                           /* +248 */
    char *_objectBufferPlace;                      /* +252 */
    int _memoryBufferPlace;                        /* +256 */
    int _chunkSize;                                /* +260 */
    char *_chunk;                                  /* +264 */
    int _memoryBytesCopied;                        /* +268 */
    int _bytesRemainingInChunk;                    /* +272 */
    bool _hasCriticalFailure;                      /* +276 */
    bool _autoReadFilePostProcessState;            /* +277 */
    bool _autoWriteFilePostProcessState;           /* +278 */
    bool _readFilePostProcessedState;              /* +279 */
    igSmartPointer<igMemoryPool> _temporaryMemoryPool; /* +280 */
    igSmartPointer<igMemoryPool> _dataMemoryPool;  /* +284 */
    igSmartPointer<igMemoryPool> _objectMemoryPool; /* +288 */
    bool _hasMemoryPoolNames;                      /* +292 */
    char _pad293[3];
    int _memoryPoolNameBufferSize;                 /* +296 */
    char *_memoryPoolNameBuffer;                   /* +300 */
    igSmartPointer<igIntList> _memoryPoolHandles;  /* +304 */
    IG_OBJECT_DEFINE(igIGBFile)
protected:
    static igMetaField *k_data;
public:
    static igMetaField *k_count;
    static igMetaField *k_capacity;
    static igMetaField *k_magicCookie;
    static igMetaField *k_magicVersion;
    static igMetaField *k_file;
    static igMetaField *k_majorVersion;
    static igMetaField *k_minorVersion;
protected:
    static igMetaField *k_hasTemplates;
public:
    static igMetaField *k_entryCount;
    static igMetaField *k_indexBufferSize;
    static igMetaField *k_indexBuffer;
    static igMetaField *k_entryBufferSize;
    static igMetaField *k_metaObjectCount;
    static igMetaField *k_metaObjectBufferSize;
    static igMetaField *k_metaFieldCount;
    static igMetaField *k_metaFieldBufferSize;
    static igMetaField *k_objectCount;
    static igMetaField *k_objectBufferSize;
    static igMetaField *k_memoryRefCount;
    static igMetaField *k_memoryRefBufferSize;
    static igMetaField *k_userLoadFunction;
    static igMetaField *k_forceChunkSize;
    static igMetaField *k_endianSwap;
    static igMetaField *k_metaObjectBuffer;
    static igMetaField *k_dirBuf;
    static igMetaField *k_objBuf;
    static igMetaField *k_mfBuf;
    static igMetaField *k_metaFieldListInFile;
    static igMetaField *k_metaObjectListInFile;
    static igMetaField *k_autoOpened;
    static igMetaField *k_basePath;
    static igMetaField *k_imf;
    static igMetaField *k_smf;
    static igMetaField *k_hasInfo;
    static igMetaField *k_hasExternal;
    static igMetaField *k_sharedEntries;
    static igMetaField *k_hasVersion1Cruft;
    static igMetaField *k_version1CruftMultiply;
    static igMetaField *k_infoListPlace;
    static igMetaField *k_externalDirectoryBuffer;
    static igMetaField *k_externalDirectoryBufferSize;
    static igMetaField *k_previousResourceFilePath;
    static igMetaField *k_alignmentBuffer;
    static igMetaField *k_alignmentBufferSize;
    static igMetaField *k_alignmentListInFile;
    static igMetaField *k_alignmentCount;
    static igMetaField *k_objectBufferPlace;
    static igMetaField *k_memoryBufferPlace;
    static igMetaField *k_chunkSize;
    static igMetaField *k_chunk;
private:
    static igMetaField *k_chunkPlace;
public:
    static igMetaField *k_bufferPlace;
    static igMetaField *k_bufferSize;
protected:
    static igMetaField *k_memoryBytesCopied;
public:
    static igMetaField *k_bytesRemainingInChunk;
    static igMetaField *k_hasCriticalFailure;
    static igMetaField *k_autoReadFilePostProcessState;
    static igMetaField *k_autoWriteFilePostProcessState;
    static igMetaField *k_readFilePostProcessedState;
    static igMetaField *k_temporaryMemoryPool;
    static igMetaField *k_dataMemoryPool;
    static igMetaField *k_objectMemoryPool;
private:
    static igMetaField *k_entryPool;
protected:
    static igMetaField *k_hasMemoryPoolNames;
public:
    static igMetaField *k_memoryPoolNameBufferSize;
    static igMetaField *k_memoryPoolNameBuffer;
    static igMetaField *k_memoryPoolHandles;
    inline int getMagicCookie() const { return _magicCookie; }
    inline int getMagicVersion() const { return _magicVersion; }
    inline void setMajorVersion(int majorVersionParam) { _majorVersion = majorVersionParam; }
    inline int getMajorVersion() const { return _majorVersion; }
    inline void setMinorVersion(int minorVersionParam) { _minorVersion = minorVersionParam; }
    inline int getMinorVersion() const { return _minorVersion; }
    inline void setHasTemplates(bool hasTemplatesParam) { _hasTemplates = hasTemplatesParam; }
    inline bool getHasTemplates() const { return _hasTemplates; }
    inline void setEntryCount(int entryCountParam) { _entryCount = entryCountParam; }
    inline int getEntryCount() const { return _entryCount; }
    inline void setEntryBufferSize(int entryBufferSizeParam) { _entryBufferSize = entryBufferSizeParam; }
    inline int getEntryBufferSize() const { return _entryBufferSize; }
    inline void setMetaObjectCount(int metaObjectCountParam) { _metaObjectCount = metaObjectCountParam; }
    inline int getMetaObjectCount() const { return _metaObjectCount; }
    inline void setMetaObjectBufferSize(int metaObjectBufferSizeParam) { _metaObjectBufferSize = metaObjectBufferSizeParam; }
    inline int getMetaObjectBufferSize() const { return _metaObjectBufferSize; }
    inline void setMetaFieldCount(int metaFieldCountParam) { _metaFieldCount = metaFieldCountParam; }
    inline int getMetaFieldCount() const { return _metaFieldCount; }
    inline void setMetaFieldBufferSize(int metaFieldBufferSizeParam) { _metaFieldBufferSize = metaFieldBufferSizeParam; }
    inline int getMetaFieldBufferSize() const { return _metaFieldBufferSize; }
    inline void setObjectCount(int objectCountParam) { _objectCount = objectCountParam; }
    inline int getObjectCount() const { return _objectCount; }
    inline void setObjectBufferSize(int objectBufferSizeParam) { _objectBufferSize = objectBufferSizeParam; }
    inline int getObjectBufferSize() const { return _objectBufferSize; }
    inline void setMemoryRefCount(int memoryRefCountParam) { _memoryRefCount = memoryRefCountParam; }
    inline int getMemoryRefCount() const { return _memoryRefCount; }
    inline void setMemoryRefBufferSize(int memoryRefBufferSizeParam) { _memoryRefBufferSize = memoryRefBufferSizeParam; }
    inline int getMemoryRefBufferSize() const { return _memoryRefBufferSize; }
    inline void setUserLoadFunction(void *userLoadFunctionParam) { _userLoadFunction = userLoadFunctionParam; }
    inline const void *getUserLoadFunction() const { return _userLoadFunction; }
    inline void setForceChunkSize(int forceChunkSizeParam) { _forceChunkSize = forceChunkSizeParam; }
    inline int getForceChunkSize() const { return _forceChunkSize; }
    inline void setEndianSwap(bool endianSwapParam) { _endianSwap = endianSwapParam; }
    inline bool getEndianSwap() const { return _endianSwap; }
    inline const igMetaFieldList *getMetaFieldListInFile() const { return _metaFieldListInFile; }
    inline igMetaObjectList *getMetaObjectListInFile() const { return _metaObjectListInFile; }
    inline const char *getBasePath() const { return _basePath; }
    inline void setHasInfo(bool hasInfoParam) { _hasInfo = hasInfoParam; }
    inline bool getHasInfo() const { return _hasInfo; }
    inline void setHasExternal(bool hasExternalParam) { _hasExternal = hasExternalParam; }
    inline bool getHasExternal() const { return _hasExternal; }
    inline bool getSharedEntries() const { return _sharedEntries; }
    inline void setAlignmentBufferSize(int alignmentBufferSizeParam) { _alignmentBufferSize = alignmentBufferSizeParam; }
    inline int getAlignmentBufferSize() const { return _alignmentBufferSize; }
    inline igIntList *getAlignmentListInFile() const { return _alignmentListInFile; }
    inline void setAlignmentCount(int alignmentCountParam) { _alignmentCount = alignmentCountParam; }
    inline int getAlignmentCount() const { return _alignmentCount; }
    inline void setMemoryBufferPlace(int memoryBufferPlaceParam) { _memoryBufferPlace = memoryBufferPlaceParam; }
    inline int getMemoryBufferPlace() const { return _memoryBufferPlace; }
    inline void setChunkSize(int chunkSizeParam) { _chunkSize = chunkSizeParam; }
    inline int getChunkSize() const { return _chunkSize; }
    inline const char *getChunk() const { return _chunk; }
    inline void setMemoryBytesCopied(int memoryBytesCopiedParam) { _memoryBytesCopied = memoryBytesCopiedParam; }
    inline int getMemoryBytesCopied() const { return _memoryBytesCopied; }
    inline void setBytesRemainingInChunk(int bytesRemainingInChunkParam) { _bytesRemainingInChunk = bytesRemainingInChunkParam; }
    inline int getBytesRemainingInChunk() const { return _bytesRemainingInChunk; }
    inline void setHasCriticalFailure(bool hasCriticalFailureParam) { _hasCriticalFailure = hasCriticalFailureParam; }
    inline bool getHasCriticalFailure() const { return _hasCriticalFailure; }
    inline void setAutoReadFilePostProcessState(bool autoReadFilePostProcessStateParam) { _autoReadFilePostProcessState = autoReadFilePostProcessStateParam; }
    inline bool getAutoReadFilePostProcessState() const { return _autoReadFilePostProcessState; }
    inline void setAutoWriteFilePostProcessState(bool autoWriteFilePostProcessStateParam) { _autoWriteFilePostProcessState = autoWriteFilePostProcessStateParam; }
    inline bool getAutoWriteFilePostProcessState() const { return _autoWriteFilePostProcessState; }
    inline bool getReadFilePostProcessedState() const { return _readFilePostProcessedState; }
    inline void setTemporaryMemoryPool(igMemoryPool *temporaryMemoryPoolParam) { _temporaryMemoryPool = temporaryMemoryPoolParam; }
    inline igMemoryPool *getTemporaryMemoryPool() const { return _temporaryMemoryPool; }
    inline void setDataMemoryPool(igMemoryPool *dataMemoryPoolParam) { _dataMemoryPool = dataMemoryPoolParam; }
    inline igMemoryPool *getDataMemoryPool() const { return _dataMemoryPool; }
    inline void setObjectMemoryPool(igMemoryPool *objectMemoryPoolParam) { _objectMemoryPool = objectMemoryPoolParam; }
    inline igMemoryPool *getObjectMemoryPool() const { return _objectMemoryPool; }
    inline igObjectList *getEntryPool() const { return _entryPool; }
    static bool gBlindObjectEnabled;
    static inline void finishConstructDerivedFromFile(igObject *obj, igMetaObject *mo) { obj->finishConstructDerivedFromFile(mo); }
    virtual void setObjectBufferPlace(char *objectBufferPlaceParam);
    virtual const char *getObjectBufferPlace() const;
    virtual void userResetFields(bool resetPersistent);
    virtual void userDeallocateFields();
    inline igFile *getFile() const { return _file; }
    virtual int writeFile(const char *fileName);
    virtual int readFile(const char *fileName);
    virtual igResult readFilePostProcess();
    virtual igResult readFilePostProcessRecursive();
    virtual igResult writeFilePostProcess();
protected:
    virtual igResult readMemoryRefBuffer();
public:
    virtual int writeMemoryRefBuffer();
private:
    static void userRegister();
public:
    static void arkRegisterUser();
    int getReadSizeFromMemory(void *src);
    igResult open(const char *fileName, igFile::OpenMode e);
    void close();
private:
    igResult writeOpen(const char *fileName);
public:
    igResult writeCreateMetaObjectList();
    igResult writeMakeProxies();
    igResult writeCreateMemoryPoolReferences();
    igResult writeComputeBufferSizes();
    igResult writeCreateMetaObjectBuffer();
    igResult writeCreateMetaFieldBuffer();
    igResult writeCreateMemoryAlignmentBuffer();
    igResult writeCreateExternalDirectoryBuffer();
    igResult writeCreateAndFillEntryBuffer();
    igResult writeCreateAndFillSharedEntryBuffer();
    igResult writeCreateAndFillEntryIndexBuffer();
    igResult writeShareEntries();
    igResult writeCreateAndFillObjectBuffer();
    igResult writeCreateAndWriteHeader();
    igResult writeWriteAllBuffers();
    igResult writeClose();
    igResult writeReleaseAllBuffers();
    igResult writeProcessInfoList();
    igResult readOpen(const char *fileName);
    igResult readHeader();
    igResult readMetaObjectBuffer();
    igResult allocateReadChunkBuffer(int minChunkBufferSize);
    igResult processMetaObjectList();
    igResult setupFilePaths();
    igResult readProcessDirectory();
    igResult readProcessSharedDirectory();
    igResult readReadSharedEntries();
    igResult readReadSharedIndexes();
    igSmartPointer<igDirEntry> readNextDirEntry();
    igResult readNextObjectChunk();
    igResult freeFilePaths();
    igResult readMetaFieldList();
    igResult readAlignmentList();
    igResult readInfoIndex();
    igResult readAndResolveExternalDirectories();
    igResult readMemoryPoolNames();
    igResult readProcessObjectEntries();
    igResult readProcessAllOtherEntries();
    igResult readFinishConstruction();
    igResult postReadEntryProcessing();
    void readClose();
    void releaseAllBuffers();
    int readErrorCleanup();
    void setDirectoryNameBasedOnFileName();
};
}
}

#endif
