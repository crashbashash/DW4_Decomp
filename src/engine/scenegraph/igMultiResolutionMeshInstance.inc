namespace Gap {
namespace Sg {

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
