namespace Gap {
namespace Sg {

/* Picks the number of triangles for a resolution from 0 to 1 and edits the instance's indices to it: vertices above the
 * top one are replaced by the ones they collapse into, and the ones that come back are read from the mesh again. */
void igMultiResolutionMeshInstance::setResolution(float resolution) {
    igUnsignedShortList *topVertices;
    igIndexArray *meshIndices;
    unsigned short *indices;
    unsigned short j;
    unsigned short *parents;
    unsigned short *split;
    unsigned short *walk;
    unsigned int done;
    int word;
    igBitMask *changed;
    int wordCount;
    unsigned int end;
    igGeometryAttr *geometry = (igGeometryAttr *)_attributes->get(0);
    igMultiResolutionMeshCore *mesh = _mrmCore;
    unsigned int minimum = mesh->_minimumPolygonCount;
    unsigned int maximum = mesh->_maximumPolygonCount;
    topVertices = mesh->_folderArray.p;
    _currentPolygonCount = (unsigned int)((float)minimum + resolution * (float)(maximum - minimum));
    /* the highest vertex so many triangles use; a triangle that uses no higher one comes along */
    if (_currentPolygonCount != minimum) {
        _currentVertexCount = topVertices->get(_currentPolygonCount - 1);
        if (_currentPolygonCount < maximum) {
            if (_currentVertexCount == topVertices->get(_currentPolygonCount)) {
                _currentPolygonCount = _currentPolygonCount + 1;
            }
        }
    } else {
        _currentVertexCount = _mrmCore->_minimumVertexCount - 1;
    }
    if (_lastPolygonCount != _currentPolygonCount) {
        meshIndices = _mrmCore->_indexArray.p;
        indices = _instanceArray->getEditableIndices16(0, 0, -1);
        parents = (unsigned short *)_mrmCore->_proxyArray->_data;
        if (_lastVertexCount > _currentVertexCount) {
            /* fewer: each vertex above the top one gives way to its parent, until one is low enough */
            unsigned int count = _currentPolygonCount * 3;
            for (unsigned int i = 0; i < count; i++, indices++) {
                if (*indices > _currentVertexCount) {
                    do {
                        *indices = parents[*indices];
                    } while (*indices > _currentVertexCount);
                }
            }
            _lastVertexCount = _currentVertexCount;
        } else if (_currentVertexCount > _lastVertexCount) {
            /* More: the parents of the vertices that come back are marked. An index that shows a marked one is read
             * from the mesh again and brought down to the new top vertex; then the triangles that were not there
             * follow. */
            unsigned int splitCount = _currentVertexCount - _lastVertexCount;
            walk = indices;
            split = &parents[_lastVertexCount];
            /* matching construct: _terminalArrayBits->setBit(*split) written out; the call takes other registers in 17
             * places */
            unsigned int vertex;
            for (j = 0; j <= splitCount; j++) {
                vertex = *split;
                changed = _terminalArrayBits.p;
                word = vertex >> 5;
                unsigned int bit = 1 << (vertex & 0x1f);
                unsigned int *element = &((unsigned int *)changed->_data)[word];
                wordCount = changed->_count;
                unsigned int bits = bit | *element;
                if (wordCount != 0 && word >= 0 && word < wordCount) {
                    *element = bits;
                }
                split++;
            }
            done = _lastPolygonCount * 3;
            unsigned short *source = (unsigned short *)meshIndices->_indexData;
            for (unsigned int i = 0; i < done; i++, walk++, source++) {
                if (_terminalArrayBits->isOn(*walk)) {
                    int top;
                    unsigned short vertex = *source;
                    top = _currentVertexCount;
                    while (vertex > top) {
                        vertex = parents[vertex];
                    }
                    *walk = vertex;
                }
            }
            end = _currentPolygonCount * 3;
            memcpy(walk, source, (end - done) * sizeof(unsigned short));
            for (; done < end; done++, walk++) {
                int top;
                unsigned short vertex = *walk;
                top = _currentVertexCount;
                while (vertex > top) {
                    vertex = parents[vertex];
                }
                *walk = vertex;
            }
            _terminalArrayBits->clearAll();
            _lastVertexCount = _currentVertexCount;
        }
        _instanceArray->commitIndexEdits(indices, 0, 0, -1);
        _lastPolygonCount = _currentPolygonCount;
        geometry->configurePrimitive(IG_GFX_DRAW_TRIANGLES, _currentPolygonCount, 0);
    }
}
}
}
