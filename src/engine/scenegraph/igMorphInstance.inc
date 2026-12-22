namespace Gap {
namespace Sg {

/* Makes the weight lists on first use. True when a weight differs from the one the vertices were last built with. */
bool igMorphInstance::updateCoef(int coefCount) {
    bool changed = false;
    if (_coef == 0) {
        int count = _base->_coefCount;
        _coef = igSmartPointer<igFloatList>(igFloatList::_instantiateRefFromPool(getMemoryPool()));
        _oldCoef = igSmartPointer<igFloatList>(igFloatList::_instantiateRefFromPool(getMemoryPool()));
        _coefSource = igSmartPointer<igUnsignedCharList>(igUnsignedCharList::_instantiateRefFromPool(getMemoryPool()));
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
 * an empty one gets it here.
 * A bug of the original: the vertices are counted with the positions, so normals that move alone are not renormalized. */
void igMorphInstance::rebuildVA() {
    enum { MORPH_POSITIONS = 2, MORPH_NORMALS = 4, LAST_INDEX = 0x40000000 };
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
    igComponentEditInfo morphPositions;
    igComponentEditInfo basePositions;
    igComponentEditInfo morphNormals;
    igComponentEditInfo baseNormals;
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
        morphPositions._numComponents = 0;
        morphPositions._startIndex = 0;
        morphPositions._componentType.setType(IG_GFX_POSITION);
        morphVa->getEditableComponent(&morphPositions, 0);
        morphPositionData = (char *)morphPositions._componentData;
        morphPositionStride = morphPositions._stride;
        basePositions._numComponents = 0;
        basePositions._startIndex = 0;
        basePositions._componentType.setType(IG_GFX_POSITION);
        baseVa->getEditableComponent(&basePositions, 0);
        vertexCount = morphPositions._numComponents;
        basePositionData = (char *)basePositions._componentData;
        basePositionStride = basePositions._stride;
    }
    int doNormals = work & MORPH_NORMALS;
    if (doNormals) {
        morphNormals._numComponents = 0;
        morphNormals._startIndex = 0;
        morphNormals._componentType.setType(IG_GFX_NORMAL);
        morphVa->getEditableComponent(&morphNormals, 0);
        morphNormalData = (char *)morphNormals._componentData;
        morphNormalStride = morphNormals._stride;
        baseNormals._numComponents = 0;
        baseNormals._startIndex = 0;
        baseNormals._componentType.setType(IG_GFX_NORMAL);
        baseVa->getEditableComponent(&baseNormals, 0);
        baseNormalData = (char *)baseNormals._componentData;
        baseNormalStride = baseNormals._stride;
    }
    _dirty->setBitCount(_morphVa->_numVerts);
    _dirty->clearAll();
    _dirtyNormal->setBitCount(_morphVa->_numVerts);
    _dirtyNormal->clearAll();
    for (i = 0; i < targetCount; i++) {
        float coefficient = _coef->get(i);
        if (coefficient != 0.0f || _oldCoef->get(i) != 0.0f) {
            unsigned int vertex;
            if (doPositions) {
                igIntList *indices = _base->_posIndexList->get(i);
                if (indices != 0) {
                    if (indices->_count <= 0) {
                        indices->append(LAST_INDEX);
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
                        indices->append(LAST_INDEX);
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
        baseVa->commitComponentEdits(basePositions, IG_GFX_COMMIT_UNCHANGED);
        morphVa->commitComponentEdits(morphPositions, 0);
    }
    if (doNormals) {
        baseVa->commitComponentEdits(baseNormals, IG_GFX_COMMIT_UNCHANGED);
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
}
}
