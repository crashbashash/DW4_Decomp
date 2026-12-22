LiveContextList *g_visualContexts;

/* The frame rate printout: times summed over the last second and a half, and the line they give. */
float g_maxFrameTime;
float g_frameRateTime;
float g_frameRateDrawTime;
int g_frameRateFrameCount;
float g_framesPerSecond;
float g_averageDrawMilliseconds;
char g_frameRateText[100];

namespace Gap {
namespace Gfx {

/* Chooses the memory pool for each kind of data the context allocates: the default set for it, else the pool
 * registered for that kind, unless that is only the common one, else the pool the context itself is in. Internal data
 * and statistics have no pool of their kind. */
void igVisualContext::userAllocateFields(bool allocatePersistentFields)
{
    igObject::userAllocateFields(allocatePersistentFields);

    igMemoryPool *p = _driverDataMemoryPoolDefault;
    if (p != 0) {
        _driverDataMemoryPool = p;
    } else if (poolOf(this, kIGMemoryPoolHandleDriverData) != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
        _driverDataMemoryPool = poolOf(this, kIGMemoryPoolHandleDriverData);
    } else {
        _driverDataMemoryPool = getMemoryPool();
    }
    p = _vertexMemoryPoolDefault;
    if (p != 0) {
        _vertexMemoryPool = p;
    } else if (poolOf(this, kIGMemoryPoolHandleVertex) != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
        _vertexMemoryPool = poolOf(this, kIGMemoryPoolHandleVertex);
    } else {
        _vertexMemoryPool = getMemoryPool();
    }
    p = _internalMemoryPoolDefault;
    if (p != 0) {
        _internalMemoryPool = p;
    } else {
        _internalMemoryPool = getMemoryPool();
    }
    p = _temporaryMemoryPoolDefault;
    if (p != 0) {
        _temporaryMemoryPool = p;
    } else if (poolOf(this, kIGMemoryPoolHandleTemporary) != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
        _temporaryMemoryPool = poolOf(this, kIGMemoryPoolHandleTemporary);
    } else {
        _temporaryMemoryPool = getMemoryPool();
    }
    p = _imageMemoryPoolDefault;
    if (p != 0) {
        _imageMemoryPool = p;
    } else if (poolOf(this, kIGMemoryPoolHandleImage) != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
        _imageMemoryPool = poolOf(this, kIGMemoryPoolHandleImage);
    } else {
        _imageMemoryPool = getMemoryPool();
    }
    p = _textureMemoryPoolDefault;
    if (p != 0) {
        _textureMemoryPool = p;
    } else if (poolOf(this, kIGMemoryPoolHandleTexture) != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
        _textureMemoryPool = poolOf(this, kIGMemoryPoolHandleTexture);
    } else {
        _textureMemoryPool = getMemoryPool();
    }
    p = _statisticsMemoryPoolDefault;
    if (p != 0) {
        _statisticsMemoryPool = p;
    } else {
        _statisticsMemoryPool = getMemoryPool();
    }
    p = _listMemoryPoolDefault;
    if (p != 0) {
        _listMemoryPool = p;
    } else if (poolOf(this, kIGMemoryPoolHandleList) != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
        _listMemoryPool = poolOf(this, kIGMemoryPoolHandleList);
    } else {
        _listMemoryPool = getMemoryPool();
    }

    _timer = igTimer::_instantiateFromPool(getInternalMemoryPool());
    _timer->resetAndStart();

    _customStates = igCustomStateCollectionList::_instantiateRefFromPool(getListMemoryPool());
    _customFields = igCustomStateFieldList::_instantiateRefFromPool(getListMemoryPool());
}

/* Enters the context in the list of all contexts, which is made with the first, and reads the two frame rate
 * settings. */
void igVisualContext::userInstantiate(bool fromPersistentObject)
{
    igObject::userInstantiate(fromPersistentObject);
    if (g_visualContexts == 0) {
        g_visualContexts = (LiveContextList *)igVisualContextList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    }
    _contextIndex = g_visualContexts->_count;
    LiveContextList *list = g_visualContexts;
    int count = list->count();
    if (count < list->_capacity) {
        list->_count = list->_count + 1;
    } else {
        ((igDataList *)list)->resizeAndSetCount(count + 1, 4);
    }
    list->_data[count] = this;
    igRegistry *registry = ArkCore->getRegistry();
    bool showFrameRate = _showFrameRate;
    bool commandLineFrame = _commandLineFrameRate;
    igGetRegistryValue(registry, igRegistry::SECTION_GFX, "showFrameRate", showFrameRate, showFrameRate, true);
    igGetRegistryValue(registry, igRegistry::SECTION_GFX, "commandLineFrameRate", commandLineFrame, commandLineFrame, true);
    _showFrameRate = showFrameRate;
    _commandLineFrameRate = commandLineFrame;
}

void igVisualContext::userRelease()
{
    _timer->release();
    int i = g_visualContexts->find(this);
    if (i >= 0) {
        List_RemoveWordAt((igDataList *)g_visualContexts, i);
    }
    LiveContextList *list = g_visualContexts;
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

void igVisualContext::setImageMemoryPoolDefault(igMemoryPool *pool)
{
    _imageMemoryPoolDefault = pool;
}

void igVisualContext::setBlendingMatrices(const unsigned int matrixCount, const igMatrix44f *matrixArray)
{
    _blendMatricesCount = matrixCount;
    _blendMatrices = matrixArray;
    if (_inverseTransposeCount < matrixCount) {
        if (_inverseTranspose != 0) {
            getDriverDataMemoryPool()->free(_inverseTranspose);
            _inverseTranspose = 0;
        }
        _inverseTranspose = (igMatrix44f *)getDriverDataMemoryPool()->mallocAligned(matrixCount * sizeof(igMatrix44f), 0x10);
        _inverseTransposeCount = matrixCount;
    }
    igMatrix44f *inverse = _inverseTranspose;
    for (unsigned int i = 0; i < matrixCount; i++) {
        inverse->invert(_blendMatrices[i]);
        inverse->setTranslation(igVec3f(0.0f, 0.0f, 0.0f));
        inverse->transpose();
        inverse += 1;
    }
    _blendIndex = _blendIndex + 1;
}

int igVisualContext::getBlendingMatricesCount()
{
    return _blendMatricesCount;
}

igVertexArray *igVisualContext::softwareBlendVertex(const igVertexArray *vertexArray)
{
    int i;
    int j;
    igVec3f blended, offset, blendedNormal, normalOffset;

    if (vertexArray != 0) {
        igVertexArray *blendedArray = igVertexArray::_instantiateFromPool(getVertexMemoryPool());
        igVertexFormat format(vertexArray->getVertexFormat());
        format.setBlendWeightCount(0);
        format.setBlendIndexCount(0);
        int count = vertexArray->getCount();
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
        int weightCount = vertexArray->getVertexFormat().getBlendWeightCount();
        for (i = 0; i < count; i++) {
            const igVec3f *position = vertexArray->getPosition(i);
            blended = *position;
            for (j = 0; j < weightCount; j++) {
                float weight = vertexArray->getWeight(j, i);
                if (weight > 0.0f) {
                    offset.transformPoint(*position, _blendMatrices[vertexArray->getBlendMatrixIndex(j, i)]);
                    offset -= *position;
                    offset *= weight;
                    blended += offset;
                }
            }
            blendedArray->setPosition(i, blended);
        }
        if (format.hasNormals()) {
            igMatrix44f *normalMatrices = (igMatrix44f *)poolOf(this, kIGMemoryPoolHandleTemporary)->malloc(_blendMatricesCount * sizeof(igMatrix44f));
            for (i = 0; i < _blendMatricesCount; i++) {
                igMatrix44f *matrix = normalMatrices + i;
                matrix->invert(_blendMatrices[i]);
                matrix->transpose();
            }
            for (int k = 0; k < count; k++) {
                const igVec3f *normal = vertexArray->getNormal(k);
                blendedNormal = *normal;
                for (int m = 0; m < weightCount; m++) {
                    float weight = vertexArray->getWeight(m, k);
                    if (weight > 0.0f) {
                        normalOffset.transformVector(*normal, normalMatrices[vertexArray->getBlendMatrixIndex(m, k)]);
                        normalOffset -= *normal;
                        normalOffset *= weight;
                        blendedNormal += normalOffset;
                    }
                }
                blendedNormal.normalize();
                blendedArray->setNormal(k, blendedNormal);
            }
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)normalMatrices);
        }
        return blendedArray;
    }
    return 0;
}

void igVisualContext::resetToDefault(IG_GFX_DEFAULT_STATE which)
{
    igRegistry *registry = ArkCore->getRegistry();
    int shadingMode;
    int cullMode;
    int i, n;
    igVec4f clear, white, diffuse, emissive, ambient, specular, fogColor, clearColor;

    if (which & IG_GFX_DEFAULT_STATE_LIGHTING) {
        setLightingState(false);
        setNormalizeNormalsState(false);
        clear.set(0.0f, 0.0f, 0.0f, 0.0f);
        setSceneAmbient(clear);
    }
    if (which & IG_GFX_DEFAULT_STATE_MATERIAL) {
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
        setMaterialColorMode(IG_GFX_MATERIAL_COMPONENT_NONE);
    }
    if (which & IG_GFX_DEFAULT_STATE_TEXTURE) {
        n = getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES);
        if (n > 512) {
            n = 1;
        }
        if (n > 16) {
            n = 16;
        }
        n = n <= 0 ? 1 : n;
        for (i = 0; i < n; i++) {
            setTextureStageState(i, false);
            setTextureStageFunc(i, IG_GFX_TEXTURE_FUNCTION_MODULATE);
            setTextureStageCoordSource(i, IG_GFX_TEXTURE_COORD_SOURCE_VERTEX, 0);
            setTextureMatrixState(i, false);
        }
    }
    if (which & IG_GFX_DEFAULT_STATE_BLEND_MODE) {
        setBlendingState(false);
        setBlendingSourceDestination(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA, IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    }
    if (which & IG_GFX_DEFAULT_STATE_STENCIL) {
        setStencilState(false);
        setStencilRefVal(0);
        setStencilFunc(IG_GFX_STENCIL_FUNCTION_ALWAYS);
        setStencilReadMask(-1);
        setStencilWriteMask(-1);
        setStencilOps(IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_KEEP);
    }
    if (which & IG_GFX_DEFAULT_STATE_FOG) {
        setFogState(false);
        setFogDensity(0.0f);
        setFogMode(IG_GFX_FOG_MODE_EXP2);
        fogColor.set(0.0f, 0.0f, 0.0f, 1.0f);
        setFogColor(fogColor);
        setFogNear(1.0f);
        setFogFar(1000.0f);
    }
    if (which & IG_GFX_DEFAULT_STATE_RENDER_MODE) {
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "shadingMode", shadingMode, 1, true);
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
    if (which & IG_GFX_DEFAULT_STATE_MODES) {
        bool cullEnable;
        int fillMode;
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "cullEnable", cullEnable, false, true);
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "cullMode", cullMode, 0, true);
        igGetRegistryValue(registry, igRegistry::SECTION_GFX, "fillMode", fillMode, 0, true);
        setAlphaTestState(false);
        setAlphaFunc(IG_GFX_ALPHA_FUNCTION_GEQUAL);
        setAlphaRefValue(0.0f);
        setCullFaceState(cullEnable);
        setCullFaceMode((IG_GFX_CULL_FACE_MODE)cullMode);
        setDepthTestState(true);
        setDepthTestFunction(IG_GFX_DEPTH_TEST_FUNCTION_LEQUAL);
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
    g_frameRateTime += frameTime;
    g_frameRateDrawTime += drawTime;
    g_frameRateFrameCount += 1;
    if (frameTime < g_minFrameTime) {
        g_minFrameTime = frameTime;
    }
    if (frameTime > g_maxFrameTime) {
        g_maxFrameTime = frameTime;
    }
    if (g_frameRateTime >= 1.5f) {
        float frameCount = (float) g_frameRateFrameCount;
        g_framesPerSecond = frameCount / g_frameRateTime;
        g_averageDrawMilliseconds = 1000.0f * g_frameRateDrawTime / frameCount;
        double lowestRate = fptodp(1.0f / g_maxFrameTime);
        double highestRate = fptodp(1.0f / g_minFrameTime);
        sprintf(g_frameRateText, "[%2.0f:%2.0f] %3.0f fps/f", lowestRate, highestRate, fptodp(g_framesPerSecond));
        g_frameRateTime = 0.0f;
        g_frameRateDrawTime = 0.0f;
        g_frameRateFrameCount = 0;
        g_maxFrameTime = 0.0f;
        g_minFrameTime = 1000000.0f;
    }
    if (_commandLineFrameRate) {
        if (g_frameRateFrameCount == 0) {
            IG_PRINTF(("FRAME RATE:       %s\n", g_frameRateText));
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
    igIndexArray *indexArray = getIndexArray();
    if (indexArray != 0) {
        setIndexArray(0);
    }
    draw(primType, numPrimitives, vertexOffset);
    if (indexArray != 0) {
        setIndexArray(indexArray);
    }
}

/* The first context of the program's, which is the only one the game makes. */
igVisualContext *igVisualContext::findFirst() {
    igVisualContext *found = 0;
    if (g_visualContexts != 0) {
        for (int i = 0; i < g_visualContexts->_count; i++) {
            if (g_visualContexts->_data[i]->isOfType(igVisualContext::getClassMeta()) != 0) {
                found = g_visualContexts->_data[i];
                break;
            }
        }
    }
    return found;
}

void igVisualContext::loadDefaultDriverDatabase()
{
    igRegistry *registry = ArkCore->getRegistry();
    igDriverDatabase *driverDatabase = ArkCore->getDriverDatabase();
    igSmartPointer<igContextList> list = igContextList::_instantiateRefFromPool(getInternalMemoryPool());
    bool found = false;

    registry->getValue(igRegistry::SECTION_GFX, "ignoreDriverDatabase", found, false, true);
    if (found) return;
    list->append(this);
    driverDatabase->detectAllProperties(list);
    if (Gap::igAutoLoadRegistry()) {
        if (driverDatabase->load()) driverDatabase->applySettings(registry, igRegistry::SECTION_GFX, false);
    }
    driverDatabase->applyInternalSettings(registry, igRegistry::SECTION_GFX, false);
}

void igVisualContext::setVertexPipelineMode(IG_GFX_VERTEX_PIPELINE_MODE mode)
{

}

IG_GFX_VERTEX_PIPELINE_MODE igVisualContext::getVertexPipelineMode() const
{
    return IG_GFX_VERTEX_PIPELINE_MODE_DEFAULT;
}

void igVisualContext::setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode)
{

}

IG_GFX_PIXEL_PIPELINE_MODE igVisualContext::getPixelPipelineMode() const
{
    return IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT;
}

IG_GFX_CONTEXT_ERROR igVisualContext::getLastError()
{
    return IG_GFX_CONTEXT_ERROR_NONE;
}

/* Makes `va` the vertex array of `stream` and binds the version 1.1 array inside it, which is made first where it
 * has none. */
void igVisualContext::setVertexArray(igVertexArray2 *va, unsigned int stream)
{
    _vertexArray2[stream] = va;
    if (va != 0) {
        /* matching construct: the member read; through the conversion the release does not read the held pointer again */
        if (!va->getInternalBuffer().p) {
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
    _viewMatrixHint = mat;
    _viewMatrixDirty = true;
}

void igVisualContext::getViewMatrixHint(igMatrix44f &mat) const
{
    mat = _viewMatrixHint;
}

void igVisualContext::getViewMatrixInverse(igMatrix44f &mat)
{
    if (_viewMatrixDirty) {
        _viewMatrixInverse.invert(_viewMatrixHint);
        _viewMatrixDirty = false;
    }
    mat = _viewMatrixInverse;
}
}
}
