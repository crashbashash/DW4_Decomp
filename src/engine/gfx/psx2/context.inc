namespace Gap {
namespace Gfx {

void igPsx2VisualContext::userAllocateFields(bool allocatePersistentFields) {
    igVisualContext::userAllocateFields(allocatePersistentFields);
}

void igPsx2VisualContext::userInstantiate(bool fromPersistentObject) {
    igVisualContext::userInstantiate(fromPersistentObject);
    _iContextOpen = 0;
    initializeRenderDestinations();
    initializeTextures();
    initializeCluts();
    resetTextureStages();
    resetStatisticCaptures();
    initializeLighting();
    _pVertexArray = 0;
    _pIndexArray = 0;
    _vMask = -1;
    _currentColor = -1;
    _iCLUT_I8 = -1;
    _iCLUT_IA16 = -1;
    _iCLUT_IA8 = -1;
    igMatrix44f identity;
    identity.makeIdentity();
    _projMat->push(identity);
    _mvMat->push(identity);
    _texMat->push(identity);
    _texgenMat->push(identity);
    _blendMat0->push(identity);
    _blendMat1->push(identity);
    _blendMat2->push(identity);
    _blendMat3->push(identity);
    _invTransBlendMat0->push(identity);
    _invTransBlendMat1->push(identity);
    _invTransBlendMat2->push(identity);
    _invTransBlendMat3->push(identity);
    _videoMode._bInterlaced = true;
    _videoMode._iFieldCount = 2;
    _videoMode._iFieldSize = 1;
    _videoMode._fRefreshRate = 59.94f;
    _videoMode._iVideoType = IG_GFX_VIDEO_FORMAT_NTSC;
    if (_showFrameRate) {
        _commandLineFrameRate = true;
    }
    int renderListCount = 10;
    igGetRegistryValue(ArkCore->getRegistry(), igRegistry::SECTION_GFX, "IG_GFX_VC_RENDERLIST_ARRAY_SIZE", renderListCount, 10);
    _pDLists = new (getListMemoryPool()) igPsx2RenderListPool(renderListCount, "IG_GFX_VC_RENDERLIST_ARRAY_SIZE");
    _currentDListHandle = -1;
    _scissoringExt = (igPsx2ScissorExt *)getExt("igPsx2ScissorExt");
}

void igPsx2VisualContext::userRelease() {
    if (_inverseTranspose != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_inverseTranspose);
        _inverseTranspose = 0;
    }
    uninitializeRenderDestinations(0);
    uninitializeTextures(0);
    uninitializeCluts(0);
    uninitializeLighting(0);
    uninitializeRenderLists(0);
    releaseStatisticCaptures(0);
    if (_iContextOpen) {
        p2CloseDisplay();
    }
    igVisualContext::userRelease();
}
}
}

/* The context's render-destination pool, and the destination a handle names. */
static inline igPsx2RenderDestinationPool *destinationPool(igPsx2VisualContext *vc) {
    return vc->_pBufList;
}

static inline igPsx2RenderDestination *renderDestination(igPsx2VisualContext *vc, int handle) {
    return &destinationPool(vc)->elements[handle];
}

#include "dw4/p2/p2core.h"
#include "dw4/p2/p2swap.h"
#include "dw4/support/version.h"

/* Takes a pool's size from the registry, unless it is missing or below the least. */
static inline void readPoolSize(igRegistry *registry, const char *name, int &size, int pool, int least) {
    igGetRegistryValue(registry, igRegistry::SECTION_GFX, name, size, -1);
    if (size >= least) {
        p2SetPoolSize(pool, size);
    }
}

namespace Gap {
namespace Gfx {

/* Opens the display: settles the frame buffer's size, depth and video mode, takes the sizes of the renderer's pools
 * and its other switches from the registry (section GFX), and starts the p2 renderer with them. */
igResult igPsx2VisualContext::open() {
    int width;
    int height;

    loadDefaultDriverDatabase();
    igSmartPointer<igStringObj> ucodeConfig = igStringObj::_instantiateRefFromPool(getInternalMemoryPool());
    igSmartPointer<igStringObj> ucodeSym = igStringObj::_instantiateRefFromPool(getInternalMemoryPool());
    int size;
    /* the current buffer, or the first one that can be drawn into */
    igPsx2RenderDestination *record = renderDestination(this, _currentBuf);
    if (record->type != IG_GFX_RENDERDESTINATION_SINGLE_BUFFERED_VISUAL &&
        record->type != IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL &&
        record->type != IG_GFX_RENDERDESTINATION_TEXTURE) {
        igPsx2RenderDestinationPool *pool = destinationPool(this);
        record = 0;
        for (int i = 0; i < pool->capacity - pool->freeCount; i++) {
            record = renderDestination(this, i);
            if (record->type == IG_GFX_RENDERDESTINATION_SINGLE_BUFFERED_VISUAL ||
                record->type == IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL ||
                record->type == IG_GFX_RENDERDESTINATION_TEXTURE) {
                _currentBuf = i;
                break;
            }
        }
    }
    if (record == 0) {
        return g_resultFailure;
    }
    /* the video mode; in frame mode every frame has the full height of an interlaced picture, else the lines of one field */
    if (_videoMode._bInterlaced == 1) {
        if (_videoMode._iFieldSize == 0) {
            p2SetFrameMode(0);
        } else if (_videoMode._iFieldSize == 1) {
            p2SetFrameMode(1);
        }
        p2SetDisplayFrameCount(_videoMode._iFieldCount);
    } else {
        p2SetFrameMode(0);
        p2SetDisplayFrameCount(2);
    }
    /* at 25 or 30 pictures a second each frame stays for two vertical syncs */
    if (_videoMode._fRefreshRate < 40.0f) {
        p2SetSwapInterval(1);
    }
    /* the bits a pixel, brought to depths the frame buffer can have */
    int colorBits = getColorBitsPerPixel(_currentBuf);
    int alphaBits = getAlphaBitsPerPixel(_currentBuf);
    int depthBits = getDepthBitsPerPixel(_currentBuf);
    if (colorBits >= 32 || colorBits <= 0) {
        colorBits = 32;
    } else if (colorBits >= 24) {
        colorBits = 24;
    } else {
        colorBits = 16;
    }
    if (alphaBits >= 8) {
        alphaBits = 8;
    } else if (alphaBits >= 6) {
        alphaBits = 6;
    } else if (alphaBits >= 4) {
        alphaBits = 4;
    } else {
        alphaBits = 0;
    }
    if (depthBits >= 32) {
        depthBits = 32;
    } else if (depthBits >= 24) {
        depthBits = 24;
    } else {
        depthBits = 16;
    }
    record->colorBitsPerPixel = colorBits;
    record->alphaBitsPerPixel = alphaBits;
    record->depthBitsPerPixel = depthBits;
    record->stencilBitsPerPixel = 0;
    /* the registry's settings: the microcode's files, the sizes of the pools, and how many textures a surface may have */
    igRegistry *registry = ArkCore->getRegistry();
    igGetRegistryValue(registry, igRegistry::SECTION_GFX, "ucodeConfig", ucodeConfig);
    igGetRegistryValue(registry, igRegistry::SECTION_GFX, "ucodeSym", ucodeSym);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_CLUT_PSX2", size, P2_POOL_IMAGE, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMAPREDICATE_PSX2", size, P2_POOL_DMA_PREDICATE, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMACOMPLETION_PSX2", size, P2_POOL_DMA_COMPLETION, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_FINISH_PSX2", size, P2_POOL_FINISH, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_TEXTURE_PSX2", size, P2_POOL_TEXTURE, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_SIZE_PSX2", size, P2_POOL_DMA_BUFFER_VIF0_SIZE, 0);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_SIZE_PSX2", size, P2_POOL_DMA_BUFFER_VIF1_SIZE, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_SIZE_PSX2", size, P2_POOL_DMA_BUFFER_GIF_SIZE, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_PSX2", size, P2_POOL_DMA_BUFFER_VIF0, 0);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_PSX2", size, P2_POOL_DMA_BUFFER_VIF1, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_PSX2", size, P2_POOL_DMA_BUFFER_GIF, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_STATE_CACHE_PSX2", size, P2_POOL_STATE_CACHE, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_MULTIPASS_PSX2", size, P2_POOL_MULTIPASS, 1);
    readPoolSize(registry, "IG_GFX_INTERNAL_STRUCT_RENDERLIST_PSX2", size, P2_POOL_DISPLAY_LIST, 1);
    registry->getValue(igRegistry::SECTION_GFX, "IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES", _maxStageNum, 1, 0);
    _maxStageNum = _maxStageNum < TEXTURE_STAGES ? _maxStageNum : TEXTURE_STAGES;
    _maxStageNum = _maxStageNum > 1 ? _maxStageNum : 1;
    /* how to wait for textures, and whether the renderer watches for a hang */
    int syncMode = 0;
    registry->getValue(igRegistry::SECTION_GFX, "IG_GFX_TEXTURE_SYNC_MODE_PSX2", syncMode, 1, 0);
    p2SetTextureWaitMode(syncMode);
    bool useWatchdog = true;
    registry->getValue(igRegistry::SECTION_GFX, "useWatchdog", useWatchdog, true, false);
    p2EnableWatchdog(useWatchdog);
    loadStatisticCaptures();
    /* the display itself, in the video mode for the width; an unknown width becomes 640 */
    {
        int bits = colorBits + alphaBits;
        bits = bits < 32 ? bits : 32;
        int standard = _videoMode._iVideoType;
        /* the types 2 and 3, whose names are not known, open no display */
        if (standard != 2 && standard != 3) {
            if (standard == IG_GFX_VIDEO_FORMAT_NTSC) {
                int mode;
                switch (record->width) {
                case 256: mode = P2_VIDEO_NTSC_256; break;
                case 320: mode = P2_VIDEO_NTSC_320; break;
                case 384: mode = P2_VIDEO_NTSC_384; break;
                case 512: mode = P2_VIDEO_NTSC_512; break;
                default:
                    mode = P2_VIDEO_NTSC_640;
                    record->width = 640;
                    record->height = 448;
                    break;
                }
                const char *config = ucodeConfig->getBuffer();
                const char *symbols = ucodeSym->getBuffer();
                p2OpenDisplay(mode, bits, depthBits, config, symbols, record->width, record->height);
            } else if (_videoMode._iVideoType == IG_GFX_VIDEO_FORMAT_PAL) {
                int mode;
                switch (record->width) {
                case 256: mode = (VERSION >= VERSION_EUR && record->height == 512) ? P2_VIDEO_PAL_256_LINES_512 : P2_VIDEO_PAL_256; break;
                case 320: mode = (VERSION >= VERSION_EUR && record->height == 512) ? P2_VIDEO_PAL_320_LINES_512 : P2_VIDEO_PAL_320; break;
                case 384: mode = (VERSION >= VERSION_EUR && record->height == 512) ? P2_VIDEO_PAL_384_LINES_512 : P2_VIDEO_PAL_384; break;
                case 512: mode = (VERSION >= VERSION_EUR && record->height == 512) ? P2_VIDEO_PAL_512_LINES_512 : P2_VIDEO_PAL_512; break;
                default:
                    if (VERSION >= VERSION_EUR && record->height == 512) {
                        mode = P2_VIDEO_PAL_640_LINES_512;
                        record->width = 640;
                    } else {
                        mode = P2_VIDEO_PAL_640;
                        record->width = 640;
                        record->height = 576;
                    }
                    break;
                }
                const char *config = ucodeConfig->getBuffer();
                const char *symbols = ucodeSym->getBuffer();
                p2OpenDisplay(mode, bits, depthBits, config, symbols, record->width, record->height);
            }
        }
    }
    /* the switches of the renderer */
    p2GetDisplaySize(&width, &height, 0, 0);
    _iDisplayWidth = width;
    _iDisplayHeight = height;
    {
        bool slowSpotLight;
        if (igGetRegistryValue(registry, igRegistry::SECTION_GFX, "useSlowSpotLight", slowSpotLight) != 0 && slowSpotLight) {
            p2DisableCapability(P2_CAP_FAST_SPOT_LIGHTS);
        } else {
            p2EnableCapability(P2_CAP_FAST_SPOT_LIGHTS);
        }
    }
    {
        bool eyeLocalLight;
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "useEyeLocalLight", eyeLocalLight);
        if (eyeLocalLight) p2EnableCapability(P2_CAP_EYE_LOCAL_LIGHTS); else p2DisableCapability(P2_CAP_EYE_LOCAL_LIGHTS);
    }
    {
        bool cpuLightLoading;
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "useCpuLightLoading", cpuLightLoading);
        if (cpuLightLoading) p2EnableCapability(P2_CAP_CPU_LIGHT_LOADING); else p2DisableCapability(P2_CAP_CPU_LIGHT_LOADING);
    }
    {
        bool lock;
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "lockDMAVif1", lock);
        if (lock) p2FixDmaPacketPool(P2_DMA_VIF1);
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "lockDMAGif", lock);
        if (lock) p2FixDmaPacketPool(P2_DMA_GIF);
    }
    {
        bool showGuardBand;
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "showGuardBand", showGuardBand);
        if (showGuardBand) p2SetClearPasses(1);
    }
    initializeState();
    _iContextOpen = 1;
    createFrameBufferTextures();
    return g_resultSuccess;
}

void igPsx2VisualContext::reset() {
    igVisualContext::reset();
    _pVertexArray = 0;
    _pIndexArray = 0;
    _pStripLengthArray = 0;
}

int igPsx2VisualContext::getCapability(IG_GFX_CAPABILITY which) const {
    switch (which) {
    case IG_GFX_CAPABILITY_MAX_SIZE_X:
        return 640;
    case IG_GFX_CAPABILITY_MAX_SIZE_Y:
        return 448;
    case IG_GFX_CAPABILITY_MAX_COLOR_BITS:
        return 24;
    case IG_GFX_CAPABILITY_MAX_ALPHA_BITS:
        return 8;
    case IG_GFX_CAPABILITY_MAX_DEPTH_BITS:
        return 32;
    case IG_GFX_CAPABILITY_MAX_STENCIL_BITS:
        return 0;
    case IG_GFX_CAPABILITY_MAX_OFFSCREEN_RENDER_BUFFERS:
        return 0;
    case IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES:
        return 1;
    case IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2:
        return _maxStageNum;
    case IG_GFX_CAPABILITY_MAX_TEXTURE_SIZE:
        return 1024;
    case IG_GFX_CAPABILITY_MAX_LIGHTS:
        return 8;
    case IG_GFX_CAPABILITY_MAX_VISIBLE_BUFFERS:
        return 1;
    case IG_GFX_CAPABILITY_MAX_OFFSCREEN_BUFFERS:
        return 0;
    case IG_GFX_CAPABILITY_CURRENT_TEXTURE_SETUP_SUPPORTED:
        return 1;
    case IG_GFX_CAPABILITY_MAX_VERTEX_BLEND_MATRICES:
        return 4;
    case IG_GFX_CAPABILITY_MAX_NUM_VERTEX_SHADER_CONSTANTS:
        return 0;
    case IG_GFX_CAPABILITY_HARDWARE_VERTEX_SHADER_SUPPORT:
        return 0;
    case IG_GFX_CAPABILITY_HARDWARE_PIXEL_SHADER_SUPPORT:
        return 0;
    case IG_GFX_CAPABILITY_DOT_PRODUCT_3_TEXTURE_FUNCTION_SUPPORTED:
        return 0;
    case IG_GFX_CAPABILITY_MAX_VERTEX_STREAM:
        return 1;
    case IG_GFX_CAPABILITY_CUBE_MAP_SUPPORT:
        return 0;
    case IG_GFX_CAPABILITY_MAX_SIMULTANEOUS_RENDER_BUFFERS:
    default:
        return 0;
    }
}

/* Deletes every render list and, unless the pool is kept, the pool itself. */
void igPsx2VisualContext::uninitializeRenderLists(int keepPool) {
    int handle = _pDLists->capacity - 1;
    for (; handle > -1; handle--) {
        deleteRenderList(handle);
    }
    if (keepPool == 0) {
        igPsx2RenderListPool *pool = _pDLists;
        delete pool;
        _pDLists = 0;
    }
}

int igPsx2VisualContext::createRenderList() {
    int handle = _pDLists->getFreeElement();
    {
        igPsx2RenderList *list = new (getDriverDataMemoryPool()) igPsx2RenderList;
        igIntList *displayLists = igIntList::_instantiateFromPool(getDriverDataMemoryPool());
        _pDLists->elements[handle] = list;
        list->displayLists = displayLists;
    }
    _dlistErrors = 0;
    return handle;
}

void igPsx2VisualContext::deleteRenderList(int dlistHandle) {
    igPsx2RenderListPool *pool = _pDLists;
    if (pool->isIndexAllocated(dlistHandle) != 0) {
        igIntList *displayLists = pool->elements[dlistHandle]->displayLists;
        for (int i = 0; i < displayLists->_count; i++) {
            p2ReleaseDisplayList((p2DisplayList *)displayLists->get(i));
        }
        displayLists->release();
        Gap::Core::igMemory::operator delete(_pDLists->elements[dlistHandle]);
        _pDLists->freeElement(dlistHandle);
    }
}

/* What the layout of VU1's memory has room for at least, however few blend matrices there are (P2_VU_MIN_BLEND_MATRICES). */
#define LAYOUT_BLEND_MATRICES 16

/* Begins drawing into a render list. Until endRenderListDraw sets the context's blend matrices again, the renderer counts with at
 * least as many as the layout has room for in any case, without having any. */
void igPsx2VisualContext::beginRenderListDraw(int dlistHandle) {
    _currentDListHandle = dlistHandle;
    if (_blendMatricesCount < LAYOUT_BLEND_MATRICES) {
        p2SetBlendMatrices(0, LAYOUT_BLEND_MATRICES);
    }
}

bool igPsx2VisualContext::endRenderListDraw() {
    int count = _blendMatricesCount;
    if (count > 0) {
        p2SetBlendMatrices(_blendMatrices, count);
    }
    _currentDListHandle = -1;
    return _dlistErrors == 0;
}

bool igPsx2VisualContext::executeRenderList(int dlistHandle) {
    igIntList *displayLists = _pDLists->elements[dlistHandle]->displayLists;
    if (displayLists->_count > 0) {
        int state = prepareVertexArray(0, 0, displayLists->get(0), dlistHandle);
        if (state == BLEND_STATE_SOFTWARE || state == BLEND_STATE_RECOMPILE) {
            return false;
        }
        int weightCount = 0;
        if (state == BLEND_STATE_VU1) {
            weightCount = p2GetDisplayListBlendWeightCount((p2DisplayList *)displayLists->get(0));
        }
        for (int i = 0; i < displayLists->_count; i += 1) {
            int listWeights = p2GetDisplayListBlendWeightCount((p2DisplayList *)displayLists->get(i));
            if (state == BLEND_STATE_VU1 && weightCount != listWeights) {
                p2SetBlendWeightCount(listWeights, listWeights);
            }
            p2CallDisplayList((p2DisplayList *)displayLists->get(i));
        }
    }
    return true;
}

void igPsx2VisualContext::setRenderListMode(int mode) {
    _renderlistMode = mode;
}

/* Starts recording a p2 display list into the current render list, in the render-list mode's p2 mode. */
void igPsx2VisualContext::beginDisplayList() {
    int handle = _currentDListHandle;
    if (handle >= 0) {
        igIntList *displayLists = _pDLists->elements[handle]->displayLists;
        int list = (int)p2BeginDisplayList(g_p2DisplayListModes[_renderlistMode]);
        displayLists->append(list);
    }
}

void igPsx2VisualContext::endDisplayList() {
    if (_currentDListHandle >= 0) {
        p2EndDisplayList();
    }
}

void igPsx2VisualContext::detectDriverDatabaseProperties(igDriverDatabase *database) {
    database->setProperty(igDriverDatabase::PLATFORM, "psx2");
    database->setProperty(igDriverDatabase::PLATFORM_VERSION, "1.0");
    database->setProperty(igDriverDatabase::VENDOR, "sony");
    database->setProperty(igDriverDatabase::CHIPSET, "psx2");
    database->setProperty(igDriverDatabase::DRIVER, "1.0");
}

void igPsx2VisualContext::callDmaChain(void *packet, int size, int flush) {
    p2CallGifChain(packet, size, flush);
}

int igPsx2VisualContext::isDisplayingFirstBuffer() {
    return swapbuffersDrawPredicate(1);
}
}
}
