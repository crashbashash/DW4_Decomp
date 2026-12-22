namespace Gap {
namespace Gfx {

void igPsx2VisualContext::constructFields(int flags) {
    igVisualContext::constructFields(flags);
}

void igPsx2VisualContext::userConstruct(int flag) {
    int renderListCount;
    igVisualContext::userConstruct(flag);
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
    _videoMode._iVideoType = 0;
    if (_showFrameRate) {
        _commandLineFrameRate = true;
    }
    renderListCount = 10;
    igGetRegistryValue_Int(g_objectSystem->configRegistry, 4, "IG_GFX_VC_RENDERLIST_ARRAY_SIZE", &renderListCount, 10, 0);
    _pDLists = (int)new ((igMemoryPoolView *)getListMemoryPool()) igPsx2RenderListPool(renderListCount, "IG_GFX_VC_RENDERLIST_ARRAY_SIZE");
    _currentDListHandle = -1;
    _scissoringExt = (int)getExt("igPsx2ScissorExt");
}

void igPsx2VisualContext::userDestruct() {
    if (_inverseTranspose != 0) {
        Memory_FreeBuffer(_inverseTranspose);
        _inverseTranspose = 0;
    }
    uninitializeRenderDestinations(0);
    uninitializeTextures(0);
    uninitializeCluts(0);
    uninitializeLighting(0);
    uninitializeRenderLists(0);
    releaseStatisticCaptures(0);
    if (_iContextOpen != 0) {
        p2CloseDisplay();
    }
    igVisualContext::userDestruct();
}
}
}

/* The context's render-destination pool, and the destination a handle names. */
static inline igPsx2RenderDestinationPool *destinationPool(Gap::Gfx::igPsx2VisualContext *vc) {
    return (igPsx2RenderDestinationPool *)vc->_pBufList;
}

static inline igPsx2RenderDestination *renderDestination(Gap::Gfx::igPsx2VisualContext *vc, int handle) {
    return &destinationPool(vc)->elements[handle];
}

struct ContextText : public igObject {
    const char *_text;
    int _length;
    const char *text() const {
        const char *t = _text;
        if (t == 0) t = (const char *)Gap::Core::igStringObj::EMPTY_STRING;
        return t;
    }
};

#include "dw4/p2/p2core.h"
#include "dw4/p2/p2swap.h"

namespace Gap {
namespace Gfx {

igResult igPsx2VisualContext::open() {
    igPsx2RenderDestination *record;
    ::igRegistry *registry;
    int colorBits;
    int alphaBits;
    int depthBits;
    bool useWatchdog;
    int width;
    int height;

    loadDefaultDriverDatabase();
    igSmartPointer<ContextText> ucodeConfig((ContextText *)Gap::Core::igStringObj::_instantiateFromPool((igMemoryPoolView *)getInternalMemoryPool()));
    igSmartPointer<ContextText> ucodeSym((ContextText *)Gap::Core::igStringObj::_instantiateFromPool((igMemoryPoolView *)getInternalMemoryPool()));
    int size;
    int syncMode;
    record = renderDestination(this, _currentBuf);
    if (record->type != 0 && record->type != 1 && record->type != 2) {
        igPsx2RenderDestinationPool *pool = destinationPool(this);
        record = 0;
        for (int i = 0; i < pool->capacity - pool->freeCount; i++) {
            record = renderDestination(this, i);
            if (record->type == 0 || record->type == 1 || record->type == 2) {
                _currentBuf = i;
                break;
            }
        }
    }
    if (record == 0) {
        return g_resultFailure;
    }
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
    if (_videoMode._fRefreshRate < 40.0f) {
        p2SetSwapInterval(1);
    }
    colorBits = getColorBitsPerPixel(_currentBuf);
    alphaBits = getAlphaBitsPerPixel(_currentBuf);
    depthBits = getDepthBitsPerPixel(_currentBuf);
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
    registry = (::igRegistry *)g_objectSystem->configRegistry;
    igGetRegistryValue_StringObj(registry, 4, "ucodeConfig", (igStringObj **)&ucodeConfig, "", 0);
    igGetRegistryValue_StringObj(registry, 4, "ucodeSym", (igStringObj **)&ucodeSym, "", 0);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_CLUT_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_IMAGE, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMAPREDICATE_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_DMA_PREDICATE, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMACOMPLETION_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_DMA_COMPLETION, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_FINISH_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_FINISH, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_TEXTURE_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_TEXTURE, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_SIZE_PSX2", &size, -1, 0);
    if (size >= 0) p2SetPoolSize(P2_POOL_DMA_BUFFER_VIF0_SIZE, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_SIZE_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_DMA_BUFFER_VIF1_SIZE, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_SIZE_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_DMA_BUFFER_GIF_SIZE, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_PSX2", &size, -1, 0);
    if (size >= 0) p2SetPoolSize(P2_POOL_DMA_BUFFER_VIF0, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_DMA_BUFFER_VIF1, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_DMA_BUFFER_GIF, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_STATE_CACHE_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_STATE_CACHE, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_MULTIPASS_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_MULTIPASS, size);
    igGetRegistryValue_Int(registry, 4, "IG_GFX_INTERNAL_STRUCT_RENDERLIST_PSX2", &size, -1, 0);
    if (size > 0) p2SetPoolSize(P2_POOL_DISPLAY_LIST, size);
    ((Gap::Core::igRegistry *)registry)->getValue(4, "IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES", _maxStageNum, 1, 0);
    _maxStageNum = _maxStageNum < 16 ? _maxStageNum : 16;
    _maxStageNum = _maxStageNum > 1 ? _maxStageNum : 1;
    syncMode = 0;
    ((Gap::Core::igRegistry *)registry)->getValue(4, "IG_GFX_TEXTURE_SYNC_MODE_PSX2", syncMode, 1, 0);
    p2SetTextureWaitMode(syncMode);
    useWatchdog = true;
    ((Gap::Core::igRegistry *)registry)->getValue(4, "useWatchdog", *(unsigned char *)&useWatchdog, 1, 0);
    p2EnableWatchdog(useWatchdog);
    loadStatisticCaptures();
    {
        int bits = colorBits + alphaBits;
        bits = bits < 32 ? bits : 32;
        int standard = _videoMode._iVideoType;
        if (standard != 2 && standard != 3) {
            if (standard == 0) {
                int mode;
                switch (record->width) {
                case 256: mode = 0; break;
                case 320: mode = 1; break;
                case 384: mode = 2; break;
                case 512: mode = 3; break;
                default:
                    mode = 4;
                    record->width = 640;
                    record->height = 448;
                    break;
                }
                const char *config = ucodeConfig->text();
                const char *symbols = ucodeSym->text();
                p2OpenDisplay(mode, bits, depthBits, config, symbols, record->width, record->height);
            } else if (_videoMode._iVideoType == 1) {
                int mode;
                switch (record->width) {
                case 256: mode = 5; break;
                case 320: mode = 6; break;
                case 384: mode = 7; break;
                case 512: mode = 8; break;
                default:
                    mode = 9;
                    record->width = 640;
                    record->height = 576;
                    break;
                }
                const char *config = ucodeConfig->text();
                const char *symbols = ucodeSym->text();
                p2OpenDisplay(mode, bits, depthBits, config, symbols, record->width, record->height);
            }
        }
    }
    p2GetDisplaySize(&width, &height, 0, 0);
    _iDisplayWidth = width;
    _iDisplayHeight = height;
    {
        bool slowSpotLight;
        if (igGetRegistryValue_Bool(registry, 4, "useSlowSpotLight", (unsigned char *)&slowSpotLight, 0, 0) != 0 && slowSpotLight) {
            p2DisableCapability(24);
        } else {
            p2EnableCapability(24);
        }
    }
    {
        bool eyeLocalLight;
        igGetRegistryValue_Bool(registry, 4, "useEyeLocalLight", (unsigned char *)&eyeLocalLight, 0, 0);
        if (eyeLocalLight) p2EnableCapability(20); else p2DisableCapability(20);
    }
    {
        bool cpuLightLoading;
        igGetRegistryValue_Bool(registry, 4, "useCpuLightLoading", (unsigned char *)&cpuLightLoading, 0, 0);
        if (cpuLightLoading) p2EnableCapability(21); else p2DisableCapability(21);
    }
    {
        bool lock;
        igGetRegistryValue_Bool(registry, 4, "lockDMAVif1", (unsigned char *)&lock, 0, 0);
        if (lock) p2FixDmaPacketPool(1);
        igGetRegistryValue_Bool(registry, 4, "lockDMAGif", (unsigned char *)&lock, 0, 0);
        if (lock) p2FixDmaPacketPool(2);
    }
    {
        bool showGuardBand;
        igGetRegistryValue_Bool(registry, 4, "showGuardBand", (unsigned char *)&showGuardBand, 0, 0);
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
    case 0:
        return 640;
    case 1:
        return 448;
    case 2:
        return 24;
    case 3:
        return 8;
    case 4:
        return 32;
    case 5:
        return 0;
    case 6:
        return 0;
    case 8:
        return 1;
    case 22:
        return _maxStageNum;
    case 7:
        return 1024;
    case 9:
        return 8;
    case 10:
        return 1;
    case 11:
        return 0;
    case 12:
        return 1;
    case 13:
        return 4;
    case 14:
        return 0;
    case 15:
        return 0;
    case 16:
        return 0;
    case 17:
        return 0;
    case 23:
        return 1;
    case 21:
        return 0;
    case 28:
    default:
        return 0;
    }
}

/* Deletes every render list and, unless the pool is kept, the pool itself. */
void igPsx2VisualContext::uninitializeRenderLists(int keepPool) {
    int handle;
    igPsx2RenderListPool *pool;
    handle = ((igPsx2RenderListPool *)_pDLists)->capacity - 1;
    for (; handle > -1; handle--) {
        deleteRenderList(handle);
    }
    if (keepPool == 0) {
        pool = (igPsx2RenderListPool *)_pDLists;
        delete pool;
        _pDLists = 0;
    }
}

int igPsx2VisualContext::createRenderList() {
    int handle;
    handle = ((igPsx2RenderListPool *)_pDLists)->getFreeElement();
    {
        igPsx2RenderList *list = new ((igMemoryPoolView *)getDriverDataMemoryPool()) igPsx2RenderList;
        Gap::Core::igIntList *displayLists = (Gap::Core::igIntList *)Gap::Core::igIntList::_instantiateFromPool((igMemoryPoolView *)getDriverDataMemoryPool());
        ((igPsx2RenderListPool *)_pDLists)->elements[handle] = list;
        list->displayLists = displayLists;
    }
    _dlistErrors = 0;
    return handle;
}

void igPsx2VisualContext::deleteRenderList(int dlistHandle) {
    igPsx2RenderListPool *pool;
    Gap::Core::igIntList *displayLists;
    int i;
    pool = (igPsx2RenderListPool *)_pDLists;
    if (pool->isIndexAllocated(dlistHandle) != 0) {
        displayLists = pool->elements[dlistHandle]->displayLists;
        for (i = 0; i < displayLists->_count; i++) {
            p2ReleaseDisplayList((p2DisplayList *)displayLists->get(i));
        }
        displayLists->release();
        Memory_FreeBufferAliasB(((igPsx2RenderListPool *)_pDLists)->elements[dlistHandle]);
        ((igPsx2RenderListPool *)_pDLists)->freeElement(dlistHandle);
    }
}

void igPsx2VisualContext::beginRenderListDraw(int dlistHandle) {
    _currentDListHandle = dlistHandle;
    if (_blendMatricesCount < 0x10) {
        p2SetBlendMatrices(0, 0x10);
    }
}

bool igPsx2VisualContext::endRenderListDraw() {
    int count;
    count = _blendMatricesCount;
    if (count > 0) {
        p2SetBlendMatrices((int)_blendMatrices, count);
    }
    _currentDListHandle = -1;
    return _dlistErrors == 0;
}

bool igPsx2VisualContext::executeRenderList(int dlistHandle) {
    Gap::Core::igIntList *displayLists;
    int state;
    int weightCount;
    int i;
    int listWeights;

    displayLists = ((igPsx2RenderListPool *)_pDLists)->elements[dlistHandle]->displayLists;
    if (displayLists->_count > 0) {
        state = prepareVertexArray(0, 0, displayLists->get(0), dlistHandle);
        if ((state == 1) || (state == 3)) {
            return false;
        }
        weightCount = 0;
        if (state == 2) {
            weightCount = p2GetDisplayListBlendWeightCount((p2DisplayList *)displayLists->get(0));
        }
        for (i = 0; i < displayLists->_count; i += 1) {
            listWeights = p2GetDisplayListBlendWeightCount((p2DisplayList *)displayLists->get(i));
            if ((state == 2) && (weightCount != listWeights)) {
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
    int handle;
    Gap::Core::igIntList *displayLists;
    int list;
    handle = _currentDListHandle;
    if (handle >= 0) {
        displayLists = ((igPsx2RenderListPool *)_pDLists)->elements[handle]->displayLists;
        list = (int)p2BeginDisplayList(g_p2DisplayListModes[_renderlistMode]);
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
    p2CallGifChain((unsigned int)packet, size, flush);
}

int igPsx2VisualContext::isDisplayingFirstBuffer() {
    return swapbuffersDrawPredicate(1);
}
}
}
