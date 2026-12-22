namespace Gap {
namespace Sg {

/* Makes the weight lists on first use. True when a weight differs from the one the vertices were last built with. */
bool igMorphInstance::updateCoef(int coefCount) {
    bool changed = false;
    if (_coef == 0) {
        int count = _base->_coefCount;
        _coef = igSmartPointer<igFloatList>(igFloatList::_instantiateFromPool(getMemoryPool()));
        _oldCoef = igSmartPointer<igFloatList>(igFloatList::_instantiateFromPool(getMemoryPool()));
        _coefSource = igSmartPointer<igUnsignedCharList>(igUnsignedCharList::_instantiateFromPool(getMemoryPool()));
        _coef->setCount(count);
        _oldCoef->setCount(count);
        _coefSource->setCount(count);
        for (int i = 0; i < count; i++) {
            _coef->set(i, 0.0f);
            _oldCoef->set(i, 0.0f);
            _coefSource->set(i, 0);
        }
    }
    for (int i = 0; i < coefCount; i++) {
        if (_oldCoef->get(i) != _coef->get(i)) {
            changed = true;
            break;
        }
    }
    return changed;
}

/* Writes into the instance's vertex array every vertex that a target with a current or previous weight moves: the base
 * vertex plus the weighted displacements. The moved normals are renormalized. An index list ends with one extra entry;
 * an empty one gets it here. */
void igMorphInstance::rebuildVA() {
    enum { MORPH_POSITIONS = 2, MORPH_NORMALS = 4 };
    unsigned int targetCount = _base->_coefCount;
    if (!updateCoef(targetCount)) {
        return;
    }
    igVertexArray *baseVa = _base->_vertexArray;
    igVertexArray *morphVa = _morphVa;
    igVertexFormat baseFormat = baseVa->getVertexFormat();
    igVertexFormat morphFormat = morphVa->getVertexFormat();
    unsigned int i;
    int work = 0;
    if (baseFormat.hasPositions() && morphFormat.hasPositions()) {
        work |= MORPH_POSITIONS;
    }
    if (baseFormat.hasNormals() && morphFormat.hasNormals()) {
        work |= MORPH_NORMALS;
    }
    if (work & MORPH_POSITIONS) {
        work ^= MORPH_POSITIONS;
        for (i = 0; i < targetCount; i++) {
            if (_base->_posIndexList->get(i) != 0 && _base->_posDispList->get(i)->getCount() > 0) {
                work |= MORPH_POSITIONS;
                break;
            }
        }
    }
    if (work & MORPH_NORMALS) {
        work ^= MORPH_NORMALS;
        for (i = 0; i < targetCount; i++) {
            if (_base->_normIndexList->get(i) != 0 && _base->_normDispList->get(i)->getCount() > 0) {
                work |= MORPH_NORMALS;
                break;
            }
        }
    }
    igVertexArrayLock morphPositions;
    igVertexArrayLock basePositions;
    igVertexArrayLock morphNormals;
    igVertexArrayLock baseNormals;
    igVertexArrayLock_Init(&morphPositions);
    igVertexArrayLock_Init(&basePositions);
    igVertexArrayLock_Init(&morphNormals);
    igVertexArrayLock_Init(&baseNormals);
    char *morphPositionData = 0;
    char *morphNormalData = 0;
    char *basePositionData = 0;
    char *baseNormalData = 0;
    int morphPositionStride = 0;
    int basePositionStride = 0;
    int morphNormalStride = 0;
    int baseNormalStride = 0;
    unsigned int vertexCount = 0;
    int doPositions = work & MORPH_POSITIONS;
    if (doPositions) {
        morphPositions.count = 0;
        morphPositions.componentIndex = 0;
        morphPositions.setType(IG_GFX_POSITION);
        morphVa->getEditableComponent(&morphPositions, 0);
        morphPositionData = morphPositions.getData();
        morphPositionStride = morphPositions.getStride();
        basePositions.count = 0;
        basePositions.componentIndex = 0;
        basePositions.setType(IG_GFX_POSITION);
        baseVa->getEditableComponent(&basePositions, 0);
        vertexCount = morphPositions.count;
        basePositionData = basePositions.getData();
        basePositionStride = basePositions.getStride();
    }
    int doNormals = work & MORPH_NORMALS;
    if (doNormals) {
        morphNormals.count = 0;
        morphNormals.componentIndex = 0;
        morphNormals.setType(IG_GFX_NORMAL);
        morphVa->getEditableComponent(&morphNormals, 0);
        morphNormalData = morphNormals.getData();
        morphNormalStride = morphNormals.getStride();
        baseNormals.count = 0;
        baseNormals.componentIndex = 0;
        baseNormals.setType(IG_GFX_NORMAL);
        baseVa->getEditableComponent(&baseNormals, 0);
        baseNormalData = baseNormals.getData();
        baseNormalStride = baseNormals.getStride();
    }
    _dirty->setBitCount(_morphVa->_numVerts);
    _dirty->clearAll();
    _dirtyNormal->setBitCount(_morphVa->_numVerts);
    _dirtyNormal->clearAll();
    unsigned int vertex;
    for (i = 0; i < targetCount; i++) {
        float coefficient = _coef->get(i);
        if (coefficient != 0.0f || _oldCoef->get(i) != 0.0f) {
            if (doPositions) {
                igIntList *indices = _base->_posIndexList->get(i);
                if (indices != 0) {
                    if (indices->_count <= 0) {
                        indices->append(0x40000000);
                    } else {
                        unsigned int lastIndex = _base->_posIndexList->get(i)->getCount() - 1;
                        for (unsigned int k = 0; k < lastIndex; k++) {
                            vertex = _base->_posIndexList->get(i)->get(k);
                            igVec3f position;
                            if (!_dirty->getBit(vertex)) {
                                position = *(igVec3f *)(basePositionData + vertex * basePositionStride);
                            } else {
                                position = *(igVec3f *)(morphPositionData + vertex * morphPositionStride);
                            }
                            if (coefficient != 0.0f) {
                                position += _base->_posDispList->get(i)->get(k) * coefficient;
                            }
                            _dirty->setBit(vertex);
                            *(igVec3f *)(morphPositionData + vertex * morphPositionStride) = position;
                        }
                    }
                }
            }
            if (doNormals) {
                igIntList *indices = _base->_normIndexList->get(i);
                if (indices != 0) {
                    if (indices->_count <= 0) {
                        indices->append(0x40000000);
                    } else {
                        unsigned int lastIndex = _base->_normIndexList->get(i)->getCount() - 1;
                        for (unsigned int k = 0; k < lastIndex; k++) {
                            vertex = _base->_normIndexList->get(i)->get(k);
                            igVec3f normal;
                            if (!_dirtyNormal->getBit(vertex)) {
                                normal = *(igVec3f *)(baseNormalData + vertex * baseNormalStride);
                            } else {
                                normal = *(igVec3f *)(morphNormalData + vertex * morphNormalStride);
                            }
                            if (coefficient != 0.0f) {
                                normal += _base->_normDispList->get(i)->get(k) * coefficient;
                            }
                            _dirtyNormal->setBit(vertex);
                            *(igVec3f *)(morphNormalData + vertex * morphNormalStride) = normal;
                        }
                    }
                }
            }
        }
        _oldCoef->set(i, _coef->get(i));
    }
    if (doNormals) {
        for (unsigned int v = 0; v < vertexCount; v++) {
            if (_dirtyNormal->getBit(v)) {
                ((igVec3f *)(morphNormalData + v * morphNormalStride))->normalize();
            }
        }
    }
    if (doPositions) {
        baseVa->commitComponentEdits(basePositions, 1);
        morphVa->commitComponentEdits(morphPositions, 0);
    }
    if (doNormals) {
        baseVa->commitComponentEdits(baseNormals, 1);
        morphVa->commitComponentEdits(morphNormals, 0);
    }
}

void igMorphInstance::update(long long time) {
    if (_morphSeq != 0) {
        _morphSeq->update(this, time);
    }
    if (_morphVa != 0) {
        rebuildVA();
    }
}

/* Gives the targets with a weight, and the weights, to every blender. */
void igMorphInstance2::updateCoefficientList() {
    _activeTargetList->removeAll();
    unsigned int coefficientCount = _coefficientList->_count;
    for (unsigned int i = 0; i < coefficientCount; i++) {
        if (igAbsf(_coefficientList->get(i)) > IGMINVALUE) {
            _activeTargetList->append(i);
        }
    }
    igMorphBlenderList *blenders = _morphGeometry->_blenderList;
    unsigned int targetCount = _activeTargetList->_count;
    for (int j = 0; j < blenders->_count; j++) {
        igMorphBlender *blender = blenders->get(j);
        blender->setTargetCount(targetCount);
        for (unsigned int k = 0; k < targetCount; k++) {
            int target = _activeTargetList->get(k);
            blender->setCoefficient(k, _coefficientList->get(target));
            blender->setTarget(k, target);
        }
    }
}

void igMorphInstance2::update(long long time) {
    if (_morphSequence != 0) {
        _morphSequence->update(_coefficientList, time);
    }
    updateCoefficientList();
}

/* Writes the first (last == 0) or the last value of every target to the list. */
void igMorphSequence::clampAll(igFloatList *coefficients, int last) {
    int i;

    if (last == 0) {
        for (i = 0; i < _coefCount; i++) {
            igFloatList *values = _coefList->get(i)->_dataList;
            if (values->getCount() > 0) {
                coefficients->set(i, values->get(0));
            }
        }
    } else {
        for (i = 0; i < _coefCount; i++) {
            igFloatList *values = _coefList->get(i)->_dataList;
            coefficients->set(i, values->get(values->getCount() - 1));
        }
    }
}

/* Finds the keys on either side of a time and how far between them it falls; past the last key a looping
 * sequence runs towards the first one. */
void igMorphSequence::getKeyPoint(int &key, int &nextKey, float &ratio, const igUnsignedIntList *timeList, int keyCount, unsigned int keyTime) {
    unsigned int start;
    if (keyCount <= 0) {
        key = 0;
        nextKey = 0;
        ratio = 0.0f;
        return;
    }
    nextKey = 0;
    while (nextKey < keyCount && keyTime > timeList->get(nextKey)) {
        nextKey += 1;
    }
    if (nextKey >= keyCount) {
        if (_playMode == IG_UTILS_PLAY_MODE_LOOP) {
            key = keyCount - 1;
            nextKey = 0;
            start = timeList->get(key);
            ratio = (float)(keyTime - start) / (float)(_animationDuration - start);
            return;
        }
        nextKey = keyCount - 1;
        key = keyCount - 1;
        ratio = 0.0f;
        return;
    }
    if (nextKey == 0) {
        key = nextKey;
        ratio = 0.0f;
        return;
    }
    key = nextKey - 1;
    start = timeList->get(key);
    ratio = (float)(keyTime - start) / (float)(timeList->get(nextKey) - start);
}

void igMorphSequence::update(igMorphInstance *instance, long long time) {
    update(instance->_coef, time);
}

/* Evaluates every target's weight at a time and writes them to the list. */
void igMorphSequence::update(igFloatList *coefficients, long long time) {
    long long elapsed = time - _keyFrameTimeOffset;
    unsigned int keyTime;
    int key;
    int nextKey;
    float ratio;
    int targetKey;
    int targetNextKey;
    float targetRatio;
    if (elapsed <= 0) {
        clampAll(coefficients, 0);
        return;
    }
    keyTime = (int)(elapsed >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    if (_playMode == IG_UTILS_PLAY_MODE_CLAMP && _animationDuration < keyTime) {
        clampAll(coefficients, 1);
        return;
    }
    if (_playMode == IG_UTILS_PLAY_MODE_BOUNCEONCE && keyTime >= _animationDuration * 2) {
        clampAll(coefficients, 0);
        return;
    }
    if (_playMode == IG_UTILS_PLAY_MODE_BOUNCE || _playMode == IG_UTILS_PLAY_MODE_BOUNCEONCE) {
        unsigned int duration = _animationDuration;
        unsigned int period = duration * 2;
        keyTime = keyTime % period;
        if (duration < keyTime) {
            keyTime = period - keyTime;
        }
    } else {
        keyTime = keyTime % _animationDuration;
    }
    getKeyPoint(key, nextKey, ratio, _timeList, _keyCount, keyTime);
    for (int i = 0; i < _coefCount; i++) {
        igMorphSequenceData *data = _coefList->get(i);
        if (data->_dataList->getCount() > 0) {
            float value;
            if (data->_keyCount > 0) {
                getKeyPoint(targetKey, targetNextKey, targetRatio, data->_timeList, data->_keyCount, keyTime);
            } else {
                targetKey = key;
                targetRatio = ratio;
                targetNextKey = nextKey;
            }
            if (_interpolationMethod == IG_MATH_INTERPOLATION_BEZIER) {
                value = keyBezier(data->_dataList->get(targetKey), data->_interpList->get(targetKey * 2), data->_interpList->get(targetKey * 2 + 1), data->_dataList->get(targetNextKey), targetRatio);
            } else if (_interpolationMethod == IG_MATH_INTERPOLATION_LINEAR) {
                value = keyLerp(data->_dataList->get(targetKey), data->_dataList->get(targetNextKey), targetRatio);
            } else {
                value = data->_dataList->get(targetKey);
            }
            coefficients->set(i, value);
        }
    }
}

/* Picks the number of triangles for a resolution from 0 to 1 and edits the instance's indices to it: vertices above the
 * top one are replaced by the ones they collapse into, and the ones that come back are read from the mesh again. */
void igMultiResolutionMeshInstance::setResolution(float resolution) {
    igUnsignedShortList *topVertices;
    igIndexArray *meshIndices;
    unsigned int count;
    unsigned int minimum;
    unsigned short *indices;
    unsigned int i;
    unsigned short j;
    unsigned short *parents;
    unsigned int maximum;
    unsigned short *split;
    unsigned short *walk;
    unsigned int done;
    unsigned short *source;
    int word;
    unsigned int bits;
    unsigned int vertex;
    igBitMask *changed;
    int wordCount;
    unsigned int bit;
    unsigned int *element;
    unsigned int splitCount;
    unsigned int end;
    igGeometryAttr *geometry;
    igMultiResolutionMesh *mesh;
    geometry = (igGeometryAttr *)_attributes->get(0);
    mesh = _mesh;
    minimum = mesh->_minTriangleCount;
    maximum = mesh->_maxTriangleCount;
    topVertices = mesh->_topVertexList.p;
    _triangleCount = (unsigned int)((float)minimum + resolution * (float)(maximum - minimum));
    if (_triangleCount != minimum) {
        _topVertex = topVertices->get(_triangleCount - 1);
        if (_triangleCount < maximum) {
            if (_topVertex == topVertices->get(_triangleCount)) {
                _triangleCount = _triangleCount + 1;
            }
        }
    } else {
        _topVertex = _mesh->_vertexCount - 1;
    }
    if (_shownTriangleCount != _triangleCount) {
        meshIndices = _mesh->_indexArray.p;
        indices = _indexArray->getEditableIndices16(0, 0, -1);
        parents = (unsigned short *)_mesh->_parentList->_data;
        if (_shownTopVertex > _topVertex) {
            count = _triangleCount * 3;
            for (i = 0; i < count; i++, indices++) {
                if (*indices > _topVertex) {
                    do {
                        *indices = parents[*indices];
                    } while (*indices > _topVertex);
                }
            }
            _shownTopVertex = _topVertex;
        } else if (_topVertex > _shownTopVertex) {
            splitCount = _topVertex - _shownTopVertex;
            walk = indices;
            split = &parents[_shownTopVertex];
            /* matching construct: variant sweep — igBitMask::setBit written out on locals of the function, and the lists
             * read through the pointer word: the inline takes other registers for the mask and its count */
            for (j = 0; j <= splitCount; j++) {
                vertex = *split;
                changed = _splitVertices.p;
                word = vertex >> 5;
                bit = 1 << (vertex & 0x1f);
                element = &((unsigned int *)changed->_data)[word];
                wordCount = changed->_count;
                bits = bit | *element;
                if (wordCount != 0 && word >= 0 && word < wordCount) {
                    *element = bits;
                }
                split++;
            }
            done = _shownTriangleCount * 3;
            source = (unsigned short *)meshIndices->_indexData;
            for (i = 0; i < done; i++, walk++, source++) {
                if (_splitVertices->isOn(*walk)) {
                    int top;
                    unsigned short vertex;
                    vertex = *source;
                    top = _topVertex;
                    while (vertex > top) {
                        vertex = parents[vertex];
                    }
                    *walk = vertex;
                }
            }
            end = _triangleCount * 3;
            memcpy(walk, source, (end - done) * sizeof(unsigned short));
            for (; done < end; done++, walk++) {
                int top;
                unsigned short vertex;
                vertex = *walk;
                top = _topVertex;
                while (vertex > top) {
                    vertex = parents[vertex];
                }
                *walk = vertex;
            }
            _splitVertices->clearAll();
            _shownTopVertex = _topVertex;
        }
        _indexArray->commitIndexEdits(indices, 0, 0, -1);
        _shownTriangleCount = _triangleCount;
        geometry->configurePrimitive(IG_GFX_DRAW_TRIANGLES, _triangleCount, 0);
    }
}
}
}

namespace Gap {
namespace Sg {

/* Turns one stage's combine mode into the way its pass blends with the ones before it: the pass's texture replaces, and
 * the blend function multiplies, adds or blends by alpha. The result tells which stages can share a pass; 9 shares none. */
int igMultiTextureShader::processFunction(igTextureFunctionAttr *multitextureFunction, igTextureFunctionAttr *textureFunctionMultipass, igBlendFunctionAttr *blendFunction, bool testOnly)
{
    int result;
    textureFunctionMultipass->_mode = multitextureFunction->_mode;
    switch (multitextureFunction->_mode) {
    case 1:
        result = 2;
        if (!testOnly) {
            textureFunctionMultipass->_mode = 0;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_DESTINATION_COLOR);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
        }
        break;
    case 2:
        result = 1;
        if (!testOnly) {
            textureFunctionMultipass->_mode = 0;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
        }
        break;
    case 3:
        textureFunctionMultipass->_mode = 0;
        result = 9;
        blendFunction->_eq = 1;
        break;
    case 4:
        textureFunctionMultipass->_mode = 0;
        result = 9;
        blendFunction->_eq = 2;
        break;
    case 11:
        result = 9;
        if (!testOnly) {
            textureFunctionMultipass->_mode = 0;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        }
        break;
    default:
        textureFunctionMultipass->_mode = 0;
        result = 9;
        blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
        blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        break;
    }
    return result;
}

/* Folds the shader's passes into platform passes. The passes before the last one that replaces are covered by it and
 * dropped; the first platform pass then takes as many of the others as the hardware has texture stages, and each later
 * one blends over it and takes the stages that follow while they blend the same way. Each pass's list holds its texture
 * function, coordinate source, texture and texture state, with an optional mipmap attribute after them. */
void igMultiTextureShader::optimizePasses()
{
    /* matching construct: tools/dispatcher/regalloc.py — the counters, the result and the end are declared ahead of the
     * loops that use them, in this order; it settles their saved registers and the first spill slot */
    int index = 0;
    int stage;
    int result;
    int passStage;
    int end;
    int start = 0;
    igSmartPointer<igAttrList> attrs = igSmartPointer<igAttrList>(igAttrList::_instantiateFromPool(getMemoryPool()));
    bool blending = false;
    _numTotalPasses = getPassCount();
    for (int i = 0; i < _numTotalPasses; i++) {
        igTextureBindAttr *bind = (igTextureBindAttr *)getAttr(i, 2);
        if (bind->getTexture() != 0) {
            igImage *image = bind->getTexture()->getImage(0);
            if (image != 0 && (int)image->_pz > 3) {
                blending = true;
                break;
            }
        }
    }
    for (int i = 1; i < _numTotalPasses; i++) {
        if (((igTextureFunctionAttr *)getPassAttrs(i)->get(0))->getMode() == 0) {
            start = i;
        }
    }
    int first = start;
    for (; start < _numTotalPasses; start++) {
        attrs->concatenate(getPassAttrs(start));
    }
    _platformAttrLists->setCount(_numTotalPasses - first);
    for (int i = 0; i < _numTotalPasses - first; i++) {
        igSmartPointer<igAttrList> list = igSmartPointer<igAttrList>(igAttrList::_instantiateFromPool(getMemoryPool()));
        _platformAttrLists->set(i, list);
        list = 0;
    }
    end = (_numTotalPasses - first) * 4;
    igSmartPointer<igBlendFunctionAttr> blendFunction = igSmartPointer<igBlendFunctionAttr>(igBlendFunctionAttr::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igBlendStateAttr> blendState = igSmartPointer<igBlendStateAttr>(igBlendStateAttr::_instantiateFromPool(getMemoryPool()));
    if (blending == true) {
        blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
        blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    }
    igTextureBindAttr *texture = 0;
    igTextureStateAttr *textureState = 0;
    igTextureCoordSourceAttr *coordSource = 0;
    igTextureFunctionAttr *function = 0;
    igAttr *mipMap = 0;
    if (_numTextureStages > 1) {
        igSmartPointer<igPixelPipelineModeAttr> pipelineMode = igSmartPointer<igPixelPipelineModeAttr>(igPixelPipelineModeAttr::_instantiateFromPool(getMemoryPool()));
        pipelineMode->setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE);
        igSmartPointer<igMultiPassStateAttr> multiPass = igSmartPointer<igMultiPassStateAttr>(igMultiPassStateAttr::_instantiateFromPool(getMemoryPool()));
        multiPass->setNumPasses(_numTotalPasses - first);
        appendPlatformAttr(0, pipelineMode);
        appendPlatformAttr(0, multiPass);
        blendState->setState(true);
        if (!blending) {
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
            blendFunction->setUnitID(0);
            blending = true;
        }
    }
    blendState->setState(blending);
    appendPlatformAttr(0, blendState);
    if (blending == true) {
        appendPlatformAttr(0, blendFunction);
    }
    igSmartPointer<igAlphaStateAttr> alphaState = igSmartPointer<igAlphaStateAttr>(igAlphaStateAttr::_instantiateFromPool(getMemoryPool()));
    alphaState->setState(false);
    appendPlatformAttr(0, alphaState);
    for (stage = 0; stage < _numTextureStages; stage++) {
        if (index >= end) {
            break;
        }
        int hasMipMap;
        function = (igTextureFunctionAttr *)attrs->get(index++);
        coordSource = (igTextureCoordSourceAttr *)attrs->get(index++);
        texture = (igTextureBindAttr *)attrs->get(index++);
        textureState = (igTextureStateAttr *)attrs->get(index++);
        hasMipMap = 0;
        if (index < attrs->getCount() && attrs->get(index)->isOfType(igMipMapAttr::getClassMeta())) {
            hasMipMap = 1;
            mipMap = attrs->get(index);
            index++;
            end++;
        }
        function->setUnitID(stage);
        appendPlatformAttr(0, function);
        coordSource->setUnitID(stage);
        appendPlatformAttr(0, coordSource);
        texture->setUnitID(stage);
        appendPlatformAttr(0, texture);
        textureState->setUnitID(stage);
        appendPlatformAttr(0, textureState);
        if (hasMipMap) {
            appendPlatformAttr(0, mipMap);
        }
    }
    int pass = 1;
    igSmartPointer<igBlendStateAttr> passBlendState = igSmartPointer<igBlendStateAttr>(igBlendStateAttr::_instantiateFromPool(getMemoryPool()));
    passBlendState->setState(true);
    if (index < end) {
        igSmartPointer<igPixelPipelineModeAttr> pipelineMode = igSmartPointer<igPixelPipelineModeAttr>(igPixelPipelineModeAttr::_instantiateFromPool(getMemoryPool()));
        pipelineMode->setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT);
        appendPlatformAttr(1, pipelineMode);
    }
    while (index < end) {
        int hasMipMap;
        function = (igTextureFunctionAttr *)attrs->get(index++);
        coordSource = (igTextureCoordSourceAttr *)attrs->get(index++);
        texture = (igTextureBindAttr *)attrs->get(index++);
        textureState = (igTextureStateAttr *)attrs->get(index++);
        hasMipMap = 0;
        if (index < attrs->getCount() && attrs->get(index)->isOfType(igMipMapAttr::getClassMeta())) {
            hasMipMap = 1;
            mipMap = attrs->get(index);
            index++;
            end++;
        }
        igSmartPointer<igBlendFunctionAttr> passBlend = igSmartPointer<igBlendFunctionAttr>(igBlendFunctionAttr::_instantiateFromPool(getMemoryPool()));
        igSmartPointer<igTextureFunctionAttr> passFunction = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateFromPool(getMemoryPool()));
        result = processFunction(function, passFunction, passBlend);
        appendPlatformAttr(pass, passBlendState);
        appendPlatformAttr(pass, passBlend);
        appendPlatformAttr(pass, alphaState);
        passFunction->setUnitID(0);
        appendPlatformAttr(pass, passFunction);
        coordSource->setUnitID(0);
        appendPlatformAttr(pass, coordSource);
        texture->setUnitID(0);
        appendPlatformAttr(pass, texture);
        textureState->setUnitID(0);
        appendPlatformAttr(pass, textureState);
        if (hasMipMap == 1) {
            appendPlatformAttr(pass, mipMap);
        }
        passStage = 1;
        if (index < end && result != 9) {
            function = (igTextureFunctionAttr *)attrs->get(index);
            while (passStage < _numTextureStages && index < end && processFunction(function, 0, 0, true) == result) {
                function = (igTextureFunctionAttr *)attrs->get(index++);
                coordSource = (igTextureCoordSourceAttr *)attrs->get(index++);
                texture = (igTextureBindAttr *)attrs->get(index++);
                textureState = (igTextureStateAttr *)attrs->get(index++);
                hasMipMap = 0;
                if (index < attrs->getCount() && attrs->get(index)->isOfType(igMipMapAttr::getClassMeta())) {
                    hasMipMap = 1;
                    mipMap = attrs->get(index);
                    index++;
                    end++;
                }
                function->setUnitID(passStage);
                appendPlatformAttr(pass, function);
                coordSource->setUnitID(passStage);
                appendPlatformAttr(pass, coordSource);
                texture->setUnitID(passStage);
                appendPlatformAttr(pass, texture);
                textureState->setUnitID(passStage);
                appendPlatformAttr(pass, textureState);
                if (hasMipMap == 1) {
                    appendPlatformAttr(pass, mipMap);
                }
                if (index < end) {
                    function = (igTextureFunctionAttr *)attrs->get(index);
                }
                passStage++;
            }
        }
        pass++;
    }
    _platformAttrLists->setCount(pass);
    _isOptimized = true;
}

int igNode::getParentCount() const
{
    if (_parentList != 0) {
        return _parentList->getCount();
    }
    return 0;
}

igNode *igNode::getParent(int i) const
{
    return _parentList->get(i);
}

bool igNode::addParent(igNode *parent)
{
    if (_parentList != 0) {
        _parentList->append(parent);
    }
    return true;
}

bool igNode::removeParent(igNode *parent)
{
    if (_parentList != 0) {
        /* matching construct: variant sweep — the find's key is a local of this block, whose stack slot retail has */
        igNode *node = parent;
        igResult result = _parentList->igNonRefCountedObjectList::removeByValue((igObject *const &)node);
        return result == g_resultSuccess;
    }
    return false;
}

void igNode::propagateFlagsUp(unsigned int flags)
{
    flags = flags & flagMask;
    if (flags != (flags & _flags)) {
        _flags = _flags | flags;
        for (int i = 0; i < getParentCount(); i++) {
            getParent(i)->propagateFlagsUp(_flags);
        }
    }
}
}
}

