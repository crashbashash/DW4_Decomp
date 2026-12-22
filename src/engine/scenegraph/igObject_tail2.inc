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
        FUN_001d1a80((int)_morphSeq, (int)this, time);
    }
    if (_morphVa != 0) {
        rebuildVA();
    }
}
}
}

void FUN_001d15a0(KeyReducer *self) {
    unsigned int n;
    KeyChannelList *channels;
    unsigned int kept;
    int c;
    KeyChannel *channel;
    unsigned int k;
    int index;
    unsigned int i;
    int at;
    KeyIndexList *list;
    self->kept->count = 0;
    n = self->values->count;
    for (i = 0; i < n; i++) {
        KeyFloatBits u;
        u.f = self->values->data[i];
        u.b.sign = 0;
        if (u.f > 4.99999999e-07f) {
            list = self->kept;
            at = list->count;
            if (list->capacity > at) {
                list->count = list->getCount() + 1;
            } else {
                ((Gap::Core::igDataList *)list)->resizeAndSetCount(at + 1, 4);
            }
            list->data[at] = i;
        }
    }
    channels = self->owner->channels;
    kept = self->kept->count;
    for (c = 0; c < channels->count; c++) {
        channel = channels->data[c];
        channel->setKeyCount(kept);
        for (k = 0; k < kept; k++) {
            index = self->kept->data[k];
            channel->setKeyValue(k, self->values->data[index]);
            channel->setKeyIndex(k, index);
        }
    }
}

void FUN_001d1760(void *arg0, long long arg1) {
    int temp_a0;

    temp_a0 = *(int *)((char *)arg0 + 52);
    if (temp_a0 != 0) {
        FUN_001d1a90((KeyAnim *)temp_a0, *(Gap::Core::igFloatList **)((char *)arg0 + 44), arg1);
    }
    FUN_001d15a0((KeyReducer *)arg0);
}

/* Writes the first (last == 0) or the last value of every track to the list. */
void FUN_001d17a0(KeyAnim *self, Gap::Core::igFloatList *out, int last) {
    int i;

    if (last == 0) {
        for (i = 0; i < self->_trackCount; i++) {
            Gap::Core::igFloatList *values = self->_tracks->get(i)->_values;
            if (values->getCount() > 0) {
                out->set(i, values->get(0));
            }
        }
    } else {
        for (i = 0; i < self->_trackCount; i++) {
            Gap::Core::igFloatList *values = self->_tracks->get(i)->_values;
            out->set(i, values->get(values->getCount() - 1));
        }
    }
}

/* Finds the keys on either side of a time and how far between them it falls; past the last key a looping
 * animation (play mode 3) runs towards the first one. */
void FUN_001d18a0(KeyAnim *self, int *key, int *nextKey, float *fraction, Gap::Core::igUnsignedIntList *keyTimes, int keyCount, unsigned int time) {
    unsigned int start;
    if (keyCount <= 0) {
        *key = 0;
        *nextKey = 0;
        *fraction = 0.0f;
        return;
    }
    *nextKey = 0;
    while (*nextKey < keyCount && time > keyTimes->get(*nextKey)) {
        *nextKey += 1;
    }
    if (*nextKey >= keyCount) {
        if (self->_playMode == 3) {
            *key = keyCount - 1;
            *nextKey = 0;
            start = keyTimes->get(*key);
            *fraction = (float)(time - start) / (float)(self->_duration - start);
            return;
        }
        *nextKey = keyCount - 1;
        *key = keyCount - 1;
        *fraction = 0.0f;
        return;
    }
    if (*nextKey == 0) {
        *key = *nextKey;
        *fraction = 0.0f;
        return;
    }
    *key = *nextKey - 1;
    start = keyTimes->get(*key);
    *fraction = (float)(time - start) / (float)(keyTimes->get(*nextKey) - start);
}

void FUN_001d1a80(int a0, int a1, long long time) {
    FUN_001d1a90((KeyAnim *)a0, *(Gap::Core::igFloatList **)((char *)a1 + 48), time);
}

/* Evaluates every track at a time and writes the values to the list. */
void FUN_001d1a90(KeyAnim *self, Gap::Core::igFloatList *out, long long time) {
    long long elapsed = time - self->_startTime;
    unsigned int t;
    int key;
    int nextKey;
    float fraction;
    int trackKey;
    int trackNextKey;
    float trackFraction;
    if (elapsed <= 0) {
        FUN_001d17a0(self, out, 0);
        return;
    }
    t = (int)(elapsed >> 18);
    if (self->_playMode == 1 && self->_duration < t) {
        FUN_001d17a0(self, out, 1);
        return;
    }
    if (self->_playMode == 4 && t >= self->_duration * 2) {
        FUN_001d17a0(self, out, 0);
        return;
    }
    if (self->_playMode == 2 || self->_playMode == 4) {
        unsigned int duration = self->_duration;
        unsigned int period = duration * 2;
        t = t % period;
        if (duration < t) {
            t = period - t;
        }
    } else {
        t = t % self->_duration;
    }
    FUN_001d18a0(self, &key, &nextKey, &fraction, self->_keyTimes, self->_keyCount, t);
    for (int i = 0; i < self->_trackCount; i++) {
        KeyAnimTrack *track = self->_tracks->get(i);
        if (track->_values->getCount() > 0) {
            float value;
            if (track->_keyCount > 0) {
                FUN_001d18a0(self, &trackKey, &trackNextKey, &trackFraction, track->_keyTimes, track->_keyCount, t);
            } else {
                trackKey = key;
                trackFraction = fraction;
                trackNextKey = nextKey;
            }
            if (self->_interpolation == 2) {
                value = keyBezier(track->_values->get(trackKey), track->_tangents->get(trackKey * 2), track->_tangents->get(trackKey * 2 + 1), track->_values->get(trackNextKey), trackFraction);
            } else if (self->_interpolation == 1) {
                value = keyLerp(track->_values->get(trackKey), track->_values->get(trackNextKey), trackFraction);
            } else {
                value = track->_values->get(trackKey);
            }
            out->set(i, value);
        }
    }
}

void FUN_001d1da0(igMultiResolutionMeshInstance *self, float t) {
    MorphShortList *steps;
    MorphBaseIndices *base;
    unsigned int count;
    unsigned int first;
    unsigned short *indices;
    unsigned int i;
    unsigned short j;
    unsigned short *parents;
    unsigned int last;
    unsigned short *from;
    unsigned short *walk;
    unsigned int done;
    unsigned short *src;
    int w;
    unsigned int bits;
    unsigned int v;
    MorphWordList *c;
    int n;
    unsigned int bit;
    unsigned int *word;
    unsigned int diff;
    unsigned int end;
    MorphTarget *target;
    MorphTables *tables;
    target = self->targets->data[0];
    tables = self->tables;
    first = tables->firstFrame;
    last = tables->lastFrame;
    steps = tables->steps;
    self->frame = (unsigned int)((float)first + t * (float)(last - first));
    if (self->frame != first) {
        unsigned int previous = self->frame - 1;
        self->level = steps->data[previous];
        if (self->frame < last) {
            if (self->level == steps->data[self->frame]) {
                self->frame = self->frame + 1;
            }
        }
    } else {
        self->level = self->tables->leafCount - 1;
    }
    if (self->shownFrame != self->frame) {
        base = self->tables->base;
        indices = self->indices->lock(0, 0, -1);
        parents = self->tables->parents->data;
        if (self->shownLevel > self->level) {
            count = self->frame * 3;
            for (i = 0; i < count; i++, indices++) {
                if (*indices > self->level) {
                    do {
                        *indices = parents[*indices];
                    } while (*indices > self->level);
                }
            }
            self->shownLevel = self->level;
        } else if (self->level > self->shownLevel) {
            diff = self->level - self->shownLevel;
            walk = indices;
            from = &parents[self->shownLevel];
            for (j = 0; j <= diff; j++) {
                v = *from;
                c = self->changed;
                w = v >> 5;
                bit = 1 << (v & 0x1f);
                word = &c->data[w];
                n = c->count;
                bits = bit | *word;
                if (n != 0 && w >= 0 && w < n) {
                    *word = bits;
                }
                from++;
            }
            done = self->shownFrame * 3;
            src = base->data;
            for (i = 0; i < done; i++, walk++, src++) {
                unsigned int v = *walk;
                if ((1 << (v & 0x1f)) & self->changed->data[v >> 5]) {
                    int level;
                    unsigned short x;
                    x = *src;
                    level = self->level;
                    while (x > level) {
                        x = parents[x];
                    }
                    *walk = x;
                }
            }
            end = self->frame * 3;
            memcpy(walk, src, (end - done) * 2);
            for (; done < end; done++, walk++) {
                int level;
                unsigned short x;
                x = *walk;
                level = self->level;
                while (x > level) {
                    x = parents[x];
                }
                *walk = x;
            }
            ((Gap::Core::igBitMask *)self->changed)->clearAll();
            self->shownLevel = self->level;
        }
        self->indices->unlock(indices, 0, 0, -1);
        self->shownFrame = self->frame;
        target->setRange(3, self->frame, 0);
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

static inline int count_of(const ::igTDataList< ::igObject *> *list) { return list->_count; }

bool igNode::addParent(igNode *parent)
{
    /* matching construct: igTNonRefCountedObjectList::append open-coded over the flat list — count is read first
     * and again for the increment (the kit's inline append takes the other register order) */
    int count;
    ::igTDataList< ::igObject *> *list = (::igTDataList< ::igObject *> *)_parentList.p;
    if (list != 0) {
        count = list->_count;
        if (count < list->_capacity) {
            list->_count = 1 + count_of(list);
        } else {
            ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, 4);
        }
        list->_data[count] = (::igObject *)parent;
    }
    return true;
}

bool igNode::removeParent(igNode *parent)
{
    if (_parentList != 0) {
        /* matching construct: the flat list's find, whose by-value key lives in a stack slot (the kit's inline
         * find takes it by reference and keeps it in a register) */
        ::igTDataList< ::igObject *> *list;
        int index = (list = (::igTDataList< ::igObject *> *)_parentList.p)->find((::igObject *)parent);
        igResult result;
        if (index >= 0) {
            List_RemoveWordAt((::igDataList *)list, index);
            result = g_resultSuccess;
        } else {
            result = g_resultFailure;
        }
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

