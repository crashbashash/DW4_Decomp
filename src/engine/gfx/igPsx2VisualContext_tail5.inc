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
    int pass2; /* matching construct: declaration-order sweep — second loop counter gets a1, passCount a0 */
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
        *positions = (int)_pVertexArray->_vdata[0] ? (int)_pVertexArray->_vdata[0] : 0;
        *normals = (int)_pVertexArray->_vdata[1] ? (int)_pVertexArray->_vdata[1] : 0;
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
    int weightCount = 0; /* matching construct: declaration-order sweep — weightCount in s4, weights in s3 */
    int indices;
    int weights;
    int compiled;
    int result = BLEND_STATE_NONE;

    compiled = stream->_renderListHandle;
    *fixedPointWeights = false;
    if (_bVertexBlendingEnabled) {
        indices = 0;
        weights = 0;
        if (compiled) {
            weightCount = stream->_blendIndexCount;
            matrixCount = stream->_blendMatrixCount;
        } else {
            vertexData = (igVertexDataList *)stream->_vertexDataList.p;
            component = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_INDEX, 0);
            int charMeta = (int)Gap::Core::igUnsignedCharList::getClassMeta(); /* matching construct: spelling sweep — the compared metas are locals, spilled with sw */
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
            component = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_WEIGHT, 0);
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

bool igPsx2VisualContext::getStatistic(unsigned int stat)
{
    return getStatisticCapability(stat);
}

bool igPsx2VisualContext::getStatisticCapability(unsigned int stat) {
    bool supported = false;
    switch (stat) {
    case IG_GFX_STATISTIC_VERTEX_COUNT:
    case IG_GFX_STATISTIC_TRIANGLE_COUNT:
    case IG_GFX_STATISTIC_TEXTURE_COUNT:
    case IG_GFX_STATISTIC_TEXTURE_ALLOCATED:
    case IG_GFX_STATISTIC_FRAME_COUNT:
    case IG_GFX_STATISTIC_VSYNC_COUNT:
    case IG_GFX_STATISTIC_DRAWING_TIME:
    case IG_GFX_STATISTIC_BEST_TIME:
    case IG_GFX_STATISTIC_WORST_TIME:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHTING:
    case IG_GFX_STATISTIC_REDUNDANT_VERTEXBLENDING:
    case IG_GFX_STATISTIC_REDUNDANT_CLIPPING:
    case IG_GFX_STATISTIC_REDUNDANT_SHADEMODE:
    case IG_GFX_STATISTIC_DMA_VU1_TIME:
    case IG_GFX_STATISTIC_DMA_VU1_SIZE:
    case IG_GFX_STATISTIC_DMA_VU1_COUNT:
    case IG_GFX_STATISTIC_DMA_GIF_TIME:
    case IG_GFX_STATISTIC_DMA_GIF_SIZE:
    case IG_GFX_STATISTIC_DMA_GIF_COUNT:
    case IG_GFX_STATISTIC_GIF_INT_COUNT:
    case IG_GFX_STATISTIC_VIF1_INT_COUNT:
    case IG_GFX_STATISTIC_WAIT_TIME:
    case IG_GFX_STATISTIC_REMAIN_TIME:
    case IG_GFX_STATISTIC_STATE_CHANGE_COUNT:
    case IG_GFX_STATISTIC_STATE_VALIDATE_COUNT:
    case IG_GFX_STATISTIC_TEXMEM_SIZE:
    case IG_GFX_STATISTIC_TEXMEMFREE_SIZE:
    case IG_GFX_STATISTIC_RESIZE_CLUT:
    case IG_GFX_STATISTIC_RESIZE_DMAPREDICATE:
    case IG_GFX_STATISTIC_RESIZE_DMACOMPLETION:
    case IG_GFX_STATISTIC_RESIZE_FINISH:
    case IG_GFX_STATISTIC_RESIZE_TEXTURE:
    case IG_GFX_STATISTIC_RESIZE_VIF0:
    case IG_GFX_STATISTIC_RESIZE_VIF1:
    case IG_GFX_STATISTIC_RESIZE_GIF:
    case IG_GFX_STATISTIC_RESIZE_VIF0_SIZE:
    case IG_GFX_STATISTIC_RESIZE_VIF1_SIZE:
    case IG_GFX_STATISTIC_RESIZE_GIF_SIZE:
    case IG_GFX_STATISTIC_RESIZE_STATE_CACHE:
    case IG_GFX_STATISTIC_RESIZE_MULTIPASS:
    case IG_GFX_STATISTIC_CAPTURE_TRIGGER:
    case IG_GFX_STATISTIC_PARTICLE_UPDATE_COUNT:
    case IG_GFX_STATISTIC_PARTICLE_COUNT:
    case IG_GFX_STATISTIC_REDUNDANT_VERTEX_ARRAY:
    case IG_GFX_STATISTIC_REDUNDANT_STRIP_LENGTH:
    case IG_GFX_STATISTIC_REDUNDANT_INDEX_ARRAY:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_DIFFUSE:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPECULAR:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_AMBIENT:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_POSITION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_DIRECTION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_CUTOFF:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_EXPONENT:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_CONSTANT_ATTENUATION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_LINEAR_ATTENUATION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_QUADRATIC_ATTENUATION:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_DIFFUSE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_AMBIENT:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_EMMISIVE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SHININESS:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SIDE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_COLOR_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SCENE_AMBIENT:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_MATRIX_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_NORMALIZE_NORMALS_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_BLENDING_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_1:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_2:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_3:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_4:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_5:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_6:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_7:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_0:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_1:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_2:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_3:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_4:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_5:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_6:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_7:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_1:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_2:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_3:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_4:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_5:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_6:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_7:
    case IG_GFX_STATISTIC_REDUNDANT_EDGE_ANTI_ALIAS_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_DEST_ALPHA_TEST_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_DEST_ALPHA_TEST_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_VALUE:
    case IG_GFX_STATISTIC_REDUNDANT_MATRIX_OPTIMIZATION_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_DEPTH_WRITE:
    case IG_GFX_STATISTIC_REDUNDANT_STENCIL_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_STENCIL_REFERENCE_VALUE:
    case IG_GFX_STATISTIC_REDUNDANT_STENCIL_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_RENDER_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_RENDER_SIDES:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_DENSITY:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_COLOR:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_NEAR:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_FAR:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_VALUE:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR_CLAMP_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CONTROL:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CORRECTION:
    case IG_GFX_STATISTIC_REDUNDANT_PIXEL_PIPELINE_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_DITHER_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_DITHER_MATRIX:
    case IG_GFX_STATISTIC_REDUNDANT_MULTI_PASS_COUNT:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_7:
    case IG_GFX_STATISTIC_REDUNDANT_MINIFICATION_FILTER:
    case IG_GFX_STATISTIC_REDUNDANT_MAGNIFICATION_FILTER:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STATE_FILTER:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_U:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_V:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_7:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_7:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_7:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_7:
    case IG_GFX_STATISTIC_RENDERLISTED_VERTEX_COUNT:
    case IG_GFX_STATISTIC_RENDERLISTED_TRIANGLE_COUNT:
    case IG_GFX_STATISTIC_INDEXED_VERTEX_COUNT:
        supported = true;
        break;
    }
    return supported;
}
}
}

unsigned char g_dmaVu1SizeStatisticEnabled;

unsigned char g_dmaGifSizeStatisticEnabled;

namespace Gap {
namespace Gfx {

bool igPsx2VisualContext::setStatistic(unsigned int stat, bool enb)
{
    StatisticsCapture *node;

    bool supported = getStatisticCapability(stat);
    if (supported) {
        if (stat == IG_GFX_STATISTIC_DMA_VU1_SIZE) {
            g_dmaVu1SizeStatisticEnabled = enb;
        }
        if (stat == IG_GFX_STATISTIC_DMA_GIF_SIZE) {
            g_dmaGifSizeStatisticEnabled = enb;
        }
        if (stat == IG_GFX_STATISTIC_DMA_VU1_SIZE) {
        } else if (stat == IG_GFX_STATISTIC_DMA_GIF_SIZE) {
        } else if (stat == IG_GFX_STATISTIC_CAPTURE_TRIGGER) {
            for (node = (StatisticsCapture *)_statisticCaptures; node != 0; node = node->next) {
                node->active = 1;
                node->startCapture = 0;
            }
        }
    }
    return supported;
}

/* Keeps the counters of the last call and takes new ones; the first call after a reset compares with zero. */
void igPsx2VisualContext::getStatistic() {
    if (g_statisticsNeedReset != 0) {
        memset(&g_statistics, 0, sizeof(g_statistics));
        g_statisticsTime = 0;
        g_statisticsNeedReset = 0;
    }
    g_previousStatisticsTime = g_statisticsTime;
    g_previousStatistics.vertices = g_statistics.vertices;
    g_previousStatistics.primitives = g_statistics.primitives;
    g_previousStatistics.textureBinds = g_statistics.textureBinds;
    g_previousStatistics.textureMemoryUsed = g_statistics.textureMemoryUsed;
    g_previousStatistics.textureMemoryFree = g_statistics.textureMemoryFree;
    g_previousStatistics.framesTimed = g_statistics.framesTimed;
    g_previousStatistics.vsyncs = g_statistics.vsyncs;
    g_previousStatistics.stateSends = g_statistics.stateSends;
    g_previousStatistics.functionTablesSent = g_statistics.functionTablesSent;
    g_previousStatistics.lightingFunctionsSent = g_statistics.lightingFunctionsSent;
    g_previousStatistics.lightsSent = g_statistics.lightsSent;
    g_previousStatistics.gifTagsSent = g_statistics.gifTagsSent;
    g_previousStatistics.vertexFormatsSent = g_statistics.vertexFormatsSent;
    g_previousStatistics.blendMatricesSent = g_statistics.blendMatricesSent;
    g_previousStatistics.gsRegistersSent = g_statistics.gsRegistersSent;
    g_previousStatistics.vuBufferLayoutsSent = g_statistics.vuBufferLayoutsSent;
    g_previousStatistics.passSetupsSent = g_statistics.passSetupsSent;
    g_previousStatistics.lightingSwitches = g_statistics.lightingSwitches;
    g_previousStatistics.materialSets = g_statistics.materialSets;
    g_previousStatistics.lightingModeSets = g_statistics.lightingModeSets;
    g_previousStatistics.lightSets = g_statistics.lightSets;
    g_previousStatistics.lightSwitches = g_statistics.lightSwitches;
    g_previousStatistics.colourModeChanges = g_statistics.colourModeChanges;
    g_previousStatistics.primitiveChanges = g_statistics.primitiveChanges;
    g_previousStatistics.capabilityChanges = g_statistics.capabilityChanges;
    g_previousStatistics.vif1InterruptCount = g_statistics.vif1InterruptCount;
    g_previousStatistics.gifInterruptCount = g_statistics.gifInterruptCount;
    g_previousStatistics.vif1DmaCount = g_statistics.vif1DmaCount;
    g_previousStatistics.vif1PartialPackets = g_statistics.vif1PartialPackets;
    g_previousStatistics.vif1DmaQuadwords = g_statistics.vif1DmaQuadwords;
    g_previousStatistics.vif1DmaTime = g_statistics.vif1DmaTime;
    g_previousStatistics.gifDmaCount = g_statistics.gifDmaCount;
    g_previousStatistics.gifPartialPackets = g_statistics.gifPartialPackets;
    g_previousStatistics.gifDmaQuadwords = g_statistics.gifDmaQuadwords;
    g_previousStatistics.gifDmaTime = g_statistics.gifDmaTime;
    g_previousStatistics.dmaOverlapTime = g_statistics.dmaOverlapTime;
    g_previousStatistics.frameTimeTotal = g_statistics.frameTimeTotal;
    g_previousStatistics.frameTimeMin = g_statistics.frameTimeMin;
    g_previousStatistics.frameTimeMax = g_statistics.frameTimeMax;
    g_previousStatistics.unusedWaitTime0 = g_statistics.unusedWaitTime0;
    g_previousStatistics.unusedWaitTime1 = g_statistics.unusedWaitTime1;
    g_previousStatistics.unusedWaitTime2 = g_statistics.unusedWaitTime2;
    g_previousStatistics.dmaWaitTime = g_statistics.dmaWaitTime;
    g_previousStatistics.swapWaitTime = g_statistics.swapWaitTime;
    g_previousStatistics.finishWaitTime = g_statistics.finishWaitTime;
    g_previousStatistics.unusedWaitTime3 = g_statistics.unusedWaitTime3;
    g_previousStatistics.sleepTime = g_statistics.sleepTime;
    g_previousStatistics.unused = g_statistics.unused;
    g_previousStatistics.displayListVertices = g_statistics.displayListVertices;
    g_previousStatistics.displayListPrimitives = g_statistics.displayListPrimitives;
    g_previousStatistics.fastPathVertices = g_statistics.fastPathVertices;
    g_previousStatistics.fastLitPathVertices = g_statistics.fastLitPathVertices;
    g_previousStatistics.litPathVertices = g_statistics.litPathVertices;
    g_previousStatistics.vu1BlendVertices = g_statistics.vu1BlendVertices;
    g_previousStatistics.vu0BlendVertices = g_statistics.vu0BlendVertices;
    g_previousStatistics.vu1MultiPassVertices = g_statistics.vu1MultiPassVertices;
    g_previousStatistics.indexedVertices = g_statistics.indexedVertices;
    p2GetStatistics(&g_statistics);
}

#define DELTA(field) ((float)(g_statistics.field - g_previousStatistics.field))

/* One statistic of the frames between the last two getStatistic calls, most as an average for a frame, times in
 * milliseconds and DMA sizes in bytes; -1 for one the context does not keep or when no frame passed. The counts the
 * context keeps itself start again when they are read. */
float igPsx2VisualContext::getStatisticValue(int stat) {
    float result = -1.0f;
    float elapsed = DELTA(framesTimed);
    if (!(elapsed <= 0.0f)) {
        switch (stat) {
        case IG_GFX_STATISTIC_FRAME_COUNT: result = elapsed; break;
        case IG_GFX_STATISTIC_VSYNC_COUNT: result = DELTA(vsyncs); break;
        case IG_GFX_STATISTIC_VERTEX_COUNT: result = DELTA(vertices) / elapsed; break;
        case IG_GFX_STATISTIC_TRIANGLE_COUNT: result = DELTA(primitives) / elapsed; break;
        case IG_GFX_STATISTIC_DRAWING_TIME: result = (1000.0f * (DELTA(frameTimeTotal) / (float)TICKS_PER_SECOND)) / elapsed; break;
        case IG_GFX_STATISTIC_BEST_TIME: result = 1000.0f * ((float)g_statistics.frameTimeMin / (float)TICKS_PER_SECOND); break;
        case IG_GFX_STATISTIC_WORST_TIME: result = 1000.0f * ((float)g_statistics.frameTimeMax / (float)TICKS_PER_SECOND); break;
        case IG_GFX_STATISTIC_TEXTURE_COUNT: result = DELTA(textureBinds) / elapsed; break;
        case IG_GFX_STATISTIC_GIF_INT_COUNT: result = DELTA(gifInterruptCount) / elapsed; break;
        case IG_GFX_STATISTIC_VIF1_INT_COUNT: result = DELTA(vif1InterruptCount) / elapsed; break;
        case IG_GFX_STATISTIC_TEXTURE_ALLOCATED: result = (float)g_textureBytesAllocated; break;
        case IG_GFX_STATISTIC_DMA_VU1_TIME: result = (1000.0f * (DELTA(vif1DmaTime) / (float)TICKS_PER_SECOND)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_VU1_SIZE: result = (16.0f * DELTA(vif1DmaQuadwords)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_VU1_COUNT: result = DELTA(vif1DmaCount) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_GIF_TIME: result = (1000.0f * (DELTA(gifDmaTime) / (float)TICKS_PER_SECOND)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_GIF_SIZE: result = (16.0f * DELTA(gifDmaQuadwords)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_GIF_COUNT: result = DELTA(gifDmaCount) / elapsed; break;
        case IG_GFX_STATISTIC_REMAIN_TIME: result = 1000.0f * ((DELTA(swapWaitTime) / elapsed) / (float)TICKS_PER_SECOND); break;
        case IG_GFX_STATISTIC_WAIT_TIME: {
            float sum = DELTA(unusedWaitTime0) / elapsed;
            sum = sum + DELTA(unusedWaitTime1) / elapsed;
            sum = sum + DELTA(unusedWaitTime2) / elapsed;
            sum = sum + DELTA(dmaWaitTime) / elapsed;
            sum = sum + DELTA(finishWaitTime) / elapsed;
            sum = sum + DELTA(unusedWaitTime3) / elapsed;
            sum = sum + DELTA(sleepTime) / elapsed;
            result = 1000.0f * (sum / (float)TICKS_PER_SECOND);
            break;
        }
        case IG_GFX_STATISTIC_STATE_CHANGE_COUNT: result = DELTA(capabilityChanges) / elapsed; break;
        case IG_GFX_STATISTIC_STATE_VALIDATE_COUNT: result = DELTA(stateSends) / elapsed; break;
        case IG_GFX_STATISTIC_RESIZE_CLUT: result = (float)p2GetPoolAllocated(P2_POOL_IMAGE); break;
        case IG_GFX_STATISTIC_RESIZE_DMAPREDICATE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_PREDICATE); break;
        case IG_GFX_STATISTIC_RESIZE_DMACOMPLETION: result = (float)p2GetPoolAllocated(P2_POOL_DMA_COMPLETION); break;
        case IG_GFX_STATISTIC_RESIZE_FINISH: result = (float)p2GetPoolAllocated(P2_POOL_FINISH); break;
        case IG_GFX_STATISTIC_RESIZE_TEXTURE: result = (float)p2GetPoolAllocated(P2_POOL_TEXTURE); break;
        case IG_GFX_STATISTIC_RESIZE_VIF0: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0); break;
        case IG_GFX_STATISTIC_RESIZE_VIF1: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1); break;
        case IG_GFX_STATISTIC_RESIZE_GIF: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF); break;
        case IG_GFX_STATISTIC_RESIZE_VIF0_SIZE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0_SIZE); break;
        case IG_GFX_STATISTIC_RESIZE_VIF1_SIZE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1_SIZE); break;
        case IG_GFX_STATISTIC_RESIZE_GIF_SIZE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF_SIZE); break;
        case IG_GFX_STATISTIC_RESIZE_STATE_CACHE: result = (float)p2GetPoolAllocated(P2_POOL_STATE_CACHE); break;
        case IG_GFX_STATISTIC_RESIZE_MULTIPASS: result = (float)p2GetPoolAllocated(P2_POOL_MULTIPASS); break;
        case IG_GFX_STATISTIC_PARTICLE_UPDATE_COUNT: result = (float)g_particleUpdateCount / elapsed; g_particleUpdateCount = 0; break;
        case IG_GFX_STATISTIC_PARTICLE_COUNT: result = (float)g_particleCount / elapsed; g_particleCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_COLOR: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_LIGHTING: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_VERTEXBLENDING: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_SHADEMODE: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_RENDERLISTED_VERTEX_COUNT: result = DELTA(displayListVertices) / elapsed; break;
        case IG_GFX_STATISTIC_RENDERLISTED_TRIANGLE_COUNT: result = DELTA(displayListPrimitives) / elapsed; break;
        case IG_GFX_STATISTIC_INDEXED_VERTEX_COUNT: result = DELTA(indexedVertices) / elapsed; break;
        }
        if (stat >= IG_GFX_STATISTIC_REDUNDANT_START && stat <= IG_GFX_STATISTIC_REDUNDANT_END) {
            result = (float)redundantCount(stat) / elapsed;
            redundantCount(stat) = 0;
        }
    }
    if (result == -1.0f) {
        if (stat == IG_GFX_STATISTIC_TEXMEM_SIZE) {
            p2Statistics snapshot;
            p2GetStatistics(&snapshot);
            result = (float)snapshot.textureMemoryUsed;
        } else if (stat == IG_GFX_STATISTIC_TEXMEMFREE_SIZE) {
            p2Statistics snapshot;
            p2GetStatistics(&snapshot);
            result = (float)snapshot.textureMemoryFree;
        }
    }
    return result;
}
#undef DELTA

/* Forgets the captures and clears the redundant-state counters, all but the last (a bug of the original). */
void igPsx2VisualContext::resetStatisticCaptures() {
    int i;
    _statisticCaptures = 0;
    i = 0;
    do {
        g_redundantCounts[i] = 0;
    } while (++i < IG_GFX_STATISTIC_REDUNDANT_END - IG_GFX_STATISTIC_REDUNDANT_START);
}

/* Releases every capture of the context's list and forgets it. */
void igPsx2VisualContext::releaseStatisticCaptures(int keepStorage) {
    StatisticsCapture *capture;
    StatisticsCapture *next;
    igStringObj *name;

    capture = (StatisticsCapture *)_statisticCaptures;
    if (capture != 0) {
        do {
            name = capture->name;
            next = capture->next;
            name->release();
            ((igMemoryPoolView *)this->getStatisticsMemoryPool())->Free(capture);
        } while (next != 0);
    }
    _statisticCaptures = 0;
}
}
}

#define REPORT(args) { igReport_Printf args; igReport_Flush(); }
#define PER_FRAME(field) ((int)((capture->end.field - capture->start.field) / frameCount))
#define DMA_MS(field) (1000.0f * (__floatdisf(capture->end.field - capture->start.field) / (float)9216000) / frameCount)
#define PERCENT(part, whole) (100.0f * ((float)(part) / (float)(whole)))

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::printStatisticCapture(StatisticsCapture *capture) {
    int frameCount;
    int internalFrames;
    int vsyncs;
    int vertices;
    int polygons;
    float strip;
    float vu1Time;
    float gifTime;
    float totalTime;
    float dmaCount;
    float listedVertices;
    float listedPolygons;
    int fastPath;
    int litPath;
    int fastLitPath;
    int vu0Blend;
    int vu1Blend;
    int multipass;
    float ratio;
    int programSize;
    int heapSize;
    int stackSize;
    int stateCount;
    int validations;
    int path;
    int prePath;
    int lighting;
    int giftag;
    int state;
    int blending;
    int gsRegister;
    int memoryLayout;
    int multipassState;
    int lightingState;
    int material;
    int materialMode;
    int light;
    int lightState;
    int byGlobalColor;
    int byPrimitive;

    {
        int text = (int)capture->name->_buffer;
        if (text == 0) text = (int)g_stringObjEmptyText;
        REPORT(("\nCapture report for %d (%s)\n--------------------------------\n", capture->index, text))
    }
    frameCount = capture->frameCount;
    internalFrames = (int)(capture->end.framesTimed - capture->start.framesTimed);
    vsyncs = (int)(capture->end.vsyncs - capture->start.vsyncs);
    REPORT(("Frame Count : %d (internal frame count %d)\n", frameCount, internalFrames))
    REPORT(("Frame Rate : %2.02f ( vsync %d approx.)\n", (double)(60.0f * (float)internalFrames / (float)vsyncs), vsyncs))
    REPORT(("\n"))
    vertices = PER_FRAME(vertices);
    polygons = PER_FRAME(primitives);
    if (polygons == 0) polygons = 1;
    strip = (float)vertices / (float)polygons;
    if (vertices == 0) vertices = 1;
    REPORT(("1. Geometry\n"))
    REPORT(("   Average Polygon Count %d\n", polygons))
    REPORT(("   Average Vertex Count %d\n", vertices))
    REPORT(("   Strip Coefficient %2.04f %%", (double)strip))
    if (strip >= 2.9f) {
        REPORT(("(%s)\n", "Extremely poor strip efficiency"))
    } else if (strip >= 2.3f) {
        REPORT(("(%s)\n", "Bad strip efficiency"))
    } else if (strip >= 1.5f) {
        REPORT(("(%s)\n", "Average strip efficiency"))
    } else {
        REPORT(("(%s)\n", "Good strip efficiency"))
    }
    REPORT(("\n"))
    vu1Time = DMA_MS(vif1DmaTime);
    gifTime = DMA_MS(gifDmaTime);
    totalTime = DMA_MS(dmaOverlapTime);
    dmaCount = __floatdisf(capture->end.vif1DmaCount - capture->start.vif1DmaCount) / (float)frameCount;
    REPORT(("2. DMAs\n"))
    REPORT(("   Average VU1 Dma time %2.04f ms\n", (double)vu1Time))
    REPORT(("   Average VU1 Dma count %f \n", (double)dmaCount))
    REPORT(("   Average GIF Dma time %2.04f ms", (double)gifTime))
    if (gifTime <= 0.000001f) {
        REPORT(("(%s)\n", "No texture is being paged"))
    } else {
        REPORT(("(%s)\n", "Texture is being paged"))
        REPORT(("   Average GIF Dma count %f \n", (double)dmaCount))
    }
    REPORT(("   Average VU1+GIF Dma time %2.04f ms\n", (double)totalTime))
    REPORT(("\n"))
    listedVertices = PERCENT(PER_FRAME(displayListVertices), vertices);
    listedPolygons = PERCENT(PER_FRAME(displayListPrimitives), polygons);
    REPORT(("3. percentage render list-ed %0.02f %%(based on vertices)\n", (double)listedVertices))
    REPORT(("   percentage render list-ed %0.02f %%(based on polys)\n", (double)listedPolygons))
    if (listedVertices > 70.0f) {
        REPORT(("   %s\n", "Good use of render lists."))
    } else if (listedVertices > 40.0f) {
        REPORT(("   %s\n", "Use more render list for your geometry."))
    } else {
        REPORT(("   %s\n", "You need to use render list for your geometry."))
    }
    REPORT(("\n"))
    fastPath = PER_FRAME(fastPathVertices);
    litPath = PER_FRAME(litPathVertices);
    fastLitPath = PER_FRAME(fastLitPathVertices);
    vu0Blend = PER_FRAME(vu0BlendVertices);
    vu1Blend = PER_FRAME(vu1BlendVertices);
    multipass = PER_FRAME(vu1MultiPassVertices);
    REPORT(("4. Path usage\n"))
    REPORT(("   Fast path percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(fastPath, vertices), fastPath))
    REPORT(("   Lit path percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(litPath, vertices), litPath))
    REPORT(("   Fast lit path percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(fastLitPath, vertices), fastLitPath))
    REPORT(("   VU0 vertex blending percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(vu0Blend, vertices), vu0Blend))
    REPORT(("   VU1 vertex blending percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(vu1Blend, vertices), vu1Blend))
    REPORT(("   VU1 MultiPass percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(multipass, vertices), multipass))
    if (vu0Blend + vu1Blend != 0) {
        ratio = PERCENT(vu0Blend, vu0Blend + vu1Blend);
        REPORT(("   VU0 / VU1 percentage %0.02f %%", (double)ratio))
        if (ratio < 50.0f) {
            REPORT(("(Vertex blending runs more on VU1 than VU0)\n"))
        } else {
            REPORT(("(Vertex blending runs more on VU0 than VU1)\n"))
        }
    }
    if (litPath != 0) {
        ratio = PERCENT(fastLitPath, litPath);
        REPORT(("   Fast / Lit percentage %0.02f %%", (double)ratio))
        if (ratio < 50.0f) {
            REPORT(("(Lighting is run mostly in slow mode)\n"))
        } else {
            REPORT(("(Lighting is run mostly in fast mode)\n"))
        }
    }
    REPORT(("\n"))
    struct mallinfo mi = mallinfo();
    heapSize = (int)_heap_size;
    programSize = (int)_end;
    stackSize = (int)_stack_size;
    if (heapSize == -1) {
        int used = mi.uordblks + (programSize + stackSize);
        int probeSize = 0x2000400 - used;
        if (used <= 0) {
            heapSize = 0x8000000;
        } else {
            void *probe = Memory_SystemAllocate(probeSize);
            if (probe == 0) {
                heapSize = 0x2000000;
            } else {
                heapSize = 0x8000000;
                Memory_SystemFree(probe);
            }
        }
    }
    heapSize = heapSize - programSize - stackSize;
    REPORT(("5. Memory usage\n"))
    REPORT(("   Program size %.2f Mb\n", (double)((float)programSize * (1.0f / 1048576.0f))))
    REPORT(("   Stack size %.2f Mb\n", (double)((float)stackSize * (1.0f / 1048576.0f))))
    REPORT(("   Heap size %.2f Mb\n", (double)((float)heapSize * (1.0f / 1048576.0f))))
    REPORT(("   Total size %.0f Mb\n", (double)((float)(heapSize + (programSize + stackSize)) * (1.0f / 1048576.0f))))
    REPORT(("   Heap used %.0f bytes (%.0f bytes)\n", (double)(float)mi.uordblks, (double)(float)mi.arena))
    REPORT(("   Heap available %.0f bytes\n", (double)(float)(heapSize - mi.uordblks)))
    REPORT(("\n"))
    stateCount = PER_FRAME(capabilityChanges);
    validations = PER_FRAME(stateSends);
    path = PER_FRAME(functionTablesSent);
    prePath = PER_FRAME(lightingFunctionsSent);
    lighting = PER_FRAME(lightsSent);
    giftag = PER_FRAME(gifTagsSent);
    state = PER_FRAME(vertexFormatsSent);
    blending = PER_FRAME(blendMatricesSent);
    gsRegister = PER_FRAME(gsRegistersSent);
    memoryLayout = PER_FRAME(vuBufferLayoutsSent);
    multipassState = PER_FRAME(passSetupsSent);
    lightingState = PER_FRAME(lightingSwitches);
    material = PER_FRAME(materialSets);
    materialMode = PER_FRAME(lightingModeSets);
    light = PER_FRAME(lightSets);
    lightState = PER_FRAME(lightSwitches);
    byGlobalColor = PER_FRAME(colourModeChanges);
    byPrimitive = PER_FRAME(primitiveChanges);
    REPORT(("6. State management\n"))
    REPORT(("   Average vertex per state change %.04f (count %d)\n", (double)((float)vertices / (float)stateCount), stateCount))
    REPORT(("   State validation per frame %d\n", validations))
    if (validations != 0) {
        REPORT(("      Path         %d (%3.1f %%)\n", path, (double)PERCENT(path, validations)))
        REPORT(("         By global color       %d\n", byGlobalColor))
        REPORT(("         By changing primitive %d\n", byPrimitive))
        REPORT(("      PrePath      %d (%3.1f %%)\n", prePath, (double)PERCENT(prePath, validations)))
        REPORT(("      Giftag       %d (%3.1f %%)\n", giftag, (double)PERCENT(giftag, validations)))
        REPORT(("      State        %d (%3.1f %%)\n", state, (double)PERCENT(state, validations)))
        REPORT(("      Blending     %d (%3.1f %%)\n", blending, (double)PERCENT(blending, validations)))
        REPORT(("      GSRegister   %d (%3.1f %%)\n", gsRegister, (double)PERCENT(gsRegister, validations)))
        REPORT(("      MemoryLayout %d (%3.1f %%)\n", memoryLayout, (double)PERCENT(memoryLayout, validations)))
        REPORT(("      Multipass    %d (%3.1f %%)\n", multipassState, (double)PERCENT(multipassState, validations)))
        REPORT(("      Lighting     %d (%3.1f %%)\n", lighting, (double)PERCENT(lighting, validations)))
        REPORT(("         Lighting State %d\n", lightingState))
        REPORT(("         Material       %d\n", material))
        REPORT(("         MaterialMode   %d\n", materialMode))
        REPORT(("         Light          %d\n", light))
        REPORT(("         Light State    %d\n", lightState))
    }
    REPORT(("\n"))
    REPORT(("7. Internal struct size\n"))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_CLUT_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_IMAGE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMAPREDICATE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_PREDICATE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMACOMPLETION_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_COMPLETION)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_FINISH_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_FINISH)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_TEXTURE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_TEXTURE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_SIZE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0_SIZE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_SIZE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1_SIZE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_SIZE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF_SIZE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_STATE_CACHE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_STATE_CACHE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_MULTIPASS_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_MULTIPASS)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_RENDERLIST_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DISPLAY_LIST)))
    REPORT(("\n"))
}
}
}
#undef REPORT
#undef PER_FRAME
#undef DMA_MS
#undef PERCENT

namespace Gap {
namespace Gfx {

/* Reads the registry's STATISTICS_CAPTURE_<n> sections (n from 0 while a section exists) into the context's list of
 * captures, newest first. */
void igPsx2VisualContext::loadStatisticCaptures() {
    ::igRegistry *registry;
    int index;
    int section;
    StatisticsCapture *capture;
    int a1;
    igSmartPointer<igStringObj> sectionName((igStringObj *)igStringObj_Create((int)this->getStatisticsMemoryPool()));
    igSmartPointer<igStringObj> indexText((igStringObj *)igStringObj_Create((int)this->getStatisticsMemoryPool()));
    registry = g_objectSystem->configRegistry;
    index = 0;
    igStringObj_Set(sectionName, "STATISTICS_CAPTURE_");
    igStringObj_SetInt((int)indexText.p, 0, "%d");
    { int y = indexText->_length; int x = sectionName->_length;
    a1 = indexText->_buffer;
    if (a1 == 0) a1 = (int)g_stringObjEmptyText;
    igStringObj_Insert(sectionName, (char *)a1, x, y); }
    while ((section = ((Gap::Core::igRegistry *)registry)->findSection((char *)(sectionName->_buffer == 0 ? (int)g_stringObjEmptyText : sectionName->_buffer), 0)) != -1) {
        capture = (StatisticsCapture *)((igMemoryPoolView *)this->getStatisticsMemoryPool())->Allocate(sizeof(StatisticsCapture));
        if (capture == 0) break;
        capture->active = 1;
        capture->index = index;
        igGetRegistryValue_Int(registry, section, "numCapture", &capture->frameCount, 1, 0);
        igGetRegistryValue_Int(registry, section, "startCapture", &capture->startCapture, -1 - capture->frameCount, 0);
        capture->name = (igStringObj *)igStringObj_Create((int)this->getStatisticsMemoryPool());
        igGetRegistryValue_StringObj(registry, section, "stringCapture", &capture->name, "", 0);
        index += 1;
        capture->next = (StatisticsCapture *)_statisticCaptures;
        _statisticCaptures = (int)capture;
        igStringObj_SetInt((int)indexText.p, index, "%d");
        igStringObj_Set(sectionName, "STATISTICS_CAPTURE_");
        { int y = indexText->_length; int x = sectionName->_length;
        a1 = indexText->_buffer;
        if (a1 == 0) a1 = (int)g_stringObjEmptyText;
        igStringObj_Insert(sectionName, (char *)a1, x, y); }
    }
}
}
}

/* Gives a texture record its defaults: format 7, linear filters, repeat wrapping, no size, images or GS
 * textures, and no colour table. */
void igPsx2TextureRecord_Reset(igPsx2TextureRecord *record) {
    record->format = 7;
    record->minFilter = 1;
    record->magFilter = 1;
    record->wrapU = 1;
    record->wrapV = 1;
    record->clampRegion[0] = 0;
    record->clampRegion[1] = 0x20;
    record->clampRegion[2] = 0;
    record->clampRegion[3] = 0x20;
    record->source = 0;
    record->width = -1;
    record->height = -1;
    record->depth = -1;
    record->sourceImage.clear();
    record->image.clear();
    record->mipImages = 0;
    record->mipCount = 0;
    record->sharedClut = -1;
    record->bufferIndex = 0;
    record->clut = -1;
    record->buffers = 0;
    record->buffer = 0;
    record->state = 0;
    record->stateChanged = 1;
    record->reload = 1;
    record->stage = -1;
}

/* Releases a texture record's images, its mip level array and its table of GS textures; the GS textures
 * themselves are the caller's. */
void igPsx2TextureRecord_ReleaseImages(igPsx2TextureRecord *record) {
    unsigned int i;
    record->image.clear();
    record->sourceImage.clear();
    i = 0;
    if (record->mipImages != 0) {
        for (; i < record->mipCount; i++) {
            record->mipImages[i].clear();
        }
        Memory_FreeBuffer(record->mipImages);
    }
    if (record->buffers != 0) {
        Memory_FreeBuffer(record->buffers);
    }
    record->mipCount = 0;
}

int igPsx2TextureFormat_GetP2Format(int format) {
    if (format & IG_GFX_TEXTURE_FORMAT_X_8) {
        return g_p2IndexedTextureFormats[format & 0xFFFF];
    }
    return g_p2TextureFormats[format];
}

namespace Gap {
namespace Gfx {

/* Builds the texture pool, sized by the registry value IG_GFX_VC_TEXTURE_ARRAY_SIZE, and the list of loaded
 * textures, and clears the current-texture state and the stage enables. */
void igPsx2VisualContext::initializeTextures() {
    int textureArraySize;
    igPsx2TexturePool *pool;
    int i;
    textureArraySize = 0x40;
    igGetRegistryValue_Int(g_objectSystem->configRegistry, 4, "IG_GFX_VC_TEXTURE_ARRAY_SIZE", &textureArraySize, 0x40, 0);
    pool = new ((igMemoryPoolView *)this->getListMemoryPool()) igPsx2TexturePool(textureArraySize, "IG_GFX_VC_TEXTURE_ARRAY_SIZE");
    _pTexList = (int)pool;
    _currentTex = -1;
    _iNextFreeTexID = 1;
    i = 0;
    do {
        _texEnable[i] = 0;
        i++;
    } while (i < 16);
    _pTexLoadedList = (Gap::Core::igIntList *)igIntList_Create((int)this->getListMemoryPool());
    _pTexLoadedList->release();
}

void igPsx2VisualContext::uninitializeTextures(int keepLists) {
    int index;
    igPsx2TexturePool *pool;
    index = ((igPsx2TexturePool *)_pTexList)->capacity - 1;
    for (; index > -1; index--) {
        if (((igPsx2TexturePool *)_pTexList)->isIndexAllocated(index)) {
            deleteTexture(index);
        }
    }
    if (keepLists != 0) {
        _pTexLoadedList->_count = 0;
        if ((_pTexLoadedList->_count > 0) == false) {
            ((Gap::Core::igDataList *)_pTexLoadedList.p)->setCapacity(0, 4);
        }
    } else {
        pool = (igPsx2TexturePool *)_pTexList;
        delete pool;
        _pTexList = 0;
        _pTexLoadedList = 0;
    }
    if (_iCLUT_A8 != -1) deleteClut(_iCLUT_A8);
    if (_iCLUT_I8 != -1) deleteClut(_iCLUT_I8);
    if (_iCLUT_IA16 != -1) deleteClut(_iCLUT_IA16);
    if (_pCLUT_I8 != 0) {
        Memory_FreeBuffer((void *)_pCLUT_I8);
        _pCLUT_I8 = 0;
    }
    if (_pCLUT_A8 != 0) {
        Memory_FreeBuffer((void *)_pCLUT_A8);
        _pCLUT_A8 = 0;
    }
    if (_pCLUT_IA16 != 0) {
        Memory_FreeBuffer((void *)_pCLUT_IA16);
        _pCLUT_IA16 = 0;
    }
    freeFrameBufferTextures(keepLists);
}

void igPsx2VisualContext::createFrameBufferTextures() {
    /* matching construct: variant search — decl order [3, 2, 1, 0]; the unit compiler (combat build -O3 -Iinclude) assigns stack slots and registers in declaration order, the reverse of the 2001 default */
    int displayWidth;
    int displayHeight;
    int colorFormat;
    int depthFormat;

    freeFrameBufferTextures(0);
    p2GetDisplaySize(&displayWidth, &displayHeight, &colorFormat, &depthFormat);
    _frameBufferTexture[0] = (int)p2LoadTexture(0, displayWidth, displayHeight, colorFormat, 1);
    _frameBufferTexture[1] = (int)p2LoadTexture(0, displayWidth, displayHeight, colorFormat, 2);
    _frameBufferTexture[2] = (int)p2LoadTexture(0, displayWidth, displayHeight, depthFormat, 3);
}

void igPsx2VisualContext::freeFrameBufferTextures(int keepTextures) {
    int texture;
    int texture2;
    int texture3;

    if (keepTextures == 0) {
        texture = _frameBufferTexture[0];
        if (texture != 0) {
            p2FreeTexture((P2Texture *)texture);
            _frameBufferTexture[0] = 0;
        }
        texture2 = _frameBufferTexture[1];
        if (texture2 != 0) {
            p2FreeTexture((P2Texture *)texture2);
            _frameBufferTexture[1] = 0;
        }
        texture3 = _frameBufferTexture[2];
        if (texture3 != 0) {
            p2FreeTexture((P2Texture *)texture3);
            _frameBufferTexture[2] = 0;
        }
    }
}

int igPsx2VisualContext::getAvailableTextureMemory(int which) const {
    return 0;
}

void igPsx2VisualContext::setTextureStageState(int stage, bool enable) {
    int n;
    int j;
    if (stage < 15) {
        n = stage;
    } else {
        n = 15;
    }
    if (n < 8) {
        if (_texEnable[n] == enable) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_0 + n) += 1;
        }
    }
    _texEnable[n] = enable;
    if (n > 1) {
        j = n - 1;
    } else {
        j = 0;
    }
    p2CurrentProgram = n;
    p2CurrentGsRegisters = &p2GsRegisterSets[j];
    if (enable) {
        p2EnableCapability(P2_CAP_TEXTURE);
    } else {
        p2DisableCapability(P2_CAP_TEXTURE);
    }
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

bool igPsx2VisualContext::getTextureStageState(int stage) const {
    return _texEnable[stage < 15 ? stage : 15];
}

int igPsx2VisualContext::createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode) {
    return allocateTexture(width, height, format, source, textureMode, 1);
}

int igPsx2VisualContext::createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode, unsigned int imageCount)
{
    return allocateTexture(width, height, format, source, textureMode, imageCount);
}

/* matching construct: the empty-class argument writes the byte retail stores on the stack before the call */
inline void adoptNewImage(igSmartPointer<igImage> &image, AdoptReference)
{
    image.release();
    image.p = igImage::_instantiateFromPool(0);
}

inline void adoptNewImage(igSmartPointer<igImage> &image, igMemoryPoolView *pool)
{
    image.release();
    image.p = igImage::_instantiateFromPool(pool);
}

int igPsx2VisualContext::allocateTexture(int width, int height, int format, int source, unsigned int textureMode, unsigned int imageCount)
{
    igPsx2TexturePool *pool = ((igPsx2TexturePool *)_pTexList);
    int index;
    unsigned int mipLevels;
    igPsx2TextureRecord *entry;
    int i;

    index = pool->getFreeElement();
    if (imageCount == 0) {
        imageCount = 1;
    }
    entry = &((igPsx2TexturePool *)_pTexList)->elements[index];
    mipLevels = imageCount - 1;
    igPsx2TextureRecord_Reset(entry);
    entry->width = width;
    entry->height = height;
    entry->format = format;
    entry->source = source;
    entry->mode = textureMode;
    entry->sourceImage.clear();
    entry->image.clear();
    entry->depth = -1;
    entry->mipCount = mipLevels > 6 ? 6 : mipLevels;
    entry->mipImages = 0;
    entry->buffers = (int *)((igMemoryPoolView *)getInternalMemoryPool())->Allocate(32);
    for (i = 0; i < 8; i++) {
        entry->buffers[i] = 0;
    }
    if (format < 0x10000) {
        g_textureBytesAllocated += (unsigned int)(g_textureFormatBytesPerPixel[format] * (width * height));
    }
    if (format >= 0x10000) {
        g_textureBytesAllocated += (g_indexedTextureFormatNibblesPerPixel[format - 0x10000] * (width * height)) >> 1;
    }
    if (entry->source == 2) {
        adoptNewImage(entry->image, AdoptReference());
        entry->image->setWidth(entry->width);
        entry->image->setHeight(entry->height);
        entry->image->setPixelFormat((IG_GFX_TEXTURE_FORMAT)entry->format);
        entry->image->setData(0, 0);
    }
    if (textureMode == 1 && mipLevels == 0) {
        int size = width < height ? width : height;
        int count = 0;

        while (size >>= 1) {
            count++;
        }
        entry->mipCount = count < 6 ? count : 6;
    }
    if (entry->mipCount != 0) {
        unsigned int mip;

        entry->mipImages = (igSmartPointer<Gap::Gfx::igImage> *)((igMemoryPoolView *)getInternalMemoryPool())->Callocate(4, 6);
        for (mip = 0; mip < 6; mip++) {
            entry->mipImages[mip].clear();
        }
    }
    entry->sharedClut = getSharedClut(format, &entry->format);
    if (entry->width < 128 && entry->width < entry->height) {
        if ((unsigned int)entry->format <= 2 || entry->format == 4 || entry->format == 6 || entry->format == 0x10000 ||
            entry->format == 0x10001) {
            entry->width = 128;
        }
    }
    return index;
}

bool igPsx2VisualContext::setTextureComponentSizeIntensityAlpha(int handle, int intensityBits, int alphaBits) {
    return 0;
}
}
}

static inline unsigned int colourBits(unsigned int r, unsigned int g, unsigned int b) {
    if (r != 0) return r;
    if (g != 0) return g;
    return b;
}
namespace Gap {
namespace Gfx {

bool igPsx2VisualContext::setTextureComponentSize(int handle, unsigned int redBits, unsigned int greenBits, unsigned int blueBits, unsigned int alphaBits) {
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[handle];
    int kind;
    unsigned int bits;

    entry->redBits = redBits;
    entry->greenBits = greenBits;
    entry->blueBits = blueBits;
    entry->alphaBits = alphaBits;
    if (redBits == 0 && greenBits == 0 && blueBits == 0 && alphaBits != 0) {
        kind = 16;
        bits = alphaBits;
    } else if (alphaBits == 0) {
        if (redBits == 0 || greenBits == 0 || blueBits == 0) {
            kind = 4;
            bits = colourBits(redBits, greenBits, blueBits);
        } else {
            kind = 2;
            bits = redBits + greenBits + blueBits;
        }
    } else {
        if (redBits == 0 || greenBits == 0 || blueBits == 0) {
            kind = 8;
            bits = colourBits(redBits, greenBits, blueBits);
            bits += alphaBits;
        } else {
            kind = 1;
            bits = redBits + greenBits + blueBits + alphaBits;
        }
    }
    switch (kind) {
    case 1:
        if (bits < 9) {
            entry->pixelFormat = 6;
        } else if (bits < 17 && alphaBits < 2) {
            entry->pixelFormat = 7;
        }
        break;
    case 2:
        if (bits == 8) {
            entry->pixelFormat = 5;
        } else if (bits == 32) {
            entry->pixelFormat = 8;
        }
        break;
    case 8:
        if (bits == 8) {
            if (alphaBits == 4) {
                entry->pixelFormat = 2;
            } else if (alphaBits == 2) {
                entry->pixelFormat = 3;
            } else if (alphaBits == 1) {
                entry->pixelFormat = 4;
            }
        }
        break;
    case 4:
        if (bits == 8) {
            entry->pixelFormat = 1;
        } else if (bits == 4) {
            entry->pixelFormat = 0;
        }
        break;
    case 16:
        if (bits == 8) {
            entry->pixelFormat = 10;
        } else if (bits == 4) {
            entry->pixelFormat = 9;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void igPsx2VisualContext::getTextureComponentSizeIntensityAlpha(int handle, int &intensityBits, int &alphaBits, bool &palletized) const {

}

void igPsx2VisualContext::getTextureComponentSize(int handle, int &redBits, int &greenBits, int &blueBits, int &alphaBits, bool &palletized) const {
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[handle];

    redBits = entry->redBits;
    greenBits = entry->greenBits;
    blueBits = entry->blueBits;
    alphaBits = entry->alphaBits;
    palletized = 0;
}

bool igPsx2VisualContext::loadTexture(int texHandle)
{
    return setTexture(texHandle, 0);
}

bool igPsx2VisualContext::setTexture(int texHandle, int stage)
{
    bool result;
    bool clutDirty;
    igPsx2ClutRecord *clut;
    int clutIndex = -1;
    igPsx2TextureRecord *entry;
    bool enabled;
    bool reload;
    int isTarget;

    if (texHandle == -1) {
        p2MarkTextureStage(stage);
        return false;
    }
    entry = &((igPsx2TexturePool *)_pTexList)->elements[texHandle];
    result = true;
    clutDirty = false;
    clut = 0;
    enabled = result;
    if (g_igPsx2DisableExt_textureDisabled) {
        enabled = false;
    }
    if (!enabled) {
        return true;
    }
    if (entry->buffers[0] == 0) {
        loadTextureBuffers(entry);
    }
    if (entry->clut >= 0 || entry->sharedClut >= 0) {
        if (entry->clut >= 0) {
            clut = &((igPsx2ClutPool *)_pClutList)->elements[entry->clut];
            clutIndex = entry->clut;
        } else if (entry->sharedClut >= 0) {
            clut = &((igPsx2ClutPool *)_pClutList)->elements[entry->sharedClut];
            clutIndex = entry->sharedClut;
        }
        if (clut->clut->_clutDirty) {
            clutDirty = true;
        }
    }
    isTarget = entry != 0;
    if (isTarget) {
        isTarget = entry->source == 2;
    }
    reload = false;
    if (isTarget && entry->reload) {
        reload = true;
    }
    if (_currentTex != texHandle || entry->stage != stage || clutDirty || reload) {
        if (reload) {
            entry->reload = false;
            p2SetTextureImage((P2Texture *)entry->buffers[0], (void *)entry->image->_pImage);
        }
        applyTextureState(entry, stage, clut, clutIndex);
        entry->stage = stage;
        _currentTex = texHandle;
        result = p2BindTexture((P2Texture **)entry->buffers, stage, (unsigned char)!_texPageEnable) != 0;
    }
    return result;
}

/* Applies the wrap modes and filters of a texture record to the p2 stage and uploads its colour table, chaining the
 * palette texture into the record's buffers. Returns whether the upload succeeded. */
bool igPsx2VisualContext::applyTextureState(void *texture, int stage, void *palette, int clutHandle)
{
    bool result = true;
    igPsx2TextureRecord *record = (igPsx2TextureRecord *)texture;
    igPsx2ClutRecord *clut = (igPsx2ClutRecord *)palette;
    int registers = stage > 1 ? stage - 1 : 0;

    p2CurrentProgram = stage;
    p2CurrentGsRegisters = &p2GsRegisterSets[registers];
    if (_currentTextureClampU[stage] != record->wrapU || _currentTextureClampV[stage] != record->wrapV) {
        _currentTextureClampU[stage] = record->wrapU;
        _currentTextureClampV[stage] = record->wrapV;
        if (!_globalWrapState) {
            p2SetTextureClamp(g_p2TextureWraps[record->wrapU], g_p2TextureWraps[record->wrapV], record->clampRegion[0], record->clampRegion[1], record->clampRegion[2], record->clampRegion[3], _bTextureColorComponent);
        }
    }
    if (!_textureStateFilter) {
        int filter = (record->magFilter << 16) | record->minFilter;
        if (_currentTextureFilter[stage] != filter) {
            _currentTextureFilter[stage] = filter;
            p2SetTextureFilter(g_p2TextureFilters[record->magFilter], g_p2TextureFilters[record->minFilter]);
        }
    }
    if (clut != 0) {
        clut->state = 5;
        result = uploadClut(clutHandle);
        if (result) {
            record->buffers[record->bufferIndex] = (int)p2GetImageTexture((p2Image *)clut->image);
            p2SetTexturePalette((P2Texture *)record->buffers[0], (P2Texture *)record->buffers[record->bufferIndex]);
        }
    }
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
    return result;
}

/* Makes the GS textures of a record that has none: level 0 from its image, then each mip level, generated from the
 * level above when the record asked for generated levels (mode bit 0) and taken from mipImages otherwise. */
void igPsx2VisualContext::loadTextureBuffers(igPsx2TextureRecord *entry)
{
    int level = 0;
    int format;
    int count;

    if (Gap::Gfx::igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
        format = g_p2IndexedTextureFormats[entry->format - 0x10000];
    } else {
        format = g_p2TextureFormats[entry->format];
    }
    entry->buffers[0] = (int)p2LoadTexture((void *)(entry->image != 0 ? entry->image->_pImage : 0), entry->width, entry->height, format, 0);
    level++;
    count = entry->mipCount;
    if (count != 0) {
        if (entry->mode & 1) {
            int width = entry->width;
            int height = entry->height;
            igSmartPointer<Gap::Gfx::igImage> previous(entry->image, kRetainReference);
            int i;

            for (i = 0; i < count; i++) {
                igSmartPointer<Gap::Gfx::igImage> mip(Gap::Gfx::igImage::_instantiateFromPool((igMemoryPoolView *)this->getImageMemoryPool()));
                int mipFormat;

                mip->reduce(previous);
                entry->mipImages[i] = mip;
                if (Gap::Gfx::igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
                    mipFormat = g_p2IndexedTextureFormats[entry->format - 0x10000];
                } else {
                    mipFormat = g_p2TextureFormats[entry->format];
                }
                entry->buffers[level] = (int)p2LoadTexture((void *)mip->_pImage, mip->_px, mip->_py, mipFormat, 0);
                p2ChainTexture((P2Texture *)entry->buffers[0], (P2Texture *)entry->buffers[level]);
                level++;
                width >>= 1;
                height >>= 1;
                previous = mip;
                if (width <= 0) {
                    width = 1;
                }
                if (height <= 0) {
                    height = 1;
                }
            }
            entry->mode &= ~1;
        } else {
            unsigned int i;

            for (i = 0; i < entry->mipCount; i++) {
                int mipFormat;
                Gap::Gfx::igImage *mip;

                if (Gap::Gfx::igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
                    mipFormat = g_p2IndexedTextureFormats[entry->format - 0x10000];
                } else {
                    mipFormat = g_p2TextureFormats[entry->format];
                }
                mip = entry->mipImages[i];
                entry->buffers[level] = (int)p2LoadTexture((void *)mip->_pImage, mip->_px, mip->_py, mipFormat, 0);
                p2ChainTexture((P2Texture *)entry->buffers[0], (P2Texture *)entry->buffers[level]);
                level++;
            }
        }
    }
    if (entry->clut >= 0 || entry->sharedClut >= 0) {
        entry->bufferIndex = level;
    }
}

int igPsx2VisualContext::getCurrentTexture(int stage) const {
    return _currentTex;
}

void igPsx2VisualContext::unloadTexture(int texHandle) {
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[texHandle];
    int i;

    _currentTex = -1;
    if (entry->clut >= 0) {
        if (entry->image->_pClut.p != 0) {
            freeClutImage(entry->clut);
        }
        entry->buffers[entry->bufferIndex] = 0;
    } else if (entry->sharedClut >= 0) {
        freeClutImage(entry->sharedClut);
        entry->buffers[entry->bufferIndex] = 0;
    }
    if (entry->source == 3) {
        if (entry->buffers[0] != 0) {
            p2FenceUsedTexture((P2Texture *)entry->buffers[0]);
            if (entry->buffer != 0) {
                p2FenceUsedTexture((P2Texture *)entry->buffer);
            }
        }
    } else if (entry->buffers != 0) {
        for (i = 0; i < 8; i++) {
            if (entry->buffers[i] != 0) {
                p2WaitDmaSequence(2, p2GetTextureUploadSequence((P2Texture *)entry->buffers[i]));
                p2FreeTexture((P2Texture *)entry->buffers[i]);
                entry->buffers[i] = 0;
            }
        }
    }
}

void igPsx2VisualContext::deleteTexture(int texHandle)
{
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[texHandle];
    igPsx2TexturePool *pool;

    unloadTexture(texHandle);
    if (entry->clut >= 0) {
        igPsx2Clut *clut = (igPsx2Clut *)entry->image->_pClut.p;
        if (clut != 0 && clut->_refCount_ == 0) {
            deleteClut(entry->clut);
            clut->_id = -1;
        }
    }
    if (entry->source == 3 && entry->buffers[0] != 0) {
        p2FreeTexture((P2Texture *)entry->buffers[0]);
        if (entry->buffer != 0) {
            p2FreeTexture((P2Texture *)entry->buffer);
        }
    }
    if (entry->format < 0x10000) {
        g_textureBytesAllocated += -(g_textureFormatBytesPerPixel[entry->format] * (entry->width * entry->height));
    }
    if (entry->format >= 0x10000) {
        g_textureBytesAllocated += (int)-((g_indexedTextureFormatNibblesPerPixel[entry->format - 0x10000] * (entry->width * entry->height)) >> 1);
    }
    igPsx2TextureRecord_ReleaseImages(entry);
    pool = (igPsx2TexturePool *)_pTexList;
    pool->freeElement(texHandle);
}

bool igPsx2VisualContext::setTextureSource(int handle, igImage *image)
{
    return setTextureSource(handle, image, 0);
}

bool igPsx2VisualContext::setTextureSource(int handle, void *buffer) {
    int format;
    int bytesPerPixel;
    int pixelsPerByte;
    igPsx2TextureRecord *record;

    record = &((igPsx2TexturePool *)_pTexList)->elements[handle];
    if (record->source != 2 || record->buffers == 0) {
        return 0;
    }
    format = record->format;
    bytesPerPixel = 1;
    pixelsPerByte = 1;
    if (format < IG_GFX_TEXTURE_FORMAT_X_8) {
        bytesPerPixel = g_textureFormatBytesPerPixel[format];
    } else if (format == IG_GFX_TEXTURE_FORMAT_X_4) {
        pixelsPerByte = 2;
    }
    record->image->setData(buffer, (bytesPerPixel * (record->width * record->height)) / pixelsPerByte);
    record->reload = 1;
    return 1;
}

/* Gives a texture record its image for one mip level: the image itself, or a copy converted to the record's pixel
 * format, the PS2 component order and the record's size where it differs. Level 0 also takes the image's colour
 * table. */
bool igPsx2VisualContext::setTextureSource(int handle, igImage *image, unsigned int level)
{
    igPsx2TextureRecord *entry = ((igPsx2TexturePool *)_pTexList)->getElement(handle);
    igSmartPointer<igImage> converted((igImage *)0, kRetainReference);

    if (level > 6) {
        return false;
    }
    if (entry->buffers[0] != 0) {
        unloadTexture(handle);
    }
    if (level == 0) {
        entry->image = image;
    }
    if (entry->width < 0) {
        entry->width = image->_px;
    }
    if (entry->height < 0) {
        entry->height = image->_py;
    }
    if (entry->depth < 0) {
        entry->depth = image->_pz;
    }
    if (image->_order != IG_GFX_IMAGE_ORDER_PSX2) {
        adoptNewImage(converted, AdoptReference());
        converted->copy(image, true);
        converted->swapComponentOrder();
    }
    if (entry->format != image->_pfmt) {
        if (converted == 0) {
            adoptNewImage(converted, (igMemoryPoolView *)getImageMemoryPool());
            converted->copy(image, true);
        }
        if (image->_pfmt == IG_GFX_TEXTURE_FORMAT_RGB_565_16) {
            converted->convert(IG_GFX_TEXTURE_FORMAT_RGB_888_24, converted);
        }
        converted->convert((IG_GFX_TEXTURE_FORMAT)entry->format, converted);
    }
    bool resize = false;
    if (level == 0) {
        if (entry->width != image->_px || entry->height != image->_py) {
            resize = true;
        }
    }
    if ((entry->width & (entry->width - 1)) != 0 || (entry->height & (entry->height - 1)) != 0) {
        return false;
    }
    if (resize) {
        if (converted == 0) {
            adoptNewImage(converted, (igMemoryPoolView *)getImageMemoryPool());
            converted->copy(image, true);
        }
        converted->scale(entry->width, entry->height, converted);
    }
    if (level != 0) {
        if (converted != 0) {
            entry->mipImages[level - 1] = converted;
        } else {
            entry->mipImages[level - 1] = image;
        }
    } else {
        if (converted != 0) {
            entry->image = converted;
        }
        entry->sourceImage = image;
    }
    entry->state = 0;
    igPsx2Clut *clut = (igPsx2Clut *)entry->image->_pClut.p;
    if (clut != 0) {
        int id = clut->_id;
        if (id == -1) {
            int entryCount = clut->_numEntries;
            int layout = 1;
            if (entry->format == IG_GFX_TEXTURE_FORMAT_X_4) {
                layout = 0;
            }
            entry->clut = createClut(entryCount, layout);
            clut->_id = entry->clut;
        } else if (entry->clut == -1) {
            entry->clut = id;
        }
        if (entry->clut == -1) {
            return false;
        }
        setClut(entry->clut, clut);
    } else if (entry->sharedClut == -1) {
        entry->clut = -1;
    }
    return true;
}

igImage *igPsx2VisualContext::getTextureImage(int handle) const {
    return textureAt((igPsx2TexturePool *)_pTexList, handle)->sourceImage;
}

bool igPsx2VisualContext::setTextureSource(int handle, int srcHandle) {
    return 0;
}

void igPsx2VisualContext::setTextureMinificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) {
    if (filter == textureAt((igPsx2TexturePool *)_pTexList, handle)->minFilter) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MINIFICATION_FILTER) += 1;
    }
    textureAt((igPsx2TexturePool *)_pTexList, handle)->minFilter = filter;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->stateChanged = 1;
}

void igPsx2VisualContext::setTextureMagnificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) {
    if (filter == textureAt((igPsx2TexturePool *)_pTexList, handle)->magFilter) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MAGNIFICATION_FILTER) += 1;
    }
    textureAt((igPsx2TexturePool *)_pTexList, handle)->magFilter = filter;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->stateChanged = 1;
}

IG_GFX_TEXTURE_FILTER igPsx2VisualContext::getTextureMinificationFilter(int handle) const {
    return (IG_GFX_TEXTURE_FILTER)textureAt((igPsx2TexturePool *)_pTexList, handle)->minFilter;
}

IG_GFX_TEXTURE_FILTER igPsx2VisualContext::getTextureMagnificationFilter(int handle) const {
    return (IG_GFX_TEXTURE_FILTER)textureAt((igPsx2TexturePool *)_pTexList, handle)->magFilter;
}

void igPsx2VisualContext::setTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP wrapU, IG_GFX_TEXTURE_WRAP wrapV) {
    if (wrapU == textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapU) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_U) += 1;
    }
    if (wrapV == textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapV) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_V) += 1;
    }
    textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapU = wrapU;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapV = wrapV;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->stateChanged = 1;
}

void igPsx2VisualContext::getTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP &wrapU, IG_GFX_TEXTURE_WRAP &wrapV) const {
    wrapU = (IG_GFX_TEXTURE_WRAP)textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapU;
    wrapV = (IG_GFX_TEXTURE_WRAP)textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapV;
}

/* Gives every stage the default function (1) and coordinate source (0). */
void igPsx2VisualContext::resetTextureStages() {
    /* matching construct: variant search — decl order [1, 0]; the unit compiler (combat build -O3 -Iinclude) assigns stack slots and registers in declaration order, the reverse of the 2001 default */
    int i;

    i = 0;
    do {
        _texStageFunc[i] = 1;
        _texCoordSource[i] = 0;
        i += 1;
    } while (i < 0x10);
}

void igPsx2VisualContext::setTextureMatrixProjectiveState(int stage, unsigned char enable) {
    if (stage < 8) {
        if (_currentTextureProjectiveState[stage] == enable) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_0 + stage) = redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_0 + stage) + 1;
        }
    }
    _currentTextureProjectiveState[stage] = enable;
    if (stage == 0) {
        if (enable) {
            p2EnableCapability(0x1A);
            return;
        }
        p2DisableCapability(0x1A);
    }
}

unsigned char igPsx2VisualContext::getTextureMatrixProjectiveState(int stage) {
    return _currentTextureProjectiveState[stage];
}

void igPsx2VisualContext::setTextureStageFunc(int stage, int func) {
    int registers;
    stage = stage < 15 ? stage : 15;
    if (stage < 8) {
        if (_texStageFunc[stage] == func) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0 + stage) += 1;
        }
    }
    _texStageFunc[stage] = func;
    registers = stage > 1 ? stage - 1 : 0;
    p2CurrentProgram = stage;
    p2CurrentGsRegisters = &p2GsRegisterSets[registers];
    p2SetTextureFunction(g_p2TextureFunctions[func]);
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

void igPsx2VisualContext::setTextureFuncAndColorComponent(int function, unsigned char colorComponent) {
    setTextureStageFuncAndColorComponent(0, function, colorComponent);
}

void igPsx2VisualContext::setTextureStageFuncAndColorComponent(int stage, int function, unsigned char colorComponent) {
    int n;
    int j;

    if (stage < 15) {
        n = stage;
    } else {
        n = 15;
    }
    if (n < 8) {
        if (_texStageFunc[n] == function) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0 + n) += 1;
        }
    }
    _texStageFunc[n] = function;
    if (n > 1) {
        j = n - 1;
    } else {
        j = 0;
    }
    p2CurrentProgram = n;
    p2CurrentGsRegisters = &p2GsRegisterSets[j];
    _bTextureColorComponent = colorComponent;
    p2SetTextureFunctionAndAlpha(g_p2TextureFunctions[function], colorComponent);
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

int igPsx2VisualContext::getTextureStageFunc(int stage) const {
    return _texStageFunc[stage < 15 ? stage : 15];
}

void igPsx2VisualContext::setTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE source, int coordIndex) {
    int i;
    stage = stage < 15 ? stage : 15;
    if (stage < 8) {
        if (_texCoordSource[stage] == source) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_0 + stage) += 1;
        }
        if (_texCoordIndex[stage] == coordIndex) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_0 + stage) += 1;
        }
    }
    _texCoordSource[stage] = source;
    _texCoordIndex[stage] = coordIndex;
    if (stage > 1) {
        i = stage - 1;
    } else {
        i = 0;
    }
    p2CurrentProgram = stage;
    p2CurrentGsRegisters = &p2GsRegisterSets[i];
    switch (source) {
    case 0:
        p2DisableCapability(P2_CAP_TEXTURE_COMBINE);
        break;
    case 2:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(1);
        break;
    case 1:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(0);
        break;
    case 3:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(3);
        break;
    case 5:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(2);
        break;
    }
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
}

/* The base is kept in its own local rather than written back into the parameter; otherwise the add
 * is emitted with the operands swapped. */
void igPsx2VisualContext::getTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE &source, int &coordIndex) const {
    int i = stage < 15 ? stage : 15;
    source = (IG_GFX_TEXTURE_COORD_SOURCE)_texCoordSource[i];
    coordIndex = _texCoordIndex[i];
}

/* The shared colour table of an 8-bit intensity or alpha format: made on first use, its handle returned and the
 * palette kept in the context; *p2Format receives the GS format the texture is uploaded as. */
int igPsx2VisualContext::getSharedClut(int format, int *p2Format) {
    int palette = 0;
    int r = -1;
    switch (format) {
    case 0:
        if (_iCLUT_I8 == -1) {
            _iCLUT_I8 = createSharedClut(0, 8, &palette);
            _pCLUT_I8 = palette;
        }
        r = _iCLUT_I8;
        *p2Format = 0x10000;
        break;
    case 1:
        if (_iCLUT_A8 == -1) {
            _iCLUT_A8 = createSharedClut(8, 0, &palette);
            _pCLUT_A8 = palette;
        }
        r = _iCLUT_A8;
        *p2Format = 0x10000;
        break;
    case 3:
    case 2:
        if (_iCLUT_IA16 == -1) {
            _iCLUT_IA16 = createSharedClut(4, 4, &palette);
            _pCLUT_IA16 = palette;
        }
        *p2Format = 0x10000;
        r = _iCLUT_IA16;
        break;
    case 9:
        *p2Format = 7;
        break;
    case 10:
        *p2Format = 8;
        break;
    }
    return r;
}

/* A channel of `bits` bits as a byte: the low bits a shorter channel leaves are filled with ones. */
static inline int expandTo8Bits(int value, int bits) {
    if (bits > 8) {
        return value >> (bits - 8);
    }
    int scaled = value << (8 - bits);
    return scaled | ((1 << (8 - bits)) - 1);
}

/* The GS's alpha, 0x80 for opaque, from a byte. */
static inline int toGsAlpha(int alpha) {
    int halved = (alpha >> 1) & 0x7F;
    halved += alpha & 1;
    return halved;
}

static inline int packColor(int red, int green, int blue, int alpha) {
    int color = red | (green << 8);
    color |= blue << 16;
    return (alpha << 24) | color;
}

/* Makes the colour table an intensity and alpha format of the given bit counts indexes: every intensity for each
 * alpha in turn. Returns its handle and gives back its colours. */
/* matching construct: parameter-type grid — const on intensityBits sets its shift count before the loop's other
 * constants, which orders their registers */
int igPsx2VisualContext::createSharedClut(int alphaBits, const int intensityBits, int *palette) {
    int entryCount;
    int layout;
    if (alphaBits + intensityBits >= 8) {
        entryCount = 256;
        layout = 1;
    } else {
        entryCount = 16;
        layout = 0;
    }
    int *colors = (int *)((igMemoryPoolView *)getDriverDataMemoryPool())->AllocateAligned(entryCount * 4, 16);
    getColorBitsPerPixel(_currentBuf);
    getAlphaBitsPerPixel(_currentBuf);
    int alpha = 0;
    int intensity = 0;
    int maxIntensity = (1 << intensityBits) - 1;
    for (int i = 0; i < entryCount; i++, intensity++) {
        if (intensity > maxIntensity) {
            intensity = 0;
            alpha++;
        }
        int gray = expandTo8Bits(intensity, intensityBits);
        colors[i] = packColor(gray, gray, gray, toGsAlpha(expandTo8Bits(alpha, alphaBits)));
    }
    if (alphaBits == 0) {
        colors[0] = 0x80000000;
    } else {
        colors[0] = 0;
    }
    int handle = createClut(entryCount, layout);
    igSmartPointer<igClut> clut(igClut::_instantiateFromPool(0), AdoptReference());
    clut->loadBuffer(IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, entryCount, (unsigned char *)colors);
    setClut(handle, clut);
    *palette = (int)colors;
    return handle;
}

void igPsx2VisualContext::setTextureRegion(int handle, int iLevel, int offsetX, int offsetY, int width, int height, igImage *image) {

}
}
}

