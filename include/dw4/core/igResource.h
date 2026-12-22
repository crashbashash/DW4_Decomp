#ifndef DW4_CORE_IGRESOURCE_H
#define DW4_CORE_IGRESOURCE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igDirectoryList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igQueue.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igThread.h"

namespace Gap {
namespace Core {
/* The files that are loaded. Loads one at once or on a thread of its own, and finds it again by its name. 76 bytes. */
class igResource : public igObject {
public:
    bool _useMemoryPoolAssignmentsState;           /* +8 */
    char _pad9[3];
    igSmartPointer<igDirectory> _imageDirectory;   /* +12 */
    igSmartPointer<igDirectoryList> _directoryList; /* +16 */
    igStringRef _relativeFilePath;                 /* +20 */
    igStringRef _absoluteFilePath;                 /* +24 */
    bool _asyncLoadState;                          /* +28 */
    char _pad29[3];
    igSmartPointer<igQueue> _loadQueue;            /* +32 */
    igSmartPointer<igThread> _loadThread;          /* +36 */
    bool _autoCompatibility;                       /* +40 */
    char _pad41[3];
    igSmartPointer<igStringObjList> _alignmentStrings; /* +44 */
    igSmartPointer<igIntList> _alignmentValues;    /* +48 */
    bool _postProcessAsyncronousFilesState;        /* +52 */
    char _pad53[3];
    igSmartPointer<igMemoryPool> _temporaryMemoryPool; /* +56 */
    igSmartPointer<igMemoryPool> _dataMemoryPool;  /* +60 */
    igSmartPointer<igMemoryPool> _objectMemoryPool; /* +64 */
    bool _IGBSharingState;                         /* +68 */
    char _pad69[3];
    int _IGBChunkSize;                             /* +72 */
    IG_OBJECT_DEFINE(igResource)
    static igMetaField *k_useMemoryPoolAssignmentsState;
private:
    static igMetaField *k_imageDirectory;
public:
    static igMetaField *k_directoryList;
    static igMetaField *k_relativeFilePath;
    static igMetaField *k_absoluteFilePath;
    static igMetaField *k_asyncLoadState;
    static igMetaField *k_loadQueue;
    static igMetaField *k_loadThread;
    static igMetaField *k_autoCompatibility;
    static igMetaField *k_alignmentStrings;
    static igMetaField *k_alignmentValues;
    static igMetaField *k_postProcessAsyncronousFilesState;
    static igMetaField *k_temporaryMemoryPool;
    static igMetaField *k_dataMemoryPool;
    static igMetaField *k_objectMemoryPool;
    static igMetaField *k_IGBSharingState;
    static igMetaField *k_IGBChunkSize;
    inline const igDirectoryList *getDirectoryList() const { return _directoryList; }
    inline void setRelativeFilePath(const char *relativeFilePathParam) { _relativeFilePath = relativeFilePathParam; }
    inline const char *getRelativeFilePath() const { return _relativeFilePath.p; }
    inline void setAbsoluteFilePath(const char *absoluteFilePathParam) { _absoluteFilePath = absoluteFilePathParam; }
    inline const char *getAbsoluteFilePath() const { return _absoluteFilePath.p; }
    inline void setAsynchronousLoadState(bool asynchronousLoadStateParam) { _asyncLoadState = asynchronousLoadStateParam; }
    inline bool getAsynchronousLoadState() const { return _asyncLoadState; }
    inline void setLoadQueue(igQueue *loadQueueParam) { _loadQueue = loadQueueParam; }
    inline const igQueue *getLoadQueue() const { return _loadQueue; }
    inline void setAutoCompatibility(bool autoCompatibilityParam) { _autoCompatibility = autoCompatibilityParam; }
    inline bool getAutoCompatibility() const { return _autoCompatibility; }
    inline igStringObjList *getAlignmentStrings() const { return _alignmentStrings; }
    inline igIntList *getAlignmentValues() const { return _alignmentValues; }
    inline void setPostProcessAsynchronousFilesState(bool postProcessAsynchronousFilesStateParam) { _postProcessAsyncronousFilesState = postProcessAsynchronousFilesStateParam; }
    inline bool getPostProcessAsynchronousFilesState() const { return _postProcessAsyncronousFilesState; }
    inline void setTemporaryMemoryPool(igMemoryPool *temporaryMemoryPoolParam) { _temporaryMemoryPool = temporaryMemoryPoolParam; }
    inline igMemoryPool *getTemporaryMemoryPool() const { return _temporaryMemoryPool; }
    inline void setDataMemoryPool(igMemoryPool *dataMemoryPoolParam) { _dataMemoryPool = dataMemoryPoolParam; }
    inline igMemoryPool *getDataMemoryPool() const { return _dataMemoryPool; }
    inline void setObjectMemoryPool(igMemoryPool *objectMemoryPoolParam) { _objectMemoryPool = objectMemoryPoolParam; }
    inline igMemoryPool *getObjectMemoryPool() const { return _objectMemoryPool; }
    inline void setIGBSharingState(bool iGBSharingStateParam) { _IGBSharingState = iGBSharingStateParam; }
    inline bool getIGBSharingState() const { return _IGBSharingState; }
    inline void setIGBChunkSize(int iGBChunkSizeParam) { _IGBChunkSize = iGBChunkSizeParam; }
    inline int getIGBChunkSize() const { return _IGBChunkSize; }
    inline void setUseMemoryPoolAssignmentsState(bool useMemoryPoolAssignmentsStateParam) { _useMemoryPoolAssignmentsState = useMemoryPoolAssignmentsStateParam; }
    inline bool getUseMemoryPoolAssignmentsState() const { return _useMemoryPoolAssignmentsState; }
    static int _asynchronousLoadingThreadStackSize;
    static inline int getAsynchronousLoadingThreadStackSize() { return _asynchronousLoadingThreadStackSize; }
    static inline void setAsynchronousLoadingThreadStackSize(int size) { _asynchronousLoadingThreadStackSize = size; }
    static igResource *getGlobalResource();
    igSmartPointer<igDirectory> getDirectory(const char *directoryName);
    igDirectory *getImageDirectory();
    void appendDirectory(igDirectory *directory);
    void addAlignmentPair(const char *name, int size);
    igDirectory *load(const char *directoryName);
    void unload(const char *directoryName);
    void unloadAll();
    void unloadAllIGBs();
    igDirectory *loadSynchronous(const char *directoryName);
    igInfo *getInfoByType(const char *dirName, const char *infoTypeName, int index);
    void disableAsynchronousLoading();
    void enableAsynchronousLoading();
    virtual void releaseDefaults();
    void makeCompatible(const char *dirName);
    igIGBFile *doLoad(igIGBFile *fdir);
    bool isLoadFinished(igDirectory *loadingDirectory);
};
}
}

#endif
