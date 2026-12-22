#include "dw4/support/reflected.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/viewer/igViewerWrapper.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igOutput.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/support/softfloat.h"
#include "dw4/sony/sifdev.h"
#include <string.h>

#define RELEASE_SHIFTED(v) { igObject *t_ = (igObject *)(v); if (t_ != 0) { t_->release(); } }
struct Guard { ~Guard() { igReleaseAlchemy(); } };
/* The allocator a new pool comes from: the owner's, or the user-0 pool when the owner allocator is off. */
static inline int PoolAllocator(int owner) {
    if (g_useOwnerAllocator) return owner;
    else return ((int)igGetMemoryPool(kIGMemoryPoolHandleUser0));
}
/* Releases the object a slot holds, through the 64-bit masked count test; the slot is left as it was. */
static inline void ReleaseObject(igObject **slot) {
    igObject *o = slot[0];
    igObject::release(o);
}
/* Releases a reference to an interned string. */
static inline void ReleaseStringRef(char *string) {
    if (string != 0) {
        int *header = (int *)(string - 8);
        int count = ((int *)string)[-1] - 1;
        ((int *)string)[-1] = count;
        if (count == 0) {
            ((Gap::Core::igStringPoolContainer *)*header)->internalRelease((Gap::Core::igStringPoolItem *)header);
        }
    }
}

extern "C" { char *g_atstreamText; }
extern "C" { bool g_atstreamTextReady; }
extern "C" { bool g_atfilePrefixSet; }
extern "C" { bool g_atstreamFullReload = 1; }
extern "C" { bool g_startupFlagB = 1; }
/* The viewer application: the viewer setup (its window sits at +24), the repeat counts and model names of the
 * command line, the quit flag, the model files found on the disc and the loading message. */
struct Blk {
    Gap::Viewer::igViewerWrapper viewer;
    igSmartPointer<igObject> reservedA;
    igSmartPointer<igObject> reservedB;
    igSmartPointer<igIntList> repeatCounts;
    igSmartPointer<igStringRefList> modelNames;
    bool isFinished;
    igSmartPointer<igStringRefList> fileNames;
    igSmartPointer<igFolder> folder;
    igSmartPointer<igViewerLoadingFileMessage> loadingMessage;
    Blk();
    ~Blk();
};
extern "C" { Blk *g_activeApp; }
/* The manager when it is a viewer scene-info manager, else null. */
static inline igViewerSceneInfoManager *AsSceneInfoManager(igObject *manager) {
    if (manager != 0 && manager->isOfType(igViewerSceneInfoManager::getClassMeta()) != 0) return (igViewerSceneInfoManager *)manager; else return 0;
}
/* Defined below their first use. */
extern "C" {
void GameMain_ApplyIniText(void);
bool GameMain_SetAtfilePrefix(const char *path);
void GameMain_InitAtstream(void);
void GameMain_SetViewerFileLists(Blk *app, igStringRefList *modelNames, igIntList *repeatCounts);
void GameMain_RunGame(Blk *app);
void GameMain_RunBenchmark(Blk *app);
void GameMain_ReplaceSceneFile(Blk *app, const char *text, int fullReload);
void GameMain_ReloadScene(Blk *app);
void GameMain_ListIgbFiles(Blk *app);
void GameMain_ClearScene(Blk *app);
}

extern "C" void GameMain_RegisterEngineClasses(void) {
    igExternalImageEntry::arkRegister();
    igVirtualCFuncMetaField::arkRegister();
    igUnsignedShortArrayMetaField::arkRegister();
    igUnsignedLongArrayMetaField::arkRegister();
    igUnsignedIntArrayMetaField::arkRegister();
    igUnsignedCharArrayMetaField::arkRegister();
    igStringArrayMetaField::arkRegister();
    igShortArrayMetaField::arkRegister();
    igRawRefArrayMetaField::arkRegister();
    igObjectStringMap::arkRegister();
    igNamedObjectList::arkRegister();
    igObjectRefArrayMetaField::arkRegister();
    igNamedObjectInfo::arkRegister();
    igMemoryRefArrayMetaField::arkRegister();
    igMemoryFileEntryList::arkRegister();
    igLongArrayMetaField::arkRegister();
    igFloatArrayMetaField::arkRegister();
    igEnumArrayMetaField::arkRegister();
    igDoubleMetaField::arkRegister();
    igDoubleArrayMetaField::arkRegister();
    igDependencyMetaField::arkRegister();
    igPointerListList::arkRegister();
    igBoolArrayMetaField::arkRegister();
    igMemoryDescriptorMetaField::arkRegister();
    igRayIntersectionFunctionList::arkRegister();
    igExtendByRayFunctionList::arkRegister();
    igContainsRayFunctionList::arkRegister();
    igExtendByVecFunctionList::arkRegister();
    igContainsVecFunctionList::arkRegister();
    igEmptyFunctionList::arkRegister();
    igIsEmptyFunctionList::arkRegister();
    igTransformFunctionList::arkRegister();
    igGetCenterFunctionList::arkRegister();
    igIntersectionFunctionList::arkRegister();
    igExtendByFunctionList::arkRegister();
    igContainsFunctionList::arkRegister();
    igVec3fMetaField::arkRegister();
    igVec2fMetaField::arkRegister();
    igVec4fMetaField::arkRegister();
    igVec4ucMetaField::arkRegister();
    igMatrix44fMetaField::arkRegister();
    igTrackedElementMetaField::arkRegister();
    igImage::arkRegister();
    igViewportAttr::arkRegister();
    igTextureAttr::arkRegister();
    igImageMipMapList::arkRegister();
    igTextureStateAttr::arkRegister();
    igTextureMatrixStateAttr::arkRegister();
    igTextureFunctionAttr::arkRegister();
    igTextureBindAttr::arkRegister();
    igLightingStateAttr::arkRegister();
    igDepthWriteStateAttr::arkRegister();
    igCullFaceAttr::arkRegister();
    igBlendStateAttr::arkRegister();
    igBlendFunctionAttr::arkRegister();
    igAttrPool::arkRegister();
    igAttrListList::arkRegister();
    igAttrList::arkRegister();
    igAlphaStateAttr::arkRegister();
    igVec4fArrayMetaField::arkRegister();
    igTraversalFunctionList::arkRegister();
    igShaderInfo::arkRegister();
    igShaderFactoryList::arkRegister();
    igAnimation::arkRegister();
    igAnimationBindingList::arkRegister();
    igAnimationTrackList::arkRegister();
    igAnimationTransitionDefinitionList::arkRegister();
    igAnimationCombinerBoneInfoPool::arkRegister();
    igAnimationStatePool::arkRegister();
    igIniShaderFactory::arkRegister();
    igEnbayaContextPool::arkRegister();
    igClut::arkRegister();
    igAABox::arkRegister();
    igVertexArray1_1::arkRegister();
    igTextureList::arkRegister();
    igShadeModelAttr::arkRegister();
    igMaterialAttr::arkRegister();
    igGeometrySetAttr::arkRegister();
    igGeometryAttr1_5::arkRegister();
    igColorAttr::arkRegister();
    igNonRefCountedNodeList::arkRegister();
    igNodeList::arkRegister();
    igSwitch::arkRegister();
    igBitMask::arkRegister();
    igAttrSet::arkRegister();
    igGeometry::arkRegister();
    igSceneInfo::arkRegister();
    igGraphPathList::arkRegister();
    igTransform::arkRegister();
    igPrimLengthArray1_1::arkRegister();
    igIndexArray::arkRegister();
    igBoolList::arkRegister();
    igFloatList::arkRegister();
    igVertexBlendStateAttr::arkRegister();
    igSkin::arkRegister();
    igSkinList::arkRegister();
    igSkeletonBoneInfo::arkRegister();
    igSkeletonBoneInfoList::arkRegister();
    igSkeleton::arkRegister();
    igSkeletonList::arkRegister();
    igModelViewMatrixBoneSelectList::arkRegister();
    igAnimationBinding::arkRegister();
    igAnimationTrack::arkRegister();
    igActor::arkRegister();
    igAppearance::arkRegister();
    igAnimationDatabase::arkRegister();
    igAnimationList::arkRegister();
    igAppearanceList::arkRegister();
    igAnimationCombinerList::arkRegister();
    igAnimationCombiner::arkRegister();
    igAnimationCombinerBoneInfoListList::arkRegister();
    igAnimationCombinerBoneInfoList::arkRegister();
    igAnimationStateList::arkRegister();
    igAnimationModifierList::arkRegister();
    igEnbayaTransformSource::arkRegister();
    igEnbayaAnimationSource::arkRegister();
    igEnbayaAnimationState::arkRegister();
    igBlendMatrixSelect::arkRegister();
    igActorList::arkRegister();
    igProjectionMatrixAttr::arkRegister();
    igModelViewMatrixAttr::arkRegister();
    igFogStateAttr::arkRegister();
    igDepthStateAttr::arkRegister();
    igLongList::arkRegister();
    igVec3fList::arkRegister();
    igGroup::arkRegister();
    igTransformSequence1_5::arkRegister();
    igQuaternionfList::arkRegister();
    igAlphaFunctionAttr::arkRegister();
    igBillboard::arkRegister();
    igNormalizeNormalsStateAttr::arkRegister();
    igColorMaskAttr::arkRegister();
    igParticleFormat::arkRegister();
    igParticleAttr::arkRegister();
    igTextureUnloadAttr::arkRegister();
    igTextureMatrixAttr::arkRegister();
    igTextureCoordSourceAttr::arkRegister();
    igSetRenderDestinationAttr::arkRegister();
    igRenderDestinationAttr::arkRegister();
    igLightStateAttr::arkRegister();
    igLightAttr::arkRegister();
    igLightStateAttrList::arkRegister();
    igLightList::arkRegister();
    igFogAttr::arkRegister();
    igNonRefCountedAttrList::arkRegister();
    igCopyRenderDestinationAttr::arkRegister();
    igClearAttr::arkRegister();
    igProjectiveShadowShader::arkRegister();
    igLightStateSet::arkRegister();
    igLightSet::arkRegister();
    igTransformList::arkRegister();
    igGraphPath::arkRegister();
    igGeometryList::arkRegister();
    igCamera::arkRegister();
    igUnsignedShortList::arkRegister();
    igCompressedAnimationSequenceQS::arkRegister();
    igModelViewMatrixBoneSelect::arkRegister();
    igFloatListList::arkRegister();
    igTransformRecorder::arkRegister();
    igLod::arkRegister();
    igCommonTraversal::arkRegister();
}

extern "C" int main(int argc, char **argv) {
    int allocator;
    GameMain_ApplyIniText();
    GameMain_SetAtfilePrefix(argv[0]);
    g_igPsx2_useCdrom = 2;
    Gap::Core::igOutput::setUsePrintfForStandardOut(false);
    g_igPsx2_iopImagePath = "cdrom0:\\MODULES\\IOPRP280.IMG;1";
    g_igPsx2_resetIopServices = 1;
    g_startupFlagB = 0;
    igMemoryPoolContext::setBootstrapPoolPreSize(0x40000);
    igMemoryPoolContext::setSystemPoolPreSize(0x4000);
    igMemoryPoolContext::setMetaPoolPreSize(0xA0000);
    igMemoryPoolContext::setStringPoolPreSize(0x69000);
    igRefAlchemy();
    Guard guard;
    GameMain_InitAtstream();
    GameMain_RegisterEngineClasses();
    Gap::Insight::igCommandLine commandLine;
    commandLine.parse(argc, argv);
    allocator = PoolAllocator(((int)Memory_GetCurrentAllocator()));
    igVisualContext::setImageMemoryPool((igMemoryPool *)allocator);
    ReleaseObject((igObject **)&igEnbayaAnimationState::_contextPool.p);
    igEnbayaAnimationState::_contextPool.p = 0;
    igEnbayaAnimationState::_contextPool = igEnbayaContextPool::_instantiateRefFromPool((igMemoryPool *)PoolAllocator((int)Memory_GetCurrentAllocator()));
    igAnimationCombiner::boneInfoPool = igAnimationCombinerBoneInfoPool::_instantiateRefFromPool((igMemoryPool *)PoolAllocator((int)Memory_GetCurrentAllocator()));
    igAnimationCombiner::boneInfoPool->_resetMode = 0;
    igAnimationCombiner::statePool = igAnimationStatePool::_instantiateRefFromPool((igMemoryPool *)PoolAllocator((int)Memory_GetCurrentAllocator()));
    Blk app;
    GameMain_SetViewerFileLists(&app, commandLine.fileList, commandLine.instanceNumberList);
    if (Gap::Insight::igViewerDefaults::getInstance()->benchmark) GameMain_RunBenchmark(&app);
    else GameMain_RunGame(&app);
    Gap::Insight::igViewerDefaults::releaseInstance();
    return 0;
}

extern "C" const char *GameMain_GetIniText(void) {
    return "[CORE]\nintrinsicModulePath = MODULES\nsonyModulePath = MODULES\nuserFileIO = false\nscratchPoolSize = 0x4000\nmoveVTablesToScratchPad = 1\n[DISPLAY]\nsupportMultitap = PORT0\n[BECRUNTIME]\nAdxModulePath = /MODULES\n[MEMORYPOOLS]\nDefault     = POOL_DEFAULT\nDriverData  = POOL_DRIVERDATA\nRenderList  = POOL_RENDERLIST\nDMA         = POOL_DMA\nHandles     = POOL_HANDLES\n\nTemporary   = POOL_TEMPORARY\nLevel       = POOL_LEVEL\nAttribute   = POOL_ATTRIBUTE\nTexture     = POOL_TEXTURE\nImage       = POOL_IMAGE\nUser0       = POOL_USER0\nUser1       = POOL_USER1\n\nList        = POOL_LIST\nVertex      = POOL_VERTEX\nApplication = POOL_APPLICATION\nWorld       = POOL_WORLD\nActor       = POOL_ACTOR\nFrame       = POOL_FRAME\nPhysics     = POOL_PHYSICS\nAI          = POOL_AI\nClut        = POOL_CLUT\nAudio       = POOL_AUDIO\nVideo       = POOL_VIDEO\nImageObject = POOL_IMAGEOBJECT\nNode        = POOL_NODE\n\n[POOL_DEFAULT]\nSize = 5951424\n[POOL_DRIVERDATA]\nSize = 32768\n[POOL_RENDERLIST]\nSize = 4718592\n[POOL_DMA]\nSize = 1585152\n[POOL_HANDLES]\nSize = 262144\n[POOL_TEMPORARY]\nAliasedTo = Default\n[POOL_LEVEL]\nAliasedTo = Default\n[POOL_ATTRIBUTE]\nAliasedTo = Default\n[POOL_TEXTURE]\nAliasedTo = User1\n[POOL_IMAGE]\nAliasedTo = User1\n[POOL_USER0]\nAliasedTo = Default\n[POOL_USER1]\nSize = 10485760\n[POOL_LIST]\nAliasedTo = Default\n[POOL_VERTEX]\nAliasedTo = Default\n[POOL_APPLICATION]\nAliasedTo = Default\n[POOL_WORLD]\nAliasedTo = Default\n[POOL_ACTOR]\nAliasedTo = Default\n[POOL_FRAME]\nAliasedTo = Default\n[POOL_PHYSICS]\nAliasedTo = Default\n[POOL_AI]\nAliasedTo = Default\n[POOL_CLUT]\nAliasedTo = Default\n[POOL_AUDIO]\nAliasedTo = Default\n[POOL_VIDEO]\nAliasedTo = Default\n[POOL_IMAGEOBJECT]\nAliasedTo = Default\n[POOL_NODE]\nAliasedTo = Default\n";
}

void GameMain_ApplyIniText(void) {
    const char *iniText;

    iniText = GameMain_GetIniText();
    if (iniText != 0) {
        igSetAlchemyIniContents(iniText);
    }
}

extern "C" void *GameMain_AtstreamThread(void *argument) {
    struct { int len; int type; } hdr;
    char *buf;
    int h;

    buf = (char *)Gap::Core::igSystemMalloc(0x200);
    while (1) {
        h = sceOpen("atstream:!-5150", 3);
        if (sceRead(h, &hdr, 8) < 0) {
            sceClose(h);
            continue;
        }
        if (hdr.type == 0) {
            sceClose(h);
            continue;
        }
        if (hdr.len > 0) {
            sceRead(h, buf, hdr.len);
        }
        if (hdr.type == 1) {
            g_atstreamText = buf;
            buf[hdr.len] = 0;
            g_atstreamTextReady = 1;
        }
        hdr.len = 0;
        hdr.type = 0;
        sceWrite(h, "a", 2);
        sceClose(h);
    }
}

extern "C" void GameMain_StartAtstreamThread(void) {
    igThread *thread = igThread::_instantiateFromPool(0);
    thread->createStack(0x2000);
    thread->setFunction(&GameMain_AtstreamThread);
    thread->setPriority(igThread::kLast);
    thread->activate();
}

bool GameMain_SetAtfilePrefix(const char *path) {
    return g_atfilePrefixSet = igPsx2_SetAtfilePrefix(path) == g_resultSuccess;
}

void GameMain_InitAtstream(void) {
    if (g_atfilePrefixSet != 0) {
        GameMain_StartAtstreamThread();
    }
}

extern "C" void GameMain_PollAtstream(Blk *app, int idle) {
    if (g_atfilePrefixSet != 0) {
        if (idle != 0) {
            igThreadManager::getThreadManager()->_threadList->get(0)->internalSleep(1000000);
        }
        if (g_atstreamTextReady != false) {
            GameMain_ReplaceSceneFile(app, (const char *)g_atstreamText, g_atstreamFullReload);
            g_atstreamFullReload = 0;
            g_atstreamTextReady = false;
        }
    }
}

void GameMain_ReplaceSceneFile(Blk *app, const char *text, int fullReload) {
    app->modelNames = igStringRefList::_instantiateRef();
    app->modelNames->append(text);
    app->repeatCounts = igIntList::_instantiateRef();
    app->repeatCounts->append(1);
    GameMain_ReloadScene(app);
    if (fullReload != 0) {
        app->viewer.resetParams();
    }
}

extern "C" void GameMain_LoadScene(Blk *app) {
    /* Retail reads the list and does nothing with it. */
    if (app->modelNames.p) return;
}

void GameMain_SetViewerFileLists(Blk *app, igStringRefList *modelNames, igIntList *repeatCounts) {
    app->modelNames = modelNames;
    app->repeatCounts = repeatCounts;
}

static inline int *internString(const char *s) {
    return (int *)Gap::Core::igInternalStringPool::getDefault()->setString(s);
}

static inline void setFolderName(igFolder *folder, const char *name) {
    int *s = internString(name);
    releaseString(folder->_folderName);
    folder->_folderName.p = (char *)s;
}

Blk::Blk()
    : viewer(igInsightCore::createWindow(0)), reservedA(0, kRetainReference), reservedB(0, kRetainReference), repeatCounts(0, kRetainReference),
      modelNames(0, kRetainReference), isFinished(false), fileNames(0, kRetainReference), folder(igFolder::_instantiateRef()),
      loadingMessage(igViewerLoadingFileMessage::_instantiateRef()) {
    setFolderName(folder, "cdrom0:");
    GameMain_ListIgbFiles(this);
}

Blk::~Blk() {
}

void GameMain_ReloadScene(Blk *app) {
    GameMain_ClearScene(app);
    GameMain_LoadScene(app);
}

void GameMain_RunGame(Blk *app) {
    beSystem *system;
    int nextStage;
    igVec4f clearColor;
    if (app->viewer._window.p != 0) {
        g_activeApp = app;
        {
            Gap::Insight::igViewerDefaults *options = Gap::Insight::igViewerDefaults::getInstance();
            options->optimizeTextures = false;
            options->showLogo = false;
            options->showNormals = false;
            options->clearColor = igVec4f(0.1f, 0.1f, 0.1f, 1.0f);
            options->autoSceneLights = false;
            options->sceneLights = true;
            options->alphaTest = true;
        }
        Gap::Insight::igViewerDefaults::releaseInstance();
        CollisionLibrary_RegisterClasses();
        SceneSearchLibrary_RegisterClasses();
        AdxMovieLibrary_RegisterClasses();
        BecLibrary_RegisterClasses();
        LuaAPI_RegisterClasses();
        NdmwLibrary_RegisterClasses();
        app->viewer.initializeDrawing();
        GameMain_LoadScene(app);
        app->viewer.resetParams();
        system = (beSystem *)app->viewer._insight.p->getManagerByType(beSystem::getClassMeta());
        {
            nextStage = (int)Gap::Core::igInternalStringPool::getDefault()->setString("ndmw.igb");
            ReleaseStringRef(system->_nextStage.p);
            system->_nextStage.p = (char *)nextStage;
        }
        {
            igVisualContext *context = app->viewer._window.p->getVisualContext();
            clearColor.vec[0] = 0.0f;
            clearColor.vec[3] = 1.0f;
            clearColor.vec[1] = 0.0f;
            clearColor.vec[2] = 0.0f;
            context->setClearColor(clearColor);
        }
        while (app->isFinished == 0 && system->_isShutDown == 0) {
            while (app->isFinished == 0 && system->_isStageLoop != 0) {
                igInsightCore *core = app->viewer._insight.p;
                int idle = ((core->_frameTime >= 0xFE502B)) & 0xFF;
                if (core->_frames % 15 != 0) {
                    idle = 0;
                }
                GameMain_PollAtstream(app, idle);
                if (!app->viewer.handleEvents()) break;
                app->viewer.drawFrame();
            }
            if (system->_nextStage == 0) break;
            GameMain_ClearScene(app);
            system->_isStageLoop = 1;
        }
        GameMain_ClearScene(app);
        app->viewer.terminateDrawing();
        g_activeApp = 0;
    }
}

void GameMain_RunBenchmark(Blk *app) {
    int skipFrames;
    float framesPerSecond;
    int result;
    int i;
    int frames;
    igViewerParameters *parameters;
    int step;
    if (app->viewer._window.p != 0) {
        CollisionLibrary_RegisterClasses();
        SceneSearchLibrary_RegisterClasses();
        app->viewer.initializeDrawing();
        GameMain_LoadScene(app);
        app->viewer.resetParams();
        parameters = app->viewer._sceneInfoManager.p->_parameters.p;
        parameters->_showGui = 0;
        igNotifyEvent showGui(igViewerParameters::k_showGui);
        parameters->notifyAllViews(showGui);
        parameters->_showBoundingBox = 0;
        igNotifyEvent showBoundingBox(igViewerParameters::k_showBoundingBox);
        parameters->notifyAllViews(showBoundingBox);
        parameters->_showNormals = 0;
        igNotifyEvent showNormals(igViewerParameters::k_showNormals);
        parameters->notifyAllViews(showNormals);
        Gap::Insight::igViewerDefaults *defaults = Gap::Insight::igViewerDefaults::getInstance();
        skipFrames = defaults->benchmarkSkipFrames;
        if (skipFrames < 0) skipFrames = 0;
        frames = defaults->benchmarkFrames;
        if (frames < 0) frames = 0;
        Gap::Insight::igViewerDefaults::releaseInstance();
        app->viewer.handleEvents();
        step = 0;
        if (0 < skipFrames) {
            do {
                app->viewer.drawFrame();
                step++;
            } while (step < skipFrames);
        }
        app->viewer.handleEvents();
        igSmartPointer<igTimer> timer(igTimer::_instantiateRef());
        timer->resetAndStart();
        i = 0;
        if (0 < frames - 1) {
            do {
                app->viewer.drawFrame();
                i++;
            } while (i < frames - 1);
        }
        parameters->_flushFrames = 1;
        igNotifyEvent flushFrames(igViewerParameters::k_flushFrames);
        parameters->notifyAllViews(flushFrames);
        app->viewer.drawFrame();
        timer->stop();
        framesPerSecond = (1e9f * (float)frames) / (float)timer->getTimeAsLong();
        IG_REPORT_ALWAYS(INFO, ("average frame rate over %d frames : %f fps", frames, fptodp(framesPerSecond)));
        app->viewer.terminateDrawing();
    }
}

void GameMain_ListIgbFiles(Blk *app) {
    char buf[256];
    app->fileNames = app->folder.p->getFilesAndSubFolders();
    if (app->fileNames) {
        for (int i = app->fileNames->getCount() - 1; i >= 0; i--) {
            igStringRef name = app->fileNames->get(i);
            strcpy(buf, name);
            buf[strlen(buf) - 2] = 0;
            name = buf;
            app->fileNames->set(i, name);
        }
        if (app->fileNames) {
            for (int i = app->fileNames->getCount() - 1; i >= 0; i--) {
                igStringRef name = app->fileNames->get(i);
                if (!igStringObj::checkFileExtension(name.p, "igb")) {
                    app->fileNames->remove(i);
                }
            }
        }
    }
}

extern "C" igSmartPointer<igStringRefList> igFolder_ListEntries(void) {
    return igSmartPointer<igStringRefList>(0, kRetainReference);
}

void GameMain_ClearScene(Blk *app) {
    igMemoryPool *userPool;
    igMemoryPool *allocator;
    igViewerSceneInfoManager *sceneInfo;
    app->viewer.removeAllInfos();
    sceneInfo = AsSceneInfoManager(app->viewer._insight.p->getManagerByType(igViewerSceneInfoManager::getClassMeta()));
    sceneInfo->_viewerRenderer->_sceneTraversal->reset();
    app->viewer._insight.p->_visualContext->reset();
    RELEASE_SHIFTED(igEnbayaAnimationState::_contextPool.p);
    igEnbayaAnimationState::_contextPool.p = 0;
    { igMemoryPool *current = Memory_GetCurrentAllocator(); allocator = g_useOwnerAllocator != 0 ? current : igGetMemoryPool(kIGMemoryPoolHandleUser0); }
    igEnbayaAnimationState::_contextPool = igEnbayaContextPool::_instantiateRefFromPool(allocator);
    { igMemoryPool *current = Memory_GetCurrentAllocator(); allocator = g_useOwnerAllocator != 0 ? current : igGetMemoryPool(kIGMemoryPoolHandleUser0); }
    igAnimationCombiner::boneInfoPool = igAnimationCombinerBoneInfoPool::_instantiateRefFromPool(allocator);
    igAnimationCombiner::boneInfoPool->_resetMode = 0;
    { igMemoryPool *current = Memory_GetCurrentAllocator(); allocator = g_useOwnerAllocator != 0 ? current : igGetMemoryPool(kIGMemoryPoolHandleUser0); }
    igAnimationCombiner::statePool = igAnimationStatePool::_instantiateRefFromPool(allocator);
    { igMemoryPool *current = Memory_GetCurrentAllocator(); userPool = g_useOwnerAllocator != 0 ? current : igGetMemoryPool(kIGMemoryPoolHandleUser1); }
    if (userPool != 0) {
        userPool->trim(0);
    }
}
