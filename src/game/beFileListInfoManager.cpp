#include "dw4/support/reflected.h"
#include "dw4/game/beFileChkObj.h"
#include "dw4/game/beFileListInfoManager.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beFileListInfo.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beLuaInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/core/igNamedObjectInfo.h"
#include "dw4/core/igResource.h"
#include "dw4/support/emptyString.h"
#define CLEAR(T, src) { \
    T *l = (T *)(src); \
    int n = l->_count; \
    int i; \
    int m; \
    int j; \
    ::igObject *o; \
    for (i = 0; i < n; i++) { \
        o = ((::igObject **)l->_data)[i]; \
        if (o != 0) { \
            o->_refCount = (int)o->_refCount - 1; \
            if (((unsigned long long)((long long)(int)o->_refCount << 0x29) >> 0x29) == 0) igObject_Destroy((::igObject *)o); \
        } \
    } \
    m = l->_count; \
    for (j = 0; j < m; j++) { \
        ((::igObject **)l->_data)[j] = 0; \
    } \
    l->_count = 0; }

extern "C" igMetaObject *beFileListInfoManager_GetMeta(void);

extern "C" char ROOTATTR_2[];

/* The one-word list entry List_InsertWords copies from. */
struct InfoWord {
    int *p;
    InfoWord(int *info) : p(info) {}
};

static inline void insertReadInfo(beFileListInfoManager *self, int at, const InfoWord &entry) {
    const InfoWord *word = (const InfoWord *)(int)&entry; /* matching construct: manual - the int round trip keeps the entry addressed through memory */
    int *info = word->p;
    int list = self->_readInfoList;
    if (info != 0) info[1] = info[1] + 1;
    List_InsertWords((igDataList *)list, at, 1, (void *)word);
}

int beFileChkObj_FileExists(beFileChkObj *checker, const char *fileName) {
    if (((Gap::Core::igFile *)checker->_fd)->fopen(fileName, "rb") != 0) {
        ((Gap::Core::igFile *)checker->_fd)->fclose();
        return 1;
    }
    return 0;
}

namespace Gap {
namespace Bec {

/* Hands the object to the insight core's helper igInsightCore_AddToScheduler, which asks the scheduler at +12 of
 * the insight object (_insight) whether it already has the object (scheduler slot 26) and, if not,
 * calls scheduler slot 24 with it. Same body as beMessenger slot 21. The second argument is
 * unused. */
void beFileListInfoManager::registerToInsight()
{
    ((Gap::Insight::igInsightCore *)_insight)->schedule((Gap::Insight::igInfoManager *)this);
}

/* Counterpart of slot 21 through igInsightCore_RemoveFromScheduler, which calls scheduler slot 25 with the object only
 * when scheduler slot 26 reports it present. Same body as beMessenger slot 22. The second argument
 * is unused. */
void beFileListInfoManager::unRegisterFromInsight()
{
    ((Gap::Insight::igInsightCore *)_insight)->unschedule((Gap::Insight::igInfoManager *)this);
}

void beFileListInfoManager::begin() {
    _system = ((Gap::Bec::beSystem *)((Gap::Insight::igInsightCore *)_insight)->getManagerByType(Gap::Bec::beSystem::getClassMeta()));
    _messenger = ((Gap::Bec::beMessenger *)((Gap::Insight::igInsightCore *)_insight)->getManagerByType(Gap::Bec::beMessenger::getClassMeta()));
    _sceneInfoManager = ((igViewerSceneInfoManager *)((Gap::Insight::igInsightCore *)_insight)->getManagerByType(Gap::Viewer::igViewerSceneInfoManager::getClassMeta()));
}

void beFileListInfoManager::end()
{
}
}
}

static inline void insertWords(igObjectList *l, int at, int n, igObject **src) {
    int i;
    for (i = 0; i < n; i++) {
        igObject *v = src[i];
        if (v) ++v->_refCount;
    }
    List_InsertWords((igDataList *)l, at, n, (void *)src);
}

namespace Gap {
namespace Bec {

bool beFileListInfoManager::appendInfo(igInfo *infoArg) {
    igObject *info = (igObject *)infoArg;
    if (Gap::Bec::beFileListInfo::getClassMeta() == ((igObjectDispatchView *)info)->GetMeta()) {
        ::igObjectList *list = (::igObjectList *)_infoList.p;
        if (list->_count > 0) {
            ::igObject *first = (::igObject *)info;
            insertWords(list, 0, 1, &first);
        } else {
            ((Gap::Core::igObjectList *)list)->append((Gap::Core::igObject *)info);
        }
        _proc = 0;
        ((::beSystem *)_system)->_isSResetEnable = 0;
        return 1;
    }
    if (Gap::Core::igNamedObjectInfo::getClassMeta() == ((igObjectDispatchView *)info)->GetMeta()) {
        void *found = ((Gap::Insight::igInsightCore *)_insight)->getManagerByType(Gap::Bec::beFont::getClassMeta());
        if (found == 0) return 0;
        beFont_AddFontImages((::beFont *)found, (::igNamedObjectInfo *)info);
        return 1;
    }
    return 0;
}

void beFileListInfoManager::removeAllInfos() {
    ::igStringRefList *s5;
    int s4;
    int i;
    int **slot;
    int *s1;
    int off;
    int *old;
    int v;
    CLEAR(::igInfoList, _infoList.p)
    CLEAR(::igDirectoryList, _dirList.p)
    s5 = (::igStringRefList *)_fnames.p;
    s4 = s5->_count;
    i = 0;
    if (0 < s4) {
        off = 0;
        do {
            slot = (int **)((char *)s5->_data + off);
            if (g_stringPool == 0) {
                v = (int)StringPool_Allocate(0x10);
                if (v != 0) {
                    v = (int)StringPool_Construct((StringPool *)v);
                }
                g_stringPool = (StringPool *)v;
            }
            s1 = (int *)StringPool_Intern(g_stringPool, 0);
            old = *slot;
            if (old != 0) {
                int *hdr = old - 2;
                int r = old[-1] - 1;
                old[-1] = r;
                if (r == 0) {
                    StringChunk_ReleaseHeader((StringChunk *)*hdr, (StringTokenHeader *)hdr);
                }
            }
            i += 1;
            *slot = s1;
            off += 4;
        } while (i < s4);
    }
    s5->_count = 0;
    CLEAR(::igInfoList, _importantInfoList.p)
    CLEAR(::igInfoList, _readInfoList.p)
    {
        ::igInfoList *l2 = (::igInfoList *)_infoList.p;
        if (!(0 < l2->_count)) {
            ((Gap::Core::igDataList *)l2)->setCapacity(0, 4);
        }
    }
    {
        ::igDirectoryList *l2 = (::igDirectoryList *)_dirList.p;
        if (!(0 < l2->_count)) {
            ((Gap::Core::igDataList *)l2)->setCapacity(0, 4);
        }
    }
    {
        ::igInfoList *l2 = (::igInfoList *)_importantInfoList.p;
        if (!(0 < l2->_count)) {
            ((Gap::Core::igDataList *)l2)->setCapacity(0, 4);
        }
    }
    {
        ::igInfoList *l2 = (::igInfoList *)_readInfoList.p;
        if (!(0 < l2->_count)) {
            ((Gap::Core::igDataList *)l2)->setCapacity(0, 4);
        }
    }
    _loaded = 0;
}
}
}

/* Points one pool of the global context at the allocator `selector` names (the owner's allocator
 * when g_useOwnerAllocator is set), holding a reference to it. */
#define SET_POOL(setter, selector) { \
    Gap::Core::igResource *context; \
    int allocator; \
    int ownerAllocator = (int)((Gap::Core::igObject *)self)->getMemoryPool(); \
    if (g_useOwnerAllocator != 0) { allocator = ownerAllocator; } else { allocator = (int)Memory_GetAllocatorBySelector(selector); } \
    context = g_globalContext; \
    context->setter((igMemoryPool *)allocator); }

/* One step of loading the file list, called each frame until it returns 1 (every file loaded).
 * With no directory pending it starts loading the next file, the first times switching the global
 * context's pools to the ndmw allocator and then to the default one. Once that directory is loaded
 * it sorts its infos: a Lua info goes straight to the insight core, a scene with cameras or whose
 * scene graph is named ROOTATTR is important, any other scene is a plain info, and every other
 * info is a read info. */
unsigned char beFileListInfoManager_LoadNextFile(beFileListInfoManager *self, igStringRefList *fileNames) {
    igDirectory *dir;
    igInfoList *infos;
    int offset;
    int i;
    int readIndex;
    int j;
    igObjectDispatchView *info;
    igMetaObject *meta;
    igDirectoryList *dirs;
    int fileCount = fileNames->_count;
    if (self->_loaded >= fileCount) return 1;
    dirs = (igDirectoryList *)self->_dirList;
    if (dirs->_count != 0) {
        dir = ((igDirectory **)dirs->_data)[0];
        if (g_globalContext->isLoadFinished((Gap::Core::igDirectory *)dir)) {
            igStringRef rootAttr(ROOTATTR_2);
            infos = (igInfoList *)dir->_infoList;
            i = 0;
            if (i < infos->_count) {
                offset = 0;
                do {
                    meta = Gap::Bec::beLuaInfo::getClassMeta();
                    info = *(igObjectDispatchView **)(infos->_data + offset);
                    if (meta == info->GetMeta()) {
                        ((Gap::Insight::igInsightCore *)self->_insight)->appendInfo((Gap::Core::igInfo *)info);
                    } else {
                        meta = Gap::Sg::igSceneInfo::getClassMeta();
                        if (meta == info->GetMeta()) {
                            igSceneInfo *scene;
                            if (info != 0 && ((Gap::Core::igObject *)info)->isOfType(Gap::Sg::igSceneInfo::getClassMeta()) != 0) {
                                scene = (igSceneInfo *)info;
                            } else {
                                scene = 0;
                            }
                            if (scene->_cameras != 0 && ((igObjectList *)scene->_cameras)->_count > 0) {
                                ((Gap::Core::igObjectList *)self->_importantInfoList)->append((Gap::Core::igObject *)info);
                            } else {
                                char *name = (char *)((igInfo *)scene->_sceneGraph)->_name;
                                char *rootText = name ? name : emptyString;
                                if (rootText == rootAttr.p) {
                                    ((Gap::Core::igObjectList *)self->_importantInfoList)->append((Gap::Core::igObject *)info);
                                } else {
                                    ((Gap::Core::igObjectList *)self->_infoList)->append((Gap::Core::igObject *)info);
                                }
                            }
                        } else {
                            /* the test reads the new info's own type, so it never holds here */
                            readIndex = -1;
                            j = 0;
                            if (j < ((igInfoList *)self->_readInfoList)->_count) {
                                do {
                                    igMetaObject *sceneMeta = Gap::Sg::igSceneInfo::getClassMeta();
                                    if (sceneMeta == info->GetMeta()) {
                                        readIndex = j;
                                        break;
                                    }
                                    j += 1;
                                } while (j < ((igInfoList *)self->_readInfoList)->_count);
                            }
                            if (readIndex == -1) {
                                ((Gap::Core::igObjectList *)self->_readInfoList)->append((Gap::Core::igObject *)info);
                            } else {
                                insertReadInfo(self, readIndex, InfoWord((int *)info));
                            }
                        }
                    }
                    i += 1;
                    offset += 4;
                } while (i < infos->_count);
            }
            g_globalContext->unload((const char *)dir->_name);
            CLEAR(igDirectoryList, self->_dirList)
            self->_loaded = self->_loaded + 1;
        }
    } else {
        int remaining = self->_onetimeCount;
        if (remaining > -1) {
            if (remaining == 2) {
                SET_POOL(setObjectMemoryPool, kIGMemoryPoolHandleUser0)
                SET_POOL(setDataMemoryPool, kIGMemoryPoolHandleUser0)
            } else if (remaining == 0) {
                SET_POOL(setObjectMemoryPool, kIGMemoryPoolHandleUser1)
                SET_POOL(setDataMemoryPool, kIGMemoryPoolHandleUser1)
            }
            self->_onetimeCount = self->_onetimeCount - 1;
        }
        igStringRef fileName = ((Gap::Core::igStringRefList *)fileNames)->get(self->_loaded);
        ((Gap::Core::igObjectList *)self->_dirList)->append((Gap::Core::igObject *)(g_globalContext->load(fileName.p)));
    }
    return 0;
}

int beFileListInfoManager_AddReadInfos(beFileListInfoManager *self) {
    int i;
    igObjectList *l;
    int n;
    int k;
    int j;
    igObject *o;
    l = (igObjectList *)self->_readInfoList;
    for (i = 0; i < l->_count; i++) {
        o = ((::igObject **)l->_data)[i];
        if (o != 0) {
            ((Gap::Insight::igInsightCore *)self->_insight)->appendInfo((Gap::Core::igInfo *)o);
        }
        l = (igObjectList *)self->_readInfoList;
    }
    n = ((igObjectList *)self->_readInfoList)->_count;
    for (k = 0; k < n; k++) {
        o = ((::igObject **)l->_data)[k];
        if (o != 0) {
            /* matching construct: _refCount is unsigned in the metadata; the retail load is the signed lw */
            o->release();
        }
    }
    {
        int m2 = l->_count;
        int j2;
        for (j2 = 0; j2 < m2; j2++) {
            ((::igObject **)l->_data)[j2] = 0;
        }
    }
    l->_count = 0;
    return 1;
}

igMetaObject *beFileListInfoManager_GetMeta(void)
{
    return Gap::Bec::beFileListInfoManager::getClassMeta();
}

