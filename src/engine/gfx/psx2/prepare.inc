/* The texture a handle names, addressed in bytes from the pool's element array (the compiler's address arithmetic
 * differs from indexing the typed element array, as for the render destinations). */
static inline igPsx2TextureRecord *textureAt(igPsx2TexturePool *pool, int handle) {
    return (igPsx2TextureRecord *)((char *)pool->elements + handle * sizeof(igPsx2TextureRecord));
}

/* The list a vertex data component holds, and the address of that list's elements. */
static inline Gap::Core::igObject *componentList(Gap::Gfx::igVertexData *data) { return (Gap::Core::igObject *)data->_data; }

static inline int listData(Gap::Core::igObject *list) { return (int)((Gap::Core::igDataList *)list)->_data; }
static inline bool isListOf(Gap::Core::igObject *list, igMetaObject *meta) { return meta == list->getMeta(); }

namespace Gap {
namespace Gfx {

/* Sets the p2 renderer up to blend the current vertex array's vertices, and returns how they are blended. Drawing the
 * arrays (renderList -1), `positions` and `normals` receive the streams to draw, the blended ones when the CPU blends.
 * While a render list is recorded, what the array is compiled for is noted in it; with a display list and the render
 * list it belongs to, that is compared with the state now. */
int igPsx2VisualContext::prepareVertexArray(int *positions, int *normals, int displayList, int renderList) {
    int pass;
    igPsx2VertexArray1_1 *compiled;
    int pass2; /* matching construct: a counter of its own, declared here; one local to its loop, or `pass`, gives passCount a1 for a0 */
    int matrixCount;
    int passCount;
    bool blended = false;
    int result = BLEND_STATE_NONE;
    int weightCount = 0;
    igPsx2VertexArray1_1 *array;

    if (_bVertexBlendingEnabled) {
        if (displayList > -1) {
            weightCount = p2GetDisplayListBlendWeightCount((p2DisplayList *)displayList);
            matrixCount = p2GetDisplayListBlendMatrixCount((p2DisplayList *)displayList);
            if (weightCount != 0) {
                blended = true;
                if (weightCount > 0 && weightCount <= VU1_BLEND_WEIGHTS && _blendMatricesCount <= VU1_BLEND_MATRICES && !g_igPsx2DisableExt_vertexBlendingVu1Disabled
                    && matrixCount >= _blendMatricesCount) {
                    result = BLEND_STATE_VU1;
                } else {
                    result = BLEND_STATE_RECOMPILE;
                }
            }
        } else {
            array = _pVertexArray;
            weightCount = array->getVertexFormat().getBlendWeightCount();
            if (weightCount > 0) {
                blended = true;
                if (weightCount > 0 && weightCount <= VU1_BLEND_WEIGHTS && _blendMatricesCount <= VU1_BLEND_MATRICES && !g_igPsx2DisableExt_vertexBlendingVu1Disabled) {
                    result = BLEND_STATE_VU1;
                    p2SetBlendIndexArray((void *)array->_blendIndices);
                    p2SetBlendWeightArray((void *)array->_blendWeights);
                } else {
                    result = BLEND_STATE_SOFTWARE;
                    if (_currentDListHandle >= 0) {
                        _dlistErrors = 1;
                    }
                }
            }
        }
    }
    if (_pVertexArray != 0 && _currentDListHandle != -1) {
        _pVertexArray->_textureCoordCompiled[0] = _texCoordIndex[0];
        if (_pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
            for (pass = 1; pass < _bMultiPassNum; pass++) {
                _pVertexArray->_textureCoordCompiled[pass] = _texCoordIndex[pass];
            }
            _pVertexArray->_multipassCompiled = _bMultiPassNum;
        } else {
            _pVertexArray->_multipassCompiled = 0;
        }
        ((igPsx2RenderListPool *)_pDLists)->elements[_currentDListHandle]->vertexArray = _pVertexArray;
    }
    if (renderList == -1) {
        *positions = (int)_pVertexArray->_vdata[VERTEX_STREAM_POSITION] ? (int)_pVertexArray->_vdata[VERTEX_STREAM_POSITION] : 0;
        *normals = (int)_pVertexArray->_vdata[VERTEX_STREAM_NORMAL] ? (int)_pVertexArray->_vdata[VERTEX_STREAM_NORMAL] : 0;
    } else {
        compiled = ((igPsx2RenderListPool *)_pDLists)->elements[renderList]->vertexArray;
        if (compiled != 0) {
            if (_texEnable[0] && _texCoordIndex[0] != compiled->_textureCoordCompiled[0]) {
                result = BLEND_STATE_RECOMPILE;
            }
            if (_pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
                passCount = _bMultiPassNum;
                if (passCount != compiled->_multipassCompiled) {
                    result = BLEND_STATE_RECOMPILE;
                } else {
                    for (pass2 = 1; pass2 < passCount; pass2++) {
                        if (_texEnable[pass2] && _texCoordIndex[pass2] != compiled->_textureCoordCompiled[pass2]) {
                            result = BLEND_STATE_RECOMPILE;
                        }
                    }
                }
            } else if (compiled->_multipassCompiled != 0) {
                result = BLEND_STATE_RECOMPILE;
            }
        }
    }
    if (blended) {
        if (result == BLEND_STATE_VU1) {
            p2SetBlendWeightCount(weightCount, weightCount);
            if (!p2IsCapabilityEnabled(P2_CAP_VERTEX_BLEND)) {
                p2EnableCapability(P2_CAP_VERTEX_BLEND);
            }
        } else if (result == BLEND_STATE_SOFTWARE) {
            if (p2IsCapabilityEnabled(P2_CAP_VERTEX_BLEND)) {
                p2DisableCapability(P2_CAP_VERTEX_BLEND);
            }
            if (_bLightingEnabled || _texCoordSource[0] == 2) {
                if (_inverseTransposeNeedValidation) {
                    computeBlendingInverseTranspose();
                }
                _pVertexArray->blendVertices(_blendIndex, _blendMatrices, _inverseTranspose, (void **)positions, (void **)normals, _blendMatricesCount);
            } else {
                _pVertexArray->blendVertices(_blendIndex, _blendMatrices, 0, (void **)positions, (void **)normals, _blendMatricesCount);
            }
        }
    } else if (p2IsCapabilityEnabled(P2_CAP_VERTEX_BLEND)) {
        p2DisableCapability(P2_CAP_VERTEX_BLEND);
    }
    if (p2IsCapabilityEnabled(P2_CAP_FIXED_POINT)) {
        p2DisableCapability(P2_CAP_FIXED_POINT);
        p2SetComponentLayout(0, 0, 0, 0);
        p2SetComponentLayout(1, 0, 0, 0);
        p2SetComponentLayout(2, 0, 0, 0);
        p2SetComponentLayout(3, 0, 0, 0);
        p2SetComponentLayout(4, 0, 0, 0);
    }
    return result;
}

/* The same for a vertex stream: its own blend weights and indices, and what its display list was compiled for.
 * `fixedPointWeights` receives whether the weights are fixed-point. */
int igPsx2VisualContext::prepareVertexStream(igPsx2VertexStream *stream, bool *fixedPointWeights) {
    int pass;
    int matrixCount;
    igVertexData *component;
    Gap::Core::igObject *list;
    igVertexDataList *vertexData;
    int weightCount = 0;
    int indices;
    int weights;
    int result = BLEND_STATE_NONE;
    int compiled = stream->_renderListHandle;
    *fixedPointWeights = false;
    if (_bVertexBlendingEnabled) {
        indices = 0;
        weights = 0;
        if (compiled) {
            weightCount = stream->_blendIndexCount;
            matrixCount = stream->_blendMatrixCount;
        } else {
            vertexData = (igVertexDataList *)stream->_vertexDataList.p;
            component = vertexData->findVertexData(IG_VERTEX_COMPONENT_INDEX);
            int charMeta = (int)Gap::Core::igUnsignedCharList::getClassMeta(); /* matching construct: the compared metas are ints, spilled to a slot below the pointers' */
            if (charMeta == (int)componentList(component)->getMeta()) {
                indices = listData(componentList(component));
                weightCount = component->_componentSize;
            } else {
                int threeMeta = (int)g_igVec3ucList_metaObject;
                if (threeMeta == (int)componentList(component)->getMeta()) {
                    indices = listData(componentList(component));
                    weightCount = 3;
                } else {
                    int fourMeta = (int)Gap::Math::igVec4ucList::getClassMeta();
                    if (fourMeta == (int)componentList(component)->getMeta()) {
                        weightCount = 3;
                        indices = listData(componentList(component));
                    }
                }
            }
            component = vertexData->findVertexData(IG_VERTEX_COMPONENT_WEIGHT);
            if (component != 0) {
                list = componentList(component);
                if (Gap::Core::igCharList::getClassMeta() == list->getMeta()) {
                    int fraction = component->_componentFraction;
                    p2SetComponentLayout(3, 1, 7 - fraction, fraction);
                    weights = listData(list);
                    *fixedPointWeights = true;
                } else if (Gap::Core::igUnsignedCharList::getClassMeta() == componentList(component)->getMeta()) {
                    int fraction = component->_componentFraction;
                    p2SetComponentLayout(3, 0, 8 - fraction, fraction);
                    weights = listData(list);
                    *fixedPointWeights = true;
                } else if (Gap::Core::igShortList::getClassMeta() == componentList(component)->getMeta()) {
                    int fraction = component->_componentFraction;
                    p2SetComponentLayout(3, 1, 15 - fraction, fraction);
                    weights = listData(list);
                    *fixedPointWeights = true;
                } else if (Gap::Core::igUnsignedShortList::getClassMeta() == componentList(component)->getMeta()) {
                    int fraction = component->_componentFraction;
                    p2SetComponentLayout(3, 0, 16 - fraction, fraction);
                    weights = listData(list);
                    *fixedPointWeights = true;
                } else {
                    weights = listData(componentList(component));
                }
            }
            matrixCount = _blendMatricesCount;
        }
        if (weightCount > 0 && weightCount <= VU1_BLEND_WEIGHTS && _blendMatricesCount <= VU1_BLEND_MATRICES && !g_igPsx2DisableExt_vertexBlendingVu1Disabled && matrixCount >= _blendMatricesCount) {
            result = BLEND_STATE_VU1;
            if (!compiled) {
                p2SetBlendIndexArray((void *)indices);
                p2SetBlendWeightArray((void *)weights);
            }
        } else {
            result = BLEND_STATE_SOFTWARE;
        }
        if (result == BLEND_STATE_VU1) {
            p2SetBlendWeightCount(weightCount, weightCount);
            if (!p2IsCapabilityEnabled(P2_CAP_VERTEX_BLEND)) {
                p2EnableCapability(P2_CAP_VERTEX_BLEND);
            }
        } else if (result == BLEND_STATE_SOFTWARE) {
            if (p2IsCapabilityEnabled(P2_CAP_VERTEX_BLEND)) {
                p2DisableCapability(P2_CAP_VERTEX_BLEND);
            }
        }
    } else if (p2IsCapabilityEnabled(P2_CAP_VERTEX_BLEND)) {
        p2DisableCapability(P2_CAP_VERTEX_BLEND);
    }
    if (compiled) {
        if (_texEnable[0] && _texCoordIndex[0] != stream->_textureCoordCompiled[0]) {
            result = BLEND_STATE_RECOMPILE;
        }
        if (_pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
            if (_bMultiPassNum != stream->_multipassCompiled) {
                result = BLEND_STATE_RECOMPILE;
            } else {
                for (pass = 1; pass < _bMultiPassNum; pass++) {
                    if (_texEnable[pass] && _texCoordIndex[pass] != stream->_textureCoordCompiled[pass]) {
                        result = BLEND_STATE_RECOMPILE;
                    }
                }
            }
        } else if (stream->_multipassCompiled != 0) {
            result = BLEND_STATE_RECOMPILE;
        }
    }
    return result;
}
}
}
