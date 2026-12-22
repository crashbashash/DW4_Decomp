#ifndef DW4_CORE_IGMEMORYPOOLHANDLES_H
#define DW4_CORE_IGMEMORYPOOLHANDLES_H

#include "dw4/support/gap_classes.h"

/* The handles as numbers: a memory pool context has a pool, a name and an info for each. */
enum EIGMemoryPoolHandle {
    kIGMemoryPoolHandleBootstrapID,
    kIGMemoryPoolHandleDefaultID,
    kIGMemoryPoolHandleCurrentID,
    kIGMemoryPoolHandleNonTrackedID,
    kIGMemoryPoolHandleSystemID,
    kIGMemoryPoolHandleMetaDataID,
    kIGMemoryPoolHandleStringID,
    kIGMemoryPoolHandleFastID,
    kIGMemoryPoolHandleListID,
    kIGMemoryPoolHandleTemporaryID,
    kIGMemoryPoolHandleVertexID,
    kIGMemoryPoolHandleRenderListID,
    kIGMemoryPoolHandleTextureID,
    kIGMemoryPoolHandleApplicationID,
    kIGMemoryPoolHandleWorldID,
    kIGMemoryPoolHandleActorID,
    kIGMemoryPoolHandleLevelID,
    kIGMemoryPoolHandleFrameID,
    kIGMemoryPoolHandlePhysicsID,
    kIGMemoryPoolHandleAIID,
    kIGMemoryPoolHandleDriverDataID,
    kIGMemoryPoolHandleClutID,
    kIGMemoryPoolHandleDMAID,
    kIGMemoryPoolHandleAudioID,
    kIGMemoryPoolHandleVideoID,
    kIGMemoryPoolHandleHandlesID,
    kIGMemoryPoolHandleImageID,
    kIGMemoryPoolHandleImageObjectID,
    kIGMemoryPoolHandleAttributeID,
    kIGMemoryPoolHandleNodeID,
    kIGMemoryPoolHandleUser0ID,
    kIGMemoryPoolHandleUser1ID,
    kIGMemoryPoolHandleUser2ID,
    kIGMemoryPoolHandleUser3ID,
    kIGMemoryPoolHandleUser4ID,
    kIGMemoryPoolHandleUser5ID,
    kIGMemoryPoolHandleUser6ID,
    kIGMemoryPoolHandleUser7ID,
    kIGMemoryPoolHandleUser8ID,
    kIGMemoryPoolHandleUser9ID,
    kIGMemoryPoolHandleUser10ID,
    kIGMemoryPoolHandleUser11ID,
    kIGMemoryPoolHandleUser12ID,
    kIGMemoryPoolHandleUser13ID,
    kIGMemoryPoolHandleUser14ID,
    kIGMemoryPoolHandleUser15ID,
    kIGMemoryPoolHandleMaxID
};

/* The same handles as objects, which the program constructs at start-up. */
struct igMemoryPoolHandle {
    int value;
    igMemoryPoolHandle(int v) : value(v) {}
    operator int() const { return value; }
};
extern "C" {
extern igMemoryPoolHandle kIGMemoryPoolHandleBootstrap;
extern igMemoryPoolHandle kIGMemoryPoolHandleDefault;
extern igMemoryPoolHandle kIGMemoryPoolHandleCurrent;
extern igMemoryPoolHandle kIGMemoryPoolHandleNonTracked;
extern igMemoryPoolHandle kIGMemoryPoolHandleSystem;
extern igMemoryPoolHandle kIGMemoryPoolHandleMetaData;
extern igMemoryPoolHandle kIGMemoryPoolHandleString;
extern igMemoryPoolHandle kIGMemoryPoolHandleFast;
extern igMemoryPoolHandle kIGMemoryPoolHandleList;
extern igMemoryPoolHandle kIGMemoryPoolHandleTemporary;
extern igMemoryPoolHandle kIGMemoryPoolHandleVertex;
extern igMemoryPoolHandle kIGMemoryPoolHandleRenderList;
extern igMemoryPoolHandle kIGMemoryPoolHandleTexture;
extern igMemoryPoolHandle kIGMemoryPoolHandleApplication;
extern igMemoryPoolHandle kIGMemoryPoolHandleWorld;
extern igMemoryPoolHandle kIGMemoryPoolHandleActor;
extern igMemoryPoolHandle kIGMemoryPoolHandleLevel;
extern igMemoryPoolHandle kIGMemoryPoolHandleFrame;
extern igMemoryPoolHandle kIGMemoryPoolHandlePhysics;
extern igMemoryPoolHandle kIGMemoryPoolHandleAI;
extern igMemoryPoolHandle kIGMemoryPoolHandleDriverData;
extern igMemoryPoolHandle kIGMemoryPoolHandleClut;
extern igMemoryPoolHandle kIGMemoryPoolHandleDMA;
extern igMemoryPoolHandle kIGMemoryPoolHandleAudio;
extern igMemoryPoolHandle kIGMemoryPoolHandleVideo;
extern igMemoryPoolHandle kIGMemoryPoolHandleHandles;
extern igMemoryPoolHandle kIGMemoryPoolHandleImage;
extern igMemoryPoolHandle kIGMemoryPoolHandleImageObject;
extern igMemoryPoolHandle kIGMemoryPoolHandleAttribute;
extern igMemoryPoolHandle kIGMemoryPoolHandleNode;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser0;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser1;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser2;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser3;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser4;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser5;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser6;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser7;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser8;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser9;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser10;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser11;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser12;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser13;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser14;
extern igMemoryPoolHandle kIGMemoryPoolHandleUser15;

extern bool g_useOwnerAllocator;

igMemoryPool *Memory_GetCurrentAllocator(void);
}

/* What the current memory pool context answers for a handle, a pool or a name (alchemy-kit_202309
 * igCore/igMemoryPoolContext.h). */
namespace Gap {
namespace Core {
igMemoryPool *igGetMemoryPool(int handle);
igMemoryPool *igGetMemoryPool(const char *name);
const char *igGetMemoryPoolName(int handle);
const char *igGetMemoryPoolName(igMemoryPool *pool);
int igGetMemoryPoolHandle(const char *name);
/* The statistics of a pool, of every pool for null; `label` heads them when it is not null. */
void igDisplayMemoryPoolStatistics(const char *label, igMemoryPool *memoryPool);
}
using Core::igGetMemoryPool;
using Core::igGetMemoryPoolName;
using Core::igGetMemoryPoolHandle;
using Core::igDisplayMemoryPoolStatistics;
}
using Gap::igGetMemoryPool;
using Gap::igGetMemoryPoolName;
using Gap::igGetMemoryPoolHandle;
using Gap::igDisplayMemoryPoolStatistics;

#endif
