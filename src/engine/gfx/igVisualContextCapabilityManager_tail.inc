namespace Gap {
namespace Gfx {

void igVisualContext::constructFields(int flag)
{
    igMemoryPool *p;
    igMemoryPool *pool;

    igObject::constructFields(flag);

    p = _defaultDriverDataMemoryPool;
    if (p != 0) {
        _driverDataMemoryPool = p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDriverData);
        if (p != (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault)) {
            p = (igMemoryPool *)getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDriverData);
            _driverDataMemoryPool = p;
        } else {
            p = (igMemoryPool *)getMemoryPool();
            _driverDataMemoryPool = p;
        }
    }
    p = _defaultVertexMemoryPool;
    if (p != 0) {
        _vertexMemoryPool = p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleVertex);
        if (p != (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault)) {
            p = (igMemoryPool *)getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleVertex);
            _vertexMemoryPool = p;
        } else {
            p = (igMemoryPool *)getMemoryPool();
            _vertexMemoryPool = p;
        }
    }
    p = _defaultInternalMemoryPool;
    if (p != 0) {
        _internalMemoryPool = (igMemoryPool *)p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        _internalMemoryPool = p;
    }
    p = _defaultTemporaryMemoryPool;
    if (p != 0) {
        _temporaryMemoryPool = p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
        if (p != (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault)) {
            p = (igMemoryPool *)getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
            _temporaryMemoryPool = p;
        } else {
            p = (igMemoryPool *)getMemoryPool();
            _temporaryMemoryPool = p;
        }
    }
    p = _defaultImageMemoryPool;
    if (p != 0) {
        _imageMemoryPool = p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleImage);
        if (p != (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault)) {
            p = (igMemoryPool *)getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleImage);
            _imageMemoryPool = p;
        } else {
            p = (igMemoryPool *)getMemoryPool();
            _imageMemoryPool = p;
        }
    }
    p = _defaultTextureMemoryPool;
    if (p != 0) {
        _textureMemoryPool = p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTexture);
        if (p != (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault)) {
            p = (igMemoryPool *)getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTexture);
            _textureMemoryPool = p;
        } else {
            p = (igMemoryPool *)getMemoryPool();
            _textureMemoryPool = p;
        }
    }
    p = _defaultStatisticsMemoryPool;
    if (p != 0) {
        _statisticsMemoryPool = (igMemoryPool *)p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        _statisticsMemoryPool = p;
    }
    p = _defaultListMemoryPool;
    if (p != 0) {
        _listMemoryPool = p;
    } else {
        p = (igMemoryPool *)getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleList);
        if (p != (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault)) {
            p = (igMemoryPool *)getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleList);
            _listMemoryPool = p;
        } else {
            p = (igMemoryPool *)getMemoryPool();
            _listMemoryPool = p;
        }
    }

    _timer = igTimer::_instantiateFromPool((igMemoryPoolView *)getInternalMemoryPool());
    ((igTimerDispatchView *)_timer.p)->Restart();

    pool = getListMemoryPool();
    Gap::Core::igObject::release(_customStates.p);
    _customStates.p = (igCustomStateCollectionList *)Gap::Gfx::igCustomStateCollectionList::_instantiateFromPool((igMemoryPoolView *)pool);
    pool = getListMemoryPool();
    Gap::Core::igObject::release(_customFields.p);
    _customFields.p = (igCustomStateFieldList *)Gap::Gfx::igCustomStateFieldList::_instantiateFromPool((igMemoryPoolView *)pool);
}

void igVisualContext::userConstruct(int flag)
{
    bool showFrameRate;
    bool commandLineFrame;
    ::igRegistry *registry;
    LiveContextList *list;
    int count;

    igObject::userConstruct(flag);
    if (g_visualContexts == 0) {
        g_visualContexts = (LiveContextList *)Gap::Gfx::igVisualContextList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    }
    _contextIndex = g_visualContexts->_count;
    list = g_visualContexts;
    count = list->count();
    if (count < list->_capacity) {
        list->_count = list->_count + 1;
    } else {
        ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, 4);
    }
    list->_data[count] = this;
    registry = g_objectSystem->configRegistry;
    showFrameRate = _showFrameRate;
    commandLineFrame = _commandLineFrameRate;
    igGetRegistryValue_Bool(registry, 4, "showFrameRate", (unsigned char *)&showFrameRate, showFrameRate, 1);
    igGetRegistryValue_Bool(registry, 4, "commandLineFrameRate", (unsigned char *)&commandLineFrame, commandLineFrame, 1);
    _showFrameRate = showFrameRate;
    _commandLineFrameRate = commandLineFrame;
}

void igVisualContext::userDestruct()
{
    int i;
    LiveContextList *list;

    _timer->release();
    i = g_visualContexts->find(this);
    if (i >= 0) {
        List_RemoveWordAt((::igDataList *)g_visualContexts, i);
    }
    list = g_visualContexts;
    if (list->_count == 0) {
        list->release();
        g_visualContexts = 0;
    }
    igObject::releaseDefaults();
}

void igVisualContext::reset()
{

}

igMemoryPool *igVisualContext::getDriverDataMemoryPool() const
{
    return _driverDataMemoryPool;
}

igMemoryPool *igVisualContext::getVertexMemoryPool() const
{
    return _vertexMemoryPool;
}

igMemoryPool *igVisualContext::getInternalMemoryPool() const
{
    return _internalMemoryPool;
}

igMemoryPool *igVisualContext::getImageMemoryPool() const
{
    return _imageMemoryPool;
}

igMemoryPool *igVisualContext::getStatisticsMemoryPool() const
{
    return _statisticsMemoryPool;
}

igMemoryPool *igVisualContext::getListMemoryPool() const
{
    return _listMemoryPool;
}

void igVisualContext::setImageMemoryPool(igMemoryPool *pool)
{
    _defaultImageMemoryPool = pool;
}

void igVisualContext::setBlendingMatrices(const unsigned int matrixCount, const igMatrix44f *matrixArray)
{
    int zero[3];
    igMatrix44f *inverse;
    unsigned int i;

    _blendMatricesCount = matrixCount;
    _blendMatrices = matrixArray;
    if (_inverseTransposeCount < matrixCount) {
        if (_inverseTranspose != 0) {
            ((igMemoryPoolView *)getDriverDataMemoryPool())->Free(_inverseTranspose);
            _inverseTranspose = 0;
        }
        _inverseTranspose = (igMatrix44f *)((igMemoryPoolView *)getDriverDataMemoryPool())->AllocateAligned(matrixCount << 6, 0x10);
        _inverseTransposeCount = matrixCount;
    }
    inverse = _inverseTranspose;
    for (i = 0; i < matrixCount; i++) {
        igMatrix44f_Invert((float *)inverse, (const float *)(_blendMatrices + i));
        zero[0] = 0;
        zero[1] = 0;
        zero[2] = 0;
        igMatrix44f_SetTranslation((float *)inverse, (float *)zero);
        igMatrix44f_Transpose((float *)inverse);
        inverse += 1;
    }
    _blendIndex = _blendIndex + 1;
}

int igVisualContext::getBlendingMatricesCount()
{
    return _blendMatricesCount;
}
}
}

namespace Gap {
namespace Gfx {

igVertexArray *igVisualContext::softwareBlendVertex(const igVertexArray *vertexArray)
{
    /* matching construct: random sweep — the order of the local declarations */
    int k;
    int weightCount;
    igVertexArray *blendedArray;
    igMatrix44f *normalMatrices;
    const igVec3f *normal;
    int m;
    int i;
    int count;
    int j;
    igVec3f blended, offset, blendedNormal, normalOffset;

    if (vertexArray != 0) {
        blendedArray = igVertexArray::_instantiateFromPool((igMemoryPoolView *)getVertexMemoryPool());
        igVertexFormat format(vertexArray->getVertexFormat());
        format.setBlendWeightCount(0);
        format.setBlendIndexCount(0);
        count = vertexArray->getCount();
        blendedArray->configure(format, count, vertexArray->getUsageFlags(), this);
        if (format.hasVertexColors()) {
            for (i = 0; i < count; i++) {
                blendedArray->setColor(i, vertexArray->getColor(i));
            }
        }
        for (j = 0; j < format.getTextureCoordCount(); j++) {
            for (i = 0; i < count; i++) {
                blendedArray->setTextureCoord(j, i, *vertexArray->getTextureCoord(j, i));
            }
        }
        weightCount = vertexArray->getVertexFormat().getBlendWeightCount();
        for (i = 0; i < count; i++) {
            const igVec3f *position = vertexArray->getPosition(i);
            blended = *position;
            for (j = 0; j < weightCount; j++) {
                float weight = vertexArray->getWeight(j, i);
                if (!(weight <= 0.0f)) {
                    Vec3f_TransformProjective((float *)&offset, (const float *)position, (const float *)(_blendMatrices + vertexArray->getBlendMatrixIndex(j, i)));
                    offset -= *position;
                    offset *= weight;
                    blended += offset;
                }
            }
            blendedArray->setPosition(i, blended);
        }
        if (format.hasNormals()) {
            normalMatrices = (igMatrix44f *)poolOf(this, kIGMemoryPoolHandleTemporary)->Allocate(_blendMatricesCount << 6);
            for (i = 0; i < _blendMatricesCount; i++) {
                igMatrix44f *matrix = normalMatrices + i;
                igMatrix44f_Invert((float *)matrix, (const float *)(_blendMatrices + i));
                igMatrix44f_Transpose((float *)matrix);
            }
            for (k = 0; k < count; k++) {
                normal = vertexArray->getNormal(k);
                blendedNormal = *normal;
                for (m = 0; m < weightCount; m++) {
                    float weight = vertexArray->getWeight(m, k);
                    if (!(weight <= 0.0f)) {
                        Vec3f_TransformDirection((float *)&normalOffset, (const float *)normal, (const float *)(normalMatrices + vertexArray->getBlendMatrixIndex(m, k)));
                        normalOffset -= *normal;
                        normalOffset *= weight;
                        blendedNormal += normalOffset;
                    }
                }
                blendedNormal.normalize();
                blendedArray->setNormal(k, blendedNormal);
            }
            Memory_FreeBuffer(normalMatrices);
        }
        return blendedArray;
    }
    return 0;
}

void igVisualContext::resetToDefault(int which)
{
    ::igRegistry *registry = g_objectSystem->configRegistry;
    int shadingMode;
    int cullMode;
    int fillMode;
    bool cullEnable;
    int i, n;
    igVec4f clear, white, diffuse, emissive, ambient, specular, fogColor, clearColor;

    if (which & 1) {
        setLightingState(false);
        setNormalizeNormalsState(false);
        clear.set(0.0f, 0.0f, 0.0f, 0.0f);
        setSceneAmbient(clear);
    }
    if (which & 2) {
        white.set(1.0f, 1.0f, 1.0f, 1.0f);
        setColor(white);
        setMaterialShininess(0.0f);
        diffuse.set(1.0f, 1.0f, 1.0f, 1.0f);
        setMaterialDiffuse(diffuse);
        emissive.set(0.0f, 0.0f, 0.0f, 1.0f);
        setMaterialEmissive(emissive);
        ambient.set(0.0f, 0.0f, 0.0f, 1.0f);
        setMaterialAmbient(ambient);
        specular.set(0.0f, 0.0f, 0.0f, 1.0f);
        setMaterialSpecular(specular);
        setMaterialSpecularState(true);
        setMaterialColorMode(0);
    }
    if (which & 4) {
        n = getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES);
        if (n > 512) n = 1;
        if (n > 16) n = 16;
        n = (n <= 0) ? 1 : n;
        i = 0;
        while (i < n) {
            setTextureStageState(i, false);
            setTextureStageFunc(i, 1);
            setTextureStageCoordSource(i, IG_GFX_TEXTURE_COORD_SOURCE_VERTEX, 0);
            setTextureMatrixState(i, false);
            i++;
        }
    }
    if (which & 8) {
        setBlendingState(false);
        setBlendingSourceDestination(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA, IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    }
    if (which & 0x80) {
        setStencilState(false);
        setStencilRefVal(0);
        setStencilFunc(IG_GFX_STENCIL_FUNCTION_ALWAYS);
        setStencilReadMask(-1);
        setStencilWriteMask(-1);
        setStencilOps(IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_KEEP);
    }
    if (which & 0x10) {
        setFogState(false);
        setFogDensity(0.0f);
        setFogMode(IG_GFX_FOG_MODE_EXP2);
        fogColor.set(0.0f, 0.0f, 0.0f, 1.0f);
        setFogColor(fogColor);
        setFogNear(1.0f);
        setFogFar(1000.0f);
    }
    if (which & 0x20) {
        igGetRegistryValue_Int(registry, 4, "shadingMode", &shadingMode, 1, 1);
        setVertexMask(igVertexComponentFilter());
        clearColor.set(0.0f, 0.0f, 0.0f, 1.0f);
        setClearColor(clearColor);
        setClearDepth(1.0f);
        setClearStencil(0);
        setVertexBlendingState(false);
        setViewportClippingState(true);
        setColorMask(true, true, true, true);
        setShadingMode((IG_GFX_SHADING_MODE)shadingMode);
    }
    if (which & 0x40) {
        igGetRegistryValue_Bool(registry, 4, "cullEnable", (unsigned char *)&cullEnable, 0, 1);
        igGetRegistryValue_Int(registry, 4, "cullMode", &cullMode, 0, 1);
        igGetRegistryValue_Int(registry, 4, "fillMode", &fillMode, 0, 1);
        setAlphaTestState(false);
        setAlphaFunc(IG_GFX_ALPHA_FUNCTION_GEQUAL);
        setAlphaRefValue(0.0f);
        setCullFaceState(cullEnable);
        setCullFaceMode((IG_GFX_CULL_FACE_MODE)cullMode);
        setDepthTestState(true);
        setDepthTestFunction(3);
        setDepthWriteState(true);
        setRenderMode((IG_GFX_RENDER_MODE)fillMode);
        setDitherState(false);
        setScissorType(IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT);
        setVertexArray(0, 0);
        for (i = 1; i < 16; i++)
            setVertexArray(0, i);
    }
}

void igVisualContext::setDitherState(bool enable)
{
    _ditherState = enable;
}

void igVisualContext::updateFrameRateDisplay(float frameTime, float drawTime)
{
    float frameCount;
    double lowestRate;
    double highestRate;

    g_frameRateTime += frameTime;
    g_frameRateDrawTime += drawTime;
    g_frameRateFrameCount += 1;
    if (frameTime < g_minFrameTime) {
        g_minFrameTime = frameTime;
    }
    if (!(frameTime <= g_maxFrameTime)) {
        g_maxFrameTime = frameTime;
    }
    if (!(g_frameRateTime < 1.5f)) {
        frameCount = (float) g_frameRateFrameCount;
        g_framesPerSecond = frameCount / g_frameRateTime;
        g_averageDrawMilliseconds = (1000.0f * g_frameRateDrawTime) / frameCount;
        lowestRate = fptodp(1.0f / g_maxFrameTime);
        highestRate = fptodp(1.0f / g_minFrameTime);
        sprintf(g_frameRateText, "[%2.0f:%2.0f] %3.0f fps/f", lowestRate, highestRate, fptodp(g_framesPerSecond));
        g_frameRateTime = 0.0f;
        g_frameRateDrawTime = 0.0f;
        g_frameRateFrameCount = 0;
        g_maxFrameTime = 0.0f;
        g_minFrameTime = 1000000.0f;
    }
    if (_commandLineFrameRate) {
        if (g_frameRateFrameCount == 0) {
            igReport_Printf("FRAME RATE:       %s\n", g_frameRateText);
            igReport_Flush();
        }
    } else {
        outputText(0, 0, g_frameRateText);
    }
}

void igVisualContext::outputText(int x, int y, const char *str)
{

}

void igVisualContext::updatePrimitiveCountDisplay(float frameTime)
{

}

void igVisualContext::drawNonIndexed(IG_GFX_DRAW primType, int numPrimitives, int vertexOffset)
{
    igIndexArray *indexArray;

    indexArray = getIndexArray();
    if (indexArray != 0) {
        setIndexArray(0);
    }
    draw(primType, numPrimitives, vertexOffset);
    if (indexArray != 0) {
        setIndexArray(indexArray);
    }
}
}
}

igVisualContext *igVisualContext_FindFirst(void) {
    Gap::Gfx::igVisualContext *found;
    int i;

    found = 0;
    if (g_visualContexts != 0) {
        for (i = 0; i < g_visualContexts->_count; i++) {
            if (g_visualContexts->_data[i]->isOfType(Gap::Gfx::igVisualContext::getClassMeta()) != 0) {
                found = g_visualContexts->_data[i];
                break;
            }
        }
    }
    return (igVisualContext *)found;
}

namespace Gap {
namespace Gfx {

void igVisualContext::loadDefaultDriverDatabase()
{
    int count;
    ::igRegistry *registry = g_objectSystem->configRegistry;
    igDriverDatabase *driverDatabase = g_objectSystem->driverDatabase;
    igSmartPointer<igIntList> list((igIntList *)Gap::Core::igContextList::_instantiateFromPool((igMemoryPoolView *)getInternalMemoryPool()));
    bool found = false;

    ((Gap::Core::igRegistry *)registry)->getValue(4, "ignoreDriverDatabase", *(unsigned char *)&found, 0, 1);
    if (found) return;
    igIntList *l = list;
    count = l->_count;
    if (count < l->_capacity) {
        l->_count = l->getCount() + 1;
    } else {
        ((Gap::Core::igDataList *)l)->resizeAndSetCount(count + 1, 4);
    }
    ((int *)l->_data)[count] = (int)this;
    igDriverDatabase_GatherProperties(driverDatabase, (igTDataList<Gap::Gfx::igVisualContext *> *)(igIntList *)list);
    if (igRegistry_IsLoadingEnabled() != 0) {
        if (igDriverDatabase_Load(driverDatabase, (const char *)"", (const char *)"") != 0) igDriverDatabase_ApplyToRegistry(driverDatabase, (int)registry, 4, 0);
    }
    igDriverDatabase_ApplyInternalSettings(driverDatabase, (int)registry, 4, 0);
}

void igVisualContext::setVertexPipelineMode(int mode)
{

}

int igVisualContext::getVertexPipelineMode() const
{
    return 0;
}

void igVisualContext::setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode)
{

}

IG_GFX_PIXEL_PIPELINE_MODE igVisualContext::getPixelPipelineMode() const
{
    return IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT;
}

int igVisualContext::getLastError()
{
    return 0;
}
}
}

namespace Gap {
namespace Gfx {

/* Makes `va` the vertex array of `stream` and binds the version 1.1 array inside it, which is made first where it
 * has none. */
void igVisualContext::setVertexArray(igVertexArray2 *va, unsigned int stream)
{
    _vertexArray2[stream] = va;
    if (va != 0) {
        if (!va->getInternalBuffer().p) { /* matching construct: the member read, not the conversion — the release's first load */
            va->configure(IG_GFX_DRAW_POINTS);
        }
        setVertexArray((igVertexArray *)va->getInternalBuffer().p);
    }
}

igVertexArray2 *igVisualContext::getVertexArray(unsigned int stream)
{
    return _vertexArray2[stream];
}

void igVisualContext::setViewMatrixHint(const igMatrix44f &mat)
{
    igMatrix44f_Copy(_viewMatrixHint.m, mat.m);
    _viewMatrixDirty = true;
}

void igVisualContext::getViewMatrixHint(igMatrix44f &mat) const
{
    igMatrix44f_Copy(mat.m, _viewMatrixHint.m);
}

void igVisualContext::getViewMatrixInverse(igMatrix44f &mat)
{
    if (_viewMatrixDirty) {
        igMatrix44f_Invert(_viewMatrixInverse.m, _viewMatrixHint.m);
        _viewMatrixDirty = false;
    }
    igMatrix44f_Copy(mat.m, _viewMatrixInverse.m);
}

int igVisualContextCapabilityManager::getCapability(IG_GFX_CAPABILITY which) const
{
    int result = 0;

    if (_visualContext != 0) {
        result = _visualContext->getCapability(which);
    }
    return result;
}
}
}

