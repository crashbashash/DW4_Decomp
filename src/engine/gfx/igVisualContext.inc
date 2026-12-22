namespace Gap {
namespace Gfx {

void igVisualContext::constructFields(int flag)
{
    igMemoryPool *p;

    igObject::constructFields(flag);

    p = _defaultDriverDataMemoryPool;
    if (p != 0) {
        _driverDataMemoryPool = p;
    } else {
        p = getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleDriverData);
        if (p != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
            p = getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleDriverData);
            _driverDataMemoryPool = p;
        } else {
            p = getMemoryPool();
            _driverDataMemoryPool = p;
        }
    }
    p = _defaultVertexMemoryPool;
    if (p != 0) {
        _vertexMemoryPool = p;
    } else {
        p = getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleVertex);
        if (p != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
            p = getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleVertex);
            _vertexMemoryPool = p;
        } else {
            p = getMemoryPool();
            _vertexMemoryPool = p;
        }
    }
    p = _defaultInternalMemoryPool;
    if (p != 0) {
        _internalMemoryPool = p;
    } else {
        p = getMemoryPool();
        _internalMemoryPool = p;
    }
    p = _defaultTemporaryMemoryPool;
    if (p != 0) {
        _temporaryMemoryPool = p;
    } else {
        p = getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
        if (p != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
            p = getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
            _temporaryMemoryPool = p;
        } else {
            p = getMemoryPool();
            _temporaryMemoryPool = p;
        }
    }
    p = _defaultImageMemoryPool;
    if (p != 0) {
        _imageMemoryPool = p;
    } else {
        p = getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleImage);
        if (p != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
            p = getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleImage);
            _imageMemoryPool = p;
        } else {
            p = getMemoryPool();
            _imageMemoryPool = p;
        }
    }
    p = _defaultTextureMemoryPool;
    if (p != 0) {
        _textureMemoryPool = p;
    } else {
        p = getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleTexture);
        if (p != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
            p = getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleTexture);
            _textureMemoryPool = p;
        } else {
            p = getMemoryPool();
            _textureMemoryPool = p;
        }
    }
    p = _defaultStatisticsMemoryPool;
    if (p != 0) {
        _statisticsMemoryPool = p;
    } else {
        p = getMemoryPool();
        _statisticsMemoryPool = p;
    }
    p = _defaultListMemoryPool;
    if (p != 0) {
        _listMemoryPool = p;
    } else {
        p = getMemoryPool();
        p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleList);
        if (p != igGetMemoryPool(kIGMemoryPoolHandleDefault)) {
            p = getMemoryPool();
            p = g_useOwnerAllocator != 0 ? p : igGetMemoryPool(kIGMemoryPoolHandleList);
            _listMemoryPool = p;
        } else {
            p = getMemoryPool();
            _listMemoryPool = p;
        }
    }

    _timer = igTimer::_instantiateFromPool(getInternalMemoryPool());
    _timer->resetAndStart();

    _customStates = igCustomStateCollectionList::_instantiateRefFromPool(getListMemoryPool());
    _customFields = igCustomStateFieldList::_instantiateRefFromPool(getListMemoryPool());
}

void igVisualContext::userConstruct(int flag)
{
    bool showFrameRate;
    bool commandLineFrame;
    igRegistry *registry;
    LiveContextList *list;
    int count;

    igObject::userConstruct(flag);
    if (g_visualContexts == 0) {
        g_visualContexts = (LiveContextList *)igVisualContextList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    }
    _contextIndex = g_visualContexts->_count;
    list = g_visualContexts;
    count = list->count();
    if (count < list->_capacity) {
        list->_count = list->_count + 1;
    } else {
        ((igDataList *)list)->resizeAndSetCount(count + 1, 4);
    }
    list->_data[count] = this;
    registry = ArkCore->getRegistry();
    showFrameRate = _showFrameRate;
    commandLineFrame = _commandLineFrameRate;
    igGetRegistryValue(registry, 4, "showFrameRate", showFrameRate, showFrameRate, true);
    igGetRegistryValue(registry, 4, "commandLineFrameRate", commandLineFrame, commandLineFrame, true);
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
        List_RemoveWordAt((igDataList *)g_visualContexts, i);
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
    igMatrix44f *inverse;
    unsigned int i;

    _blendMatricesCount = matrixCount;
    _blendMatrices = matrixArray;
    if (_inverseTransposeCount < matrixCount) {
        if (_inverseTranspose != 0) {
            getDriverDataMemoryPool()->free(_inverseTranspose);
            _inverseTranspose = 0;
        }
        _inverseTranspose = (igMatrix44f *)getDriverDataMemoryPool()->mallocAligned(matrixCount << 6, 0x10);
        _inverseTransposeCount = matrixCount;
    }
    inverse = _inverseTranspose;
    for (i = 0; i < matrixCount; i++) {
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
    int count;
    int weightCount;
    igVertexArray *blendedArray;
    igVec3f blended, offset, blendedNormal, normalOffset;

    if (vertexArray != 0) {
        blendedArray = igVertexArray::_instantiateFromPool(getVertexMemoryPool());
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
                    offset.transformPoint(*position, _blendMatrices[vertexArray->getBlendMatrixIndex(j, i)]);
                    offset -= *position;
                    offset *= weight;
                    blended += offset;
                }
            }
            blendedArray->setPosition(i, blended);
        }
        if (format.hasNormals()) {
            igMatrix44f *normalMatrices = (igMatrix44f *)poolOf(this, kIGMemoryPoolHandleTemporary)->malloc(_blendMatricesCount << 6);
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
                    if (!(weight <= 0.0f)) {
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

void igVisualContext::resetToDefault(int which)
{
    igRegistry *registry = ArkCore->getRegistry();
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
        igGetRegistryValue(registry, 4, "shadingMode", shadingMode, 1, true);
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
        igGetRegistryValue(registry, 4, "cullEnable", cullEnable, false, true);
        igGetRegistryValue(registry, 4, "cullMode", cullMode, 0, true);
        igGetRegistryValue(registry, 4, "fillMode", fillMode, 0, true);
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

/* The first context of the program's, which is the only one the game makes. */
igVisualContext *igVisualContext::findFirst() {
    igVisualContext *found;
    int i;

    found = 0;
    if (g_visualContexts != 0) {
        for (i = 0; i < g_visualContexts->_count; i++) {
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
    int count; /* matching construct: append written out, the count declared first — its register */
    igRegistry *registry = ArkCore->getRegistry();
    igDriverDatabase *driverDatabase = ArkCore->getDriverDatabase();
    igSmartPointer<igContextList> list = igContextList::_instantiateRefFromPool(getInternalMemoryPool());
    bool found = false;

    registry->getValue(4, "ignoreDriverDatabase", found, false, true);
    if (found) return;
    igContextList *contexts = list;
    count = contexts->_count;
    if (count < contexts->_capacity) {
        contexts->_count = contexts->getCount() + 1;
    } else {
        contexts->resizeAndSetCount(count + 1, sizeof(igContext *));
    }
    ((igContext **)contexts->_data)[count] = this;
    driverDatabase->detectAllProperties(list);
    if (Gap::igAutoLoadRegistry()) {
        if (driverDatabase->load()) driverDatabase->applySettings(registry, 4, false);
    }
    driverDatabase->applyInternalSettings(registry, 4, false);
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
