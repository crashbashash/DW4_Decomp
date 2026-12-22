#ifndef DW4_CORE_IGDIRECTORY_H
#define DW4_CORE_IGDIRECTORY_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igDirEntry.h"
#include "dw4/core/igDirectoryList.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igShortListList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igObjectList.h"

namespace Gap {
namespace Core {
/* What a file or a part of the program holds: its objects by name, the infos that lead into them and the other
 * directories they need. 72 bytes. */
class igDirectory : public Core::igTObjectList<igDirEntry> {
public:
    igStringRef _name;                             /* +20 */
    igSmartPointer<igDirectoryList> _externalDirectoryList; /* +24 */
    igSmartPointer<igInfoList> _infoList;          /* +28 */
    igResource *_managingResource;                 /* +32 */
    bool _sharingState;                            /* +36 */
    bool _trackUniqueEntries;                      /* +37 */
    char _pad38[2];
    igSmartPointer<igDirectory> _uniqueEntryList;  /* +40 */
    igSmartPointer<igPointerList> _refList;        /* +44 */
    bool _loadPendingState;                        /* +48 */
    bool _validState;                              /* +49 */
    bool _compatibleState;                         /* +50 */
    char _pad51[1];
    int _loadedRefCount;                           /* +52 */
    bool _concreteState;                           /* +56 */
    char _pad57[3];
    igSmartPointer<igShortListList> _metaFieldPerObjectIndices; /* +60 */
    bool _autoWriteFilePreProcessState;            /* +64 */
    bool _useMemoryPoolAssignmentsState;           /* +65 */
    bool _forceWriteMemoryPoolInfoFromMetaState;   /* +66 */
    char _pad67[1];
    igSmartPointer<igSemaphore> _loadingSemaphore; /* +68 */
    IG_OBJECT_DEFINE(igDirectory)
    static igMetaField *k_name;
    static igMetaField *k_externalDirectoryList;
    static igMetaField *k_infoList;
    static igMetaField *k_managingResource;
    static igMetaField *k_loadPendingState;
    static igMetaField *k_validState;
    static igMetaField *k_compatibleState;
    static igMetaField *k_loadedRefCount;
    static igMetaField *k_metaFieldPerObjectIndices;
    static igMetaField *k_concreteState;
    static igMetaField *k_sharingState;
    static igMetaField *k_trackUniqueEntries;
    static igMetaField *k_uniqueEntryList;
    static igMetaField *k_refList;
    static igMetaField *k_autoWriteFilePreProcessState;
    static igMetaField *k_useMemoryPoolAssignmentsState;
    static igMetaField *k_forceWriteMemoryPoolInfoFromMetaState;
    static igMetaField *k_loadingSemaphore;
    inline void setName(const char *nameParam) { _name = nameParam; }
    inline const char *getName() const { return _name.p; }
    inline const igDirectoryList *getExternalDirectoryList() const { return _externalDirectoryList; }
    inline const igInfoList *getInfoList() const { return _infoList; }
    inline void setManagingResource(igResource *managingResourceParam) { _managingResource = managingResourceParam; }
    inline const igResource *getManagingResource() const { return _managingResource; }
    inline void setValidState(bool validStateParam) { _validState = validStateParam; }
    inline bool getValidState() const { return _validState; }
    inline void setCompatibleState(bool compatibleStateParam) { _compatibleState = compatibleStateParam; }
    inline bool getCompatibleState() const { return _compatibleState; }
    inline const igShortListList *getMetaFieldPerObjectIndices() const { return _metaFieldPerObjectIndices; }
    inline void setConcreteState(bool concreteStateParam) { _concreteState = concreteStateParam; }
    inline bool getConcreteState() const { return _concreteState; }
    inline void setSharingState(bool sharingStateParam) { _sharingState = sharingStateParam; }
    inline bool getSharingState() const { return _sharingState; }
    inline void setTrackUniqueEntries(bool trackUniqueEntriesParam) { _trackUniqueEntries = trackUniqueEntriesParam; }
    inline bool getTrackUniqueEntries() const { return _trackUniqueEntries; }
    inline const igDirectory *getUniqueEntryList() const { return _uniqueEntryList; }
    inline const igPointerList *getRefList() const { return _refList; }
    inline void setAutoWriteFilePreProcessState(bool autoWriteFilePreProcessStateParam) { _autoWriteFilePreProcessState = autoWriteFilePreProcessStateParam; }
    inline bool getAutoWriteFilePreProcessState() const { return _autoWriteFilePreProcessState; }
    inline void setUseMemoryPoolAssignmentsState(bool useMemoryPoolAssignmentsStateParam) { _useMemoryPoolAssignmentsState = useMemoryPoolAssignmentsStateParam; }
    inline bool getUseMemoryPoolAssignmentsState() const { return _useMemoryPoolAssignmentsState; }
    inline void setForceWriteMemoryPoolInfoFromMetaState(bool forceWriteMemoryPoolInfoFromMetaStateParam) { _forceWriteMemoryPoolInfoFromMetaState = forceWriteMemoryPoolInfoFromMetaStateParam; }
    inline bool getForceWriteMemoryPoolInfoFromMetaState() const { return _forceWriteMemoryPoolInfoFromMetaState; }
    int addObject(igObject *obj, const char *name, igDirEntry::ResolveMethod resolveMethod);
    int addObjectRef(igObject *obj, const char *name, igDirEntry::ResolveMethod resolveMethod);
    int addMemoryRef(igMemoryRefMetaField *containingMetaField, void *mem, igMetaField *memType, int alignmentIndex, const char *name, igDirEntry::ResolveMethod resolveMethod, bool doRefOnRead);
    int addRawRef(void *raw, const char *name, igDirEntry::ResolveMethod resolveMethod);
    igDirEntry *findEntryByEntryName(const char *s) const;
    void *findRefByEntryName(const char *name) const;
    igObject *findObjectRefByEntryName(const char *name) const;
    inline igDirEntry *getNonShared(int index) const { return (igDirEntry *)igObjectList::get(index); }
    int binaryFind(const igRefMetaField *field, const void *key) const;
    void *getRef(int index) const;
    void setRef(int index, void *ref);
    igDirEntry *get(int index) const;
    void makeAllConcrete();
    void setDirectoryName(const char *newName);
    virtual bool resolveExternal(igExternalDirEntry *externalEntry);
    void appendInfo(igInfo *info);
    void removeInfo(igInfo *info);
    void removeInfo(const char *infoName);
    igInfo *getInfo(int index);
    igInfo *getInfo(const char *infoName);
    unsigned int getInfoCount() const;
    int loadRef();
    int loadRelease();
    void createLoadingSemaphore();
    bool attemptResolve(igDirectory *parentDir, void *ref);
    bool contains(void *ref);
    igDirEntry *fastFindRefEntry(void *ref) const;
    virtual void releaseDefaults();
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    igDirEntry *getShared(int index) const;
    int replaceObjectInstance(igSmartPointer<igObject> fromReference, igSmartPointer<igObject> toReference);
};
}
}

namespace Gap {
namespace Core {
class igDirectory;
class igInfo;
class igObject;
}
}

extern "C" {

bool igDirectory_AddExternalInfoRef(igDirectory *directory, igInfo *info, const char *key, igObject *object);

}

#endif
