#include "dw4/attrs/igAlphaFunctionAttr.h"
#include "dw4/attrs/igAttrPool.h"
#include "dw4/attrs/igBlendFunctionAttr.h"
#include "dw4/attrs/igBlendStateAttr.h"
#include "dw4/attrs/igClearAttr.h"
#include "dw4/attrs/igColorMaskAttr.h"
#include "dw4/attrs/igDepthStateAttr.h"
#include "dw4/attrs/igFogAttr.h"
#include "dw4/attrs/igFogStateAttr.h"
#include "dw4/attrs/igGeometryAttr1_5.h"
#include "dw4/attrs/igGeometrySetAttr.h"
#include "dw4/attrs/igMaterialAttr.h"
#include "dw4/attrs/igParticleAttr.h"
#include "dw4/attrs/igTextureCoordSourceAttr.h"
#include "dw4/attrs/igTextureFunctionAttr.h"
#include "dw4/attrs/igTextureMatrixStateAttr.h"
#include "dw4/attrs/igTextureStateAttr.h"
#include "dw4/attrs/igVertexBlendStateAttr.h"
#include "dw4/core/igBoolArrayMetaField.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igDependencyMetaField.h"
#include "dw4/core/igDoubleArrayMetaField.h"
#include "dw4/core/igEnumArrayMetaField.h"
#include "dw4/core/igFloatArrayMetaField.h"
#include "dw4/core/igFloatListList.h"
#include "dw4/core/igFolder.h"
#include "dw4/core/igLongArrayMetaField.h"
#include "dw4/core/igMemoryDescriptorMetaField.h"
#include "dw4/core/igMemoryFileEntryList.h"
#include "dw4/core/igMemoryRefArrayMetaField.h"
#include "dw4/core/igNamedObjectInfo.h"
#include "dw4/core/igNonRefCountedThreadList.h"
#include "dw4/core/igObjectRefArrayMetaField.h"
#include "dw4/core/igRawRefArrayMetaField.h"
#include "dw4/core/igShortArrayMetaField.h"
#include "dw4/core/igStringArrayMetaField.h"
#include "dw4/core/igThreadManager.h"
#include "dw4/core/igUnsignedCharArrayMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/core/igUnsignedLongArrayMetaField.h"
#include "dw4/core/igUnsignedShortArrayMetaField.h"
#include "dw4/core/igVirtualCFuncMetaField.h"
#include "dw4/game/beSystem.h"
#include "dw4/gfx/igExternalImageEntry.h"
#include "dw4/gfx/igPrimLengthArray1_1.h"
#include "dw4/gfx/igTrackedElementMetaField.h"
#include "dw4/gfx/igVertexArray1_1.h"
#include "dw4/maths/igContainsFunctionList.h"
#include "dw4/maths/igContainsRayFunctionList.h"
#include "dw4/maths/igContainsVecFunctionList.h"
#include "dw4/maths/igEmptyFunctionList.h"
#include "dw4/maths/igExtendByFunctionList.h"
#include "dw4/maths/igExtendByRayFunctionList.h"
#include "dw4/maths/igExtendByVecFunctionList.h"
#include "dw4/maths/igGetCenterFunctionList.h"
#include "dw4/maths/igIntersectionFunctionList.h"
#include "dw4/maths/igIsEmptyFunctionList.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igRayIntersectionFunctionList.h"
#include "dw4/maths/igTransformFunctionList.h"
#include "dw4/maths/igVec2fMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/maths/igVec4fArrayMetaField.h"
#include "dw4/maths/igVec4ucMetaField.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfoPool.h"
#include "dw4/scenegraph/igAnimationStatePool.h"
#include "dw4/scenegraph/igBillboard.h"
#include "dw4/scenegraph/igBlendMatrixSelect.h"
#include "dw4/scenegraph/igCamera.h"
#include "dw4/scenegraph/igCompressedAnimationSequenceQS.h"
#include "dw4/scenegraph/igEnbayaAnimationState.h"
#include "dw4/scenegraph/igEnbayaContextPool.h"
#include "dw4/scenegraph/igEnbayaTransformSource.h"
#include "dw4/scenegraph/igGeometryList.h"
#include "dw4/scenegraph/igIniShaderFactory.h"
#include "dw4/scenegraph/igLightStateSet.h"
#include "dw4/scenegraph/igLod.h"
#include "dw4/scenegraph/igProjectiveShadowShader.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/scenegraph/igShaderInfo.h"
#include "dw4/scenegraph/igSwitch.h"
#include "dw4/scenegraph/igTransformList.h"
#include "dw4/scenegraph/igTransformRecorder.h"
#include "dw4/scenegraph/igTransformSequence1_5.h"
#include "dw4/viewer/igViewerLoadingFileMessage.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/viewer/igViewerWrapper.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igOutput.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringRef.h"
#include "dw4/support/softfloat.h"
#include "dw4/sony/sifdev.h"
#include "dw4/game/country.h"
#include "dw4/sony/libscf.h"
#include <string.h>

/* The pool the start code makes its objects in: the current one, or the one `handle` names. */
static inline igMemoryPool *currentPool(const igMemoryPoolHandle &handle) {
    igMemoryPool *current = Memory_GetCurrentAllocator();
    return g_useOwnerAllocator ? current : igGetMemoryPool(handle);
}

/* Holds a reference to the engine for as long as it lives. */
class igAlchemy {
public:
    igAlchemy() { igRefAlchemy(); }
    ~igAlchemy() { igReleaseAlchemy(); }
};

extern "C" {
char *g_atstreamText;
bool g_atstreamTextReady;
bool g_atfilePrefixSet;
bool g_atstreamFullReload = 1;
bool g_unreadStartupFlag = 1; /* main clears it, nothing reads it */
}

namespace Gap {
namespace Viewer {

/* Insight as an application of its own, here with the game's libraries and its stage loop added. */
class igStandaloneViewer {
protected:
    igViewerWrapper _viewer;
    igSmartPointer<Gui::igBoxComponent> _fileMenu;
    igSmartPointer<Gui::igBoxComponent> _loadMenu;
    igSmartPointer<igIntList> _instanceNumberList;
    igSmartPointer<igStringRefList> _fileList;
    bool _done;
    igSmartPointer<igStringRefList> _loadableFiles;
    igSmartPointer<igFolder> _applicationFolder;
    igSmartPointer<igViewerLoadingFileMessage> _loadingFile;

public:
    igStandaloneViewer();
    ~igStandaloneViewer();
    void runBench();
    void run();
    void reload();
    void loadFile(const char *file, bool resetParams);
    void setInitialFiles(igStringRefList *fileList, igIntList *instanceNumberList);
    /* Loads the scene the host sent through atstream, if one has arrived; `idle` first yields to its thread. */
    void autoReload(bool idle);

private:
    void findLoadableFiles();
    void loadInitialFiles();
    void clearScene();
};

static igStandaloneViewer *globalViewer;
}
}
using Gap::Viewer::igStandaloneViewer;

/* Defined below their first use. */
extern "C" {
void GameMain_ApplyIniText(void);
bool GameMain_SetAtfilePrefix(const char *path);
void GameMain_InitAtstream(void);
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
    GameMain_ApplyIniText();
    GameMain_SetAtfilePrefix(argv[0]);
    g_igPsx2_useCdrom = 2; /* from a DVD; 1 would be a CD */
    Gap::Core::igOutput::setUsePrintfForStandardOut(false);
    g_igPsx2_iopImagePath = "cdrom0:\\MODULES\\IOPRP280.IMG;1";
    g_igPsx2_resetIopServices = 1;
    g_unreadStartupFlag = 0;
    /* How large the engine's own pools are made at once, in bytes. */
    igMemoryPoolContext::setBootstrapPoolPreSize(0x40000);
    igMemoryPoolContext::setSystemPoolPreSize(0x4000);
    igMemoryPoolContext::setMetaPoolPreSize(0xA0000);
    igMemoryPoolContext::setStringPoolPreSize(0x69000);
    igAlchemy alchemy;
    GameMain_InitAtstream();
    GameMain_RegisterEngineClasses();
    Gap::Insight::igCommandLine commandLine;
    commandLine.parse(argc, argv);
    igVisualContext::setImageMemoryPoolDefault(currentPool(kIGMemoryPoolHandleUser0));
    igEnbayaAnimationState::_contextPool = 0;
    igEnbayaAnimationState::_contextPool = igEnbayaContextPool::_instantiateRefFromPool(currentPool(kIGMemoryPoolHandleUser0));
    igAnimationCombiner::boneInfoPool = igAnimationCombinerBoneInfoPool::_instantiateRefFromPool(currentPool(kIGMemoryPoolHandleUser0));
    igAnimationCombiner::boneInfoPool->_resetMode = 0;
    igAnimationCombiner::statePool = igAnimationStatePool::_instantiateRefFromPool(currentPool(kIGMemoryPoolHandleUser0));
    igStandaloneViewer viewer;
    viewer.setInitialFiles(commandLine.fileList, commandLine.instanceNumberList);
    if (Gap::Insight::igViewerDefaults::getInstance()->benchmark) viewer.runBench();
    else viewer.run();
    Gap::Insight::igViewerDefaults::releaseInstance();
    return 0;
}

/* The lines of the start-up registry that differ between the versions: the size of the PAL picture, and the engine's
 * file driver for the disc, which the Japanese version leaves at its default. */
#if VERSION >= VERSION_EUR
#define REGISTRY_DISPLAY "[INSIGHT]\npalVideoMode=true\nwidth = 640\nheight = 512\n"
#else
#define REGISTRY_DISPLAY ""
#endif
#if VERSION >= VERSION_USA
#define REGISTRY_FILE_IO "userFileIO = false\n"
#else
#define REGISTRY_FILE_IO ""
#endif

extern "C" const char *GameMain_GetIniText(void) {
    return REGISTRY_DISPLAY "[CORE]\nintrinsicModulePath = MODULES\nsonyModulePath = MODULES\n" REGISTRY_FILE_IO "scratchPoolSize = 0x4000\nmoveVTablesToScratchPad = 1\n[DISPLAY]\nsupportMultitap = PORT0\n[BECRUNTIME]\nAdxModulePath = /MODULES\n[MEMORYPOOLS]\nDefault     = POOL_DEFAULT\nDriverData  = POOL_DRIVERDATA\nRenderList  = POOL_RENDERLIST\nDMA         = POOL_DMA\nHandles     = POOL_HANDLES\n\nTemporary   = POOL_TEMPORARY\nLevel       = POOL_LEVEL\nAttribute   = POOL_ATTRIBUTE\nTexture     = POOL_TEXTURE\nImage       = POOL_IMAGE\nUser0       = POOL_USER0\nUser1       = POOL_USER1\n\nList        = POOL_LIST\nVertex      = POOL_VERTEX\nApplication = POOL_APPLICATION\nWorld       = POOL_WORLD\nActor       = POOL_ACTOR\nFrame       = POOL_FRAME\nPhysics     = POOL_PHYSICS\nAI          = POOL_AI\nClut        = POOL_CLUT\nAudio       = POOL_AUDIO\nVideo       = POOL_VIDEO\nImageObject = POOL_IMAGEOBJECT\nNode        = POOL_NODE\n\n[POOL_DEFAULT]\nSize = 5951424\n[POOL_DRIVERDATA]\nSize = 32768\n[POOL_RENDERLIST]\nSize = 4718592\n[POOL_DMA]\nSize = 1585152\n[POOL_HANDLES]\nSize = 262144\n[POOL_TEMPORARY]\nAliasedTo = Default\n[POOL_LEVEL]\nAliasedTo = Default\n[POOL_ATTRIBUTE]\nAliasedTo = Default\n[POOL_TEXTURE]\nAliasedTo = User1\n[POOL_IMAGE]\nAliasedTo = User1\n[POOL_USER0]\nAliasedTo = Default\n[POOL_USER1]\nSize = 10485760\n[POOL_LIST]\nAliasedTo = Default\n[POOL_VERTEX]\nAliasedTo = Default\n[POOL_APPLICATION]\nAliasedTo = Default\n[POOL_WORLD]\nAliasedTo = Default\n[POOL_ACTOR]\nAliasedTo = Default\n[POOL_FRAME]\nAliasedTo = Default\n[POOL_PHYSICS]\nAliasedTo = Default\n[POOL_AI]\nAliasedTo = Default\n[POOL_CLUT]\nAliasedTo = Default\n[POOL_AUDIO]\nAliasedTo = Default\n[POOL_VIDEO]\nAliasedTo = Default\n[POOL_IMAGEOBJECT]\nAliasedTo = Default\n[POOL_NODE]\nAliasedTo = Default\n";
}

void GameMain_ApplyIniText(void) {

    const char *iniText = GameMain_GetIniText();
    if (iniText != 0) {
        igSetAlchemyIniContents(iniText);
    }
}

/* In nanoseconds, as threads sleep and the insight measures its frames; and how many frames lie between two times that autoReload may sleep. */
enum { ONE_MILLISECOND = 1000000, ONE_FRAME = 16666667, RELOAD_FRAMES = 15 };

/* What the debugger on the development computer sends over its stream device: a length and a kind, then the data. */
enum { ATSTREAM_TEXT = 1 };
enum { ATSTREAM_BUFFER = 0x200 };
/* What it gets back, with the zero at the end. */
#define ATSTREAM_ANSWER "a"

/* Waits for ever for messages of the development computer. A text is kept in g_atstreamText for the game to take. A message is
 * answered, unless its kind is 0. */
extern "C" void *GameMain_AtstreamThread(void *argument) {
    struct { int length; int kind; } header;
    char *buf;
    int stream;

    buf = (char *)Gap::Core::igSystemMalloc(ATSTREAM_BUFFER);
    while (1) {
        stream = sceOpen("atstream:!-5150", SCE_RDWR);
        if (sceRead(stream, &header, sizeof(header)) < 0) {
            sceClose(stream);
            continue;
        }
        if (header.kind == 0) {
            sceClose(stream);
            continue;
        }
        if (header.length > 0) {
            sceRead(stream, buf, header.length);
        }
        if (header.kind == ATSTREAM_TEXT) {
            g_atstreamText = buf;
            buf[header.length] = 0;
            g_atstreamTextReady = 1;
        }
        header.length = 0;
        header.kind = 0;
        sceWrite(stream, ATSTREAM_ANSWER, sizeof(ATSTREAM_ANSWER));
        sceClose(stream);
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
    if (g_atfilePrefixSet) {
        GameMain_StartAtstreamThread();
    }
}

namespace Gap {
namespace Viewer {

/* While a debugger is there: gives the thread that waits for the development computer a millisecond, when the caller says so, and loads the
 * file whose name has come in. */
void igStandaloneViewer::autoReload(bool idle) {
    if (g_atfilePrefixSet) {
        if (idle) {
            igThreadManager::getThreadManager()->_threadList->get(0)->internalSleep(ONE_MILLISECOND);
        }
        if (g_atstreamTextReady) {
            loadFile(g_atstreamText, g_atstreamFullReload);
            g_atstreamFullReload = 0;
            g_atstreamTextReady = false;
        }
    }
}

void igStandaloneViewer::loadFile(const char *file, bool resetParams) {
    _fileList = igStringRefList::_instantiateRef();
    _fileList->append(file);
    _instanceNumberList = igIntList::_instantiateRef();
    _instanceNumberList->append(1);
    reload();
    if (resetParams) _viewer.resetParams();
}

/* The game loads its stages itself; of the viewer's loading only the test is left. */
void igStandaloneViewer::loadInitialFiles() {
    if (!_fileList) return;
}

void igStandaloneViewer::setInitialFiles(igStringRefList *fileList, igIntList *instanceNumberList) {
    _fileList = fileList;
    _instanceNumberList = instanceNumberList;
}

igStandaloneViewer::igStandaloneViewer()
    : _viewer(igInsightCore::createWindow(0)), _fileMenu(0), _loadMenu(0),
      _instanceNumberList(0), _fileList(0), _done(false), _loadableFiles(0),
      _applicationFolder(igFolder::_instantiateRef()), _loadingFile(igViewerLoadingFileMessage::_instantiateRef()) {
    _applicationFolder->setFolderName("cdrom0:");
    findLoadableFiles();
}

igStandaloneViewer::~igStandaloneViewer() {
}

void igStandaloneViewer::reload() {
    clearScene();
    loadInitialFiles();
}

void igStandaloneViewer::run() {
    if (_viewer._window == 0) return;
    globalViewer = this;
    Gap::Insight::igViewerDefaults *defaults = Gap::Insight::igViewerDefaults::getInstance();
    defaults->optimizeTextures = false;
    defaults->showLogo = false;
    defaults->showNormals = false;
    defaults->clearColor = igVec4f(0.1f, 0.1f, 0.1f, 1.0f);
    defaults->autoSceneLights = false;
    defaults->sceneLights = true;
    defaults->alphaTest = true;
    Gap::Insight::igViewerDefaults::releaseInstance();
    libIGCollision_arkRegister();
    libIGSceneSearch_arkRegister();
    libAdxMovie_arkRegister();
    libBec_arkRegister();
    LuaAPI_RegisterClasses();
    libNdmw_arkRegister();
#if VERSION >= VERSION_EUR
    /* The game has no French texts: a French console gets the English ones. */
    switch (sceScfGetLanguage()) {
    default:
    case SCE_FRENCH_LANGUAGE:
    case SCE_ENGLISH_LANGUAGE: Bec::g_country = Bec::COUNTRY_ENGLAND; break;
    case SCE_SPANISH_LANGUAGE: Bec::g_country = Bec::COUNTRY_SPAIN; break;
    case SCE_GERMAN_LANGUAGE: Bec::g_country = Bec::COUNTRY_GERMANY; break;
    case SCE_ITALIAN_LANGUAGE: Bec::g_country = Bec::COUNTRY_ITALY; break;
    }
#endif
    _viewer.initializeDrawing();
    loadInitialFiles();
    _viewer.resetParams();
    beSystem *system = (beSystem *)_viewer._insight->getManagerByType(beSystem::getClassMeta());
    system->_nextStage = "ndmw.igb";
    igVisualContext *context = _viewer._window->getVisualContext();
    context->setClearColor(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    while (!_done && !system->_isShutDown) {
        while (!_done && system->_isStageLoop) {
            bool idle = _viewer._insight->_frameTime >= ONE_FRAME;
            if (_viewer._insight->getFrames() % RELOAD_FRAMES != 0) idle = false;
            autoReload(idle);
            if (!_viewer.handleEvents()) break;
            _viewer.drawFrame();
        }
        if (system->_nextStage == 0) break;
        clearScene();
        system->_isStageLoop = 1;
    }
    clearScene();
    _viewer.terminateDrawing();
    globalViewer = 0;
}

/* Draws a number of frames and reports how many the machine makes a second. */
void igStandaloneViewer::runBench() {
    if (_viewer._window == 0) return;
    libIGCollision_arkRegister();
    libIGSceneSearch_arkRegister();
    _viewer.initializeDrawing();
    loadInitialFiles();
    _viewer.resetParams();
    igViewerParameters *parameters = _viewer._sceneInfoManager->_parameters;
    parameters->_showGui = 0;
    parameters->notifyAllViews(igViewerParameters::k_showGui);
    parameters->_showBoundingBox = 0;
    parameters->notifyAllViews(igViewerParameters::k_showBoundingBox);
    parameters->_showNormals = 0;
    parameters->notifyAllViews(igViewerParameters::k_showNormals);
    Gap::Insight::igViewerDefaults *defaults = Gap::Insight::igViewerDefaults::getInstance();
    int skipCount = defaults->benchmarkSkipFrames;
    if (skipCount < 0) skipCount = 0;
    int count = defaults->benchmarkFrames;
    if (count < 0) count = 0;
    Gap::Insight::igViewerDefaults::releaseInstance();
    _viewer.handleEvents();
    int i;
    for (i = 0; i < skipCount; i++) _viewer.drawFrame();
    _viewer.handleEvents();
    igSmartPointer<igTimer> timer = igTimer::_instantiateRef();
    timer->resetAndStart();
    for (i = 0; i < count - 1; i++) _viewer.drawFrame();
    parameters->_flushFrames = 1;
    parameters->notifyAllViews(igViewerParameters::k_flushFrames);
    _viewer.drawFrame();
    timer->stop();
    float fps = 1e9f * (float)count / (float)timer->getTimeAsLong();
    IG_REPORT_ALWAYS(INFO, ("average frame rate over %d frames : %f fps", count, fptodp(fps)));
    _viewer.terminateDrawing();
}

/* The disc's file names carry a version, ";1": the names are taken without it and only the scenes kept. */
void igStandaloneViewer::findLoadableFiles() {
    char fileName[256];
    _loadableFiles = _applicationFolder->getFilesAndSubFolders();
    if (_loadableFiles) {
        for (int i = _loadableFiles->getCount() - 1; i >= 0; i--) {
            igStringRef name = _loadableFiles->get(i);
            strcpy(fileName, name);
            fileName[strlen(fileName) - 2] = 0;
            name = fileName;
            _loadableFiles->set(i, name);
        }
        if (_loadableFiles) {
            for (int i = _loadableFiles->getCount() - 1; i >= 0; i--) {
                igStringRef name = _loadableFiles->get(i);
                if (!igStringObj::checkFileExtension(name, "igb")) _loadableFiles->remove(i);
            }
        }
    }
}

/* Drops the scene with everything that holds memory of it, so that the next stage starts from empty pools. */
void igStandaloneViewer::clearScene() {
    _viewer.removeAllInfos();
    igViewerSceneInfoManager *manager = igViewerSceneInfoManager::dynamicCast(_viewer._insight->getManagerByType(igViewerSceneInfoManager::getClassMeta()));
    manager->_viewerRenderer->_sceneTraversal->reset();
    _viewer._insight->_visualContext->reset();
    igEnbayaAnimationState::_contextPool = 0;
    igEnbayaAnimationState::_contextPool = igEnbayaContextPool::_instantiateRefFromPool(currentPool(kIGMemoryPoolHandleUser0));
    igAnimationCombiner::boneInfoPool = igAnimationCombinerBoneInfoPool::_instantiateRefFromPool(currentPool(kIGMemoryPoolHandleUser0));
    igAnimationCombiner::boneInfoPool->_resetMode = 0;
    igAnimationCombiner::statePool = igAnimationStatePool::_instantiateRefFromPool(currentPool(kIGMemoryPoolHandleUser0));
    igMemoryPool *userPool = currentPool(kIGMemoryPoolHandleUser1);
    if (userPool != 0) userPool->trim(false);
}
}
}
