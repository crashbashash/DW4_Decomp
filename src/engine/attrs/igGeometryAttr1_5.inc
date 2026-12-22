/* The strip lengths are kept in 32 bits each. */
enum { kStripLengthBits = 32 };

namespace Gap {
namespace Attrs {

void igGeometryAttr1_5::synchronizeDefault(igVisualContext *visualContext)
{
    igGeometryAttr::synchronizeDefault(visualContext);
}

unsigned int igGeometryAttr1_5::configureVertexArray(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usage, igVisualContext *context)
{
    if (_vertexArray == 0) {
        _vertexArray = igVertexArray::_instantiateFromPool(getMemoryPool());
        _vertexArray->release();
    }
    return _vertexArray->configure(vertexFormat, vertexCount, usage, context);
}

/* An igGeometryAttr read from a file has its strip lengths in a list (_primLengths); they go into this class's array. */
void igGeometryAttr1_5::makeConcrete(igMetaObject *meta)
{
    if (igGeometryAttr::getClassMeta() == meta && _primLengths != 0) {
        /* A bug of the original: the field is not cleared, so the assignment releases the same array once more */
        _stripLengths.release();
        _stripLengths = igSmartPointer<igPrimLengthArray>(igPrimLengthArray::_instantiateRefFromPool(getMemoryPool()));
        _stripLengths->configure(_primLengths->getCount(), kStripLengthBits, 0);
        for (int i = 0; i < _primLengths->getCount(); i++) {
            igGeometryAttr1_5::setPrimitiveLength(i, igGeometryAttr::getPrimitiveLength(i));
        }
    }
}

void igGeometryAttr1_5::apply(igVisualContext *vc)
{
    /* matching construct: the order of the declarations and of the loads; declared where they are
     * loaded the locals take other registers, and the fields used directly are 24 bytes shorter */
    IG_GFX_DRAW primType;
    unsigned int numPrims;
    unsigned int offset;
    IG_GFX_DRAW_MULTIPLE drawMultiple;

    APPLY_TO_VC(vc, setVertexArray(_vertexArray));
    offset = _offset;
    numPrims = _numPrims;
    primType = _primType;
    igPrimLengthArray *lengths = _stripLengths;
    igIndexArray *indexArray = _indexArray;
    if (indexArray != 0) {
        APPLY_TO_VC(vc, setIndexArray(indexArray));
    }
    int overlap;
    if (lengths != 0) {
        if (primType == IG_GFX_DRAW_LINE_STRIP) {
            drawMultiple = IG_GFX_DRAW_MULTIPLE_LINE_STRIPS;
            overlap = 1;
        } else if (primType == IG_GFX_DRAW_TRIANGLE_STRIP) {
            drawMultiple = IG_GFX_DRAW_MULTIPLE_TRIANGLE_STRIPS;
            overlap = 2;
        } else {
            if (primType != IG_GFX_DRAW_TRIANGLE_FAN) {
                return;
            }
            drawMultiple = IG_GFX_DRAW_MULTIPLE_TRIANGLE_FANS;
            overlap = 2;
        }
        switch (numPrims) {
        case 0:
            break;
        case 1:
            APPLY_TO_VC(vc, draw(primType, lengths->getPrimLength(0) - overlap, offset));
            break;
        default:
            APPLY_TO_VC(vc, setPrimLengthArray(lengths));
            APPLY_TO_VC(vc, drawMultiple(drawMultiple, numPrims, offset, 0));
        }
        if (lengths != 0) {
            APPLY_TO_VC(vc, setPrimLengthArray(0));
        }
    } else {
        APPLY_TO_VC(vc, draw(primType, numPrims, offset));
    }
    if (indexArray != 0) {
        APPLY_TO_VC(vc, setIndexArray(0));
    }
}

/* What is drawn: `num` primitives of a kind from vertex `offset` on. For strips and fans `num` counts those, and each has its
 * length. */
bool igGeometryAttr1_5::configurePrimitive(IG_GFX_DRAW type, unsigned int num, unsigned int offset)
{
    _primType = type;
    _numPrims = num;
    _offset = offset;
    if (_primType == IG_GFX_DRAW_TRIANGLE_STRIP || _primType == IG_GFX_DRAW_TRIANGLE_FAN || _primType == IG_GFX_DRAW_LINE_STRIP) {
        if (_stripLengths == 0) {
            _stripLengths = igSmartPointer<igPrimLengthArray>(igPrimLengthArray::_instantiateRefFromPool(getMemoryPool()));
        }
        if (_stripLengths->getCount() < num) {
            _stripLengths->configure(num, kStripLengthBits, 0);
        }
    }
    return true;
}
}
}

/* Position of vertex `index` in a locked vertex component. */
static inline const igVec3f &lockedVertex(const igComponentEditInfo &lock, unsigned int index) {
    return *(const igVec3f *)((char *)lock._componentData + index * lock._stride);
}

namespace Gap {
namespace Attrs {

/* Ray test over the triangles of a triangle list (type 3) or triangle strips (type 4), plain or indexed. Each
 * triangle goes through igIntersect::intersectRay; the first hit after (primIndex, polyIndex) wins, and that position is
 * written back, so a caller passing `findNextIntersection` walks every hit in turn. */
bool igGeometryAttr1_5::intersectRay(const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, int &primIndex, int &polyIndex, igRay::ISET_SIDES whichFaces, bool findNextIntersection)
{
    int prim = 0;
    int vertex = 0;
    /* matching construct: the strip's corners are shared by both strip loops: local to each, the flags
     * behind them sit 32 bytes further up the stack */
    int lastCorner;
    int newCorner;
    igComponentEditInfo lock;
    unsigned short *indices = 0;
    bool found = false;
    if (!findNextIntersection || primIndex == -1 || polyIndex == -1) {
        primIndex = -1;
        polyIndex = -1;
    }
    lock._componentType.setType(IG_GFX_POSITION);
    lock._startIndex = _offset;
    lock._numComponents = 0;
    _vertexArray->getEditableComponent(&lock, 0);
    int oldCorner;
    if (_primType == IG_GFX_DRAW_TRIANGLES) {
        if (_indexArray != 0) {
            indices = _indexArray->getEditableIndices16(0, 0, -1);
            for (vertex = 0, prim = 0; prim < lock._numComponents; prim++, vertex += 3) {
                unsigned short *triangle = indices + vertex;
                if (Gap::Math::igIntersect::intersectRay(ray, lockedVertex(lock, triangle[0]), lockedVertex(lock, triangle[1]),
                                 lockedVertex(lock, triangle[2]), intersectPoint, norm, whichFaces) >= 0.0f &&
                    prim > primIndex) {
                    found = true;
                    break;
                }
            }
        } else {
            for (vertex = 0, prim = 0; prim < lock._numComponents; prim++, vertex += 3) {
                if (Gap::Math::igIntersect::intersectRay(ray, lockedVertex(lock, vertex), lockedVertex(lock, vertex + 1),
                                 lockedVertex(lock, vertex + 2), intersectPoint, norm, whichFaces) >= 0.0f &&
                    prim > primIndex) {
                    found = true;
                    break;
                }
            }
        }
    } else if (_primType == IG_GFX_DRAW_TRIANGLE_STRIP) {
        if (_indexArray != 0) {
            indices = _indexArray->getEditableIndices16(0, 0, -1);
            int first = 0;
            for (prim = 0; prim < lock._numComponents; prim++) {
                unsigned int length = _stripLengths->getPrimLength(prim);
                oldCorner = first;
                lastCorner = first + 1;
                for (vertex = 2; vertex < length; vertex++) {
                    newCorner = first + vertex;
                    float distance;
                    if (vertex & 1) {
                        distance = Gap::Math::igIntersect::intersectRay(ray, lockedVertex(lock, indices[oldCorner]), lockedVertex(lock, indices[newCorner]),
                                         lockedVertex(lock, indices[lastCorner]), intersectPoint, norm, whichFaces);
                    } else {
                        distance = Gap::Math::igIntersect::intersectRay(ray, lockedVertex(lock, indices[oldCorner]), lockedVertex(lock, indices[lastCorner]),
                                         lockedVertex(lock, indices[newCorner]), intersectPoint, norm, whichFaces);
                    }
                    if (distance >= 0.0f && (prim > primIndex || (prim == primIndex && vertex > polyIndex))) {
                        found = true;
                        goto done;
                    }
                    oldCorner = lastCorner;
                    lastCorner = newCorner;
                }
                first += length;
            }
        } else {
            int first = 0;
            for (prim = 0; prim < lock._numComponents; prim++) {
                unsigned int length = _stripLengths->getPrimLength(prim);
                oldCorner = first;
                lastCorner = first + 1;
                for (vertex = 2; vertex < length; vertex++) {
                    newCorner = first + vertex;
                    float distance;
                    if (vertex & 1) {
                        distance = Gap::Math::igIntersect::intersectRay(ray, lockedVertex(lock, oldCorner), lockedVertex(lock, newCorner), lockedVertex(lock, lastCorner),
                                         intersectPoint, norm, whichFaces);
                    } else {
                        distance = Gap::Math::igIntersect::intersectRay(ray, lockedVertex(lock, oldCorner), lockedVertex(lock, lastCorner), lockedVertex(lock, newCorner),
                                         intersectPoint, norm, whichFaces);
                    }
                    if (distance >= 0.0f && (prim > primIndex || (prim == primIndex && vertex > polyIndex))) {
                        found = true;
                        goto done;
                    }
                    oldCorner = lastCorner;
                    lastCorner = newCorner;
                }
                first += length;
            }
        }
    }
    done:
    primIndex = prim;
    polyIndex = vertex;
    _vertexArray->commitComponentEdits(lock, IG_GFX_COMMIT_UNCHANGED);
    if (indices != 0) {
        _indexArray->commitIndexEdits(indices, 1, 0, -1);
    }
    return found;
}

/* Turns every vector of a component (normals, binormals or tangents) and gives it unit length again. */
void igGeometryAttr1_5::transformVectors(IG_GFX_VERTEX_COMPONENT component, igVertexArray *vertexArray, const igMatrix44f &matrix)
{
    igComponentEditInfo lock;
    lock._componentType.setType(component);
    vertexArray->getEditableComponent(&lock, 0);
    char *vertex = (char *)lock._componentData;
    for (unsigned int i = 0; i < lock._numComponents; i++) {
        igVec3f *vector = (igVec3f *)vertex;
        matrix.transformVectors(vector, vector, 1);
        float length = vector->length();
        if (length > IGMINVALUE) {
            vector->scale(1.0f / length);
        }
        vertex += lock._stride;
    }
    vertexArray->commitComponentEdits(lock, 0);
}

/* Moves the geometry: the positions by the matrix, the vectors by the transpose of its inverse, which keeps normals at right
 * angles to the surface when the matrix scales. */
void igGeometryAttr1_5::transform(const igMatrix44f &m)
{
    igVertexFormat format = _vertexArray->getVertexFormat();

    if (format.hasPositions()) {
        igComponentEditInfo lock;
        lock._componentType.setType(IG_GFX_POSITION);
        lock._startIndex = _offset;
        lock._numComponents = 0;
        _vertexArray->getEditableComponent(&lock, 0);
        if (lock._stride == sizeof(igVec3f)) {
            m.transformPoints((igVec3f *)lock._componentData, (igVec3f *)lock._componentData, lock._numComponents);
        } else {
            char *vertex = (char *)lock._componentData;
            for (unsigned int i = 0; i < lock._numComponents; i++) {
                m.transformPoints((igVec3f *)vertex, (igVec3f *)vertex, 1);
                vertex += lock._stride;
            }
        }
        _vertexArray->commitComponentEdits(lock, 0);
    }
    {
        igMatrix44f normalMatrix;
        normalMatrix.invert(m);
        normalMatrix.transpose();
        if (format.hasNormals()) {
            transformVectors(IG_GFX_NORMAL, _vertexArray, normalMatrix);
        }
        if (format.hasBinormals()) {
            transformVectors(IG_GFX_BINORMAL, _vertexArray, normalMatrix);
        }
        if (format.hasTangents()) {
            transformVectors(IG_GFX_TANGENT, _vertexArray, normalMatrix);
        }
    }
}

void igGeometryAttr1_5::setPrimitiveLength(unsigned int uiPrim, unsigned int uiLength)
{
    if (_stripLengths == 0) {
        _stripLengths = igSmartPointer<igPrimLengthArray>(igPrimLengthArray::_instantiateRefFromPool(getMemoryPool()));
    }
    unsigned int count = uiPrim + 1;
    if (_stripLengths->getCount() < count) {
        _stripLengths->configure(count, kStripLengthBits, 0);
    }
    _stripLengths->setPrimLength(uiPrim, uiLength);
}

unsigned int igGeometryAttr1_5::getNumVerts() const
{
    unsigned int i;
    igPrimLengthArray *lengths;
    IG_GFX_DRAW type;

    /* matching construct: the order of the declarations; the locals declared where they are loaded swap registers from the
     * second load on, and the fields used directly give 20 bytes less */
    unsigned int vertexCount = _vertexArray->getCount();
    unsigned int offset = _offset;
    unsigned int count = _numPrims;
    type = _primType;
    lengths = _stripLengths;
    unsigned int total;
    if (_indexArray != 0) {
        total = vertexCount - offset;
    } else {
        total = 0;
        if (type == IG_GFX_DRAW_TRIANGLE_STRIP || type == IG_GFX_DRAW_TRIANGLE_FAN || type == IG_GFX_DRAW_LINE_STRIP) {
            for (i = 0; i < count; i++) {
                total += lengths->getPrimLength(i);
            }
        } else {
            if (type == IG_GFX_DRAW_POINTS) {
                total = count;
            } else {
                if (type == IG_GFX_DRAW_LINES) {
                    count *= 2;
                } else if (type == IG_GFX_DRAW_TRIANGLES) {
                    count *= 3;
                } else {
                    count = 0;
                }
                total = count;
            }
        }
    }
    return total;
}

void igGeometryAttr1_5::computeBound(igVec3f *min, igVec3f *max)
{
    float minZ = 1e20f;
    float minY = minZ;
    float minX = minZ;
    float maxZ = -1e20f;
    float maxY = maxZ;
    float maxX = maxZ;

    igComponentEditInfo lock;
    lock._componentType.setType(IG_GFX_POSITION);
    lock._startIndex = _offset;
    lock._numComponents = 0;
    _vertexArray->getEditableComponent(&lock, 0);
    for (unsigned int i = 0; i < lock._numComponents; i++) {
        igVec3f *vertex = (igVec3f *)((char *)lock._componentData + i * lock._stride);
        const igVec3f &position = *vertex;
        if (!(minX <= (*vertex)[0])) { minX = (*vertex)[0]; }
        if (!(minY <= (*vertex)[1])) { minY = (*vertex)[1]; }
        if (!(minZ <= (*vertex)[2])) { minZ = (*vertex)[2]; }
        if (maxX < position[0]) { maxX = position[0]; }
        if (maxY < position[1]) { maxY = position[1]; }
        if (maxZ < position[2]) { maxZ = position[2]; }
    }
    (*min)[0] = minX;
    (*min)[1] = minY;
    (*min)[2] = minZ;
    (*max)[0] = maxX;
    (*max)[1] = maxY;
    (*max)[2] = maxZ;
    _vertexArray->commitComponentEdits(lock, 0);
}

void igGeometryAttr1_5::postFileRead()
{
    igAttr::postFileRead();
    if (_dPds != 0 || _dPdt != 0) {
        igVertexFormat vertexFormat = _vertexArray->getVertexFormat();
        if (_dPdt != 0) {
            vertexFormat.setHasBinormals(true);
        } else {
            vertexFormat.setHasBinormals(false);
        }
        if (_dPds != 0) {
            vertexFormat.setHasTangents(true);
        } else {
            vertexFormat.setHasTangents(false);
        }
        unsigned int count = _vertexArray->getCount();
        _vertexArray->reconfigure(vertexFormat, count, _vertexArray->getUsageFlags(), 0);
        unsigned int i = 0;
        if (_dPdt != 0) {
            for (; i < count; i++) {
                _vertexArray->setBinormal(i, _dPdt->get(i));
            }
            _dPdt = 0;
        }
        i = 0;
        if (_dPds != 0) {
            for (; i < count; i++) {
                _vertexArray->setTangent(i, _dPds->get(i));
            }
            _dPds = 0;
        }
    }
}

/* Gives the first vertices their tangents, and the vertex array room for them when it has none. Fails when the list has more
 * tangents than there are vertices. */
igResult igGeometryAttr1_5::setTangents(igVec3fList *tangents)
{
    unsigned int count = tangents->getCount();
    if (_vertexArray->getCount() < count) {
        return g_resultFailure;
    }
    igVertexFormat vertexFormat = _vertexArray->getVertexFormat();
    if (!vertexFormat.hasTangents()) {
        vertexFormat.setHasTangents(true);
        _vertexArray->reconfigure(vertexFormat, _vertexArray->getCount(), _vertexArray->getUsageFlags(), 0);
    }
    for (unsigned int i = 0; i < count; i++) {
        _vertexArray->setTangent(i, tangents->get(i));
    }
    return g_resultSuccess;
}

/* The same for the binormals, bn. */
igResult igGeometryAttr1_5::setBinormals(igVec3fList *bn)
{
    unsigned int count = bn->getCount();
    if (_vertexArray->getCount() < count) {
        return g_resultFailure;
    }
    igVertexFormat vertexFormat = _vertexArray->getVertexFormat();
    if (!vertexFormat.hasBinormals()) {
        vertexFormat.setHasBinormals(true);
        _vertexArray->reconfigure(vertexFormat, _vertexArray->getCount(), _vertexArray->getUsageFlags(), 0);
    }
    for (unsigned int i = 0; i < count; i++) {
        _vertexArray->setBinormal(i, bn->get(i));
    }
    return g_resultSuccess;
}
}
}
