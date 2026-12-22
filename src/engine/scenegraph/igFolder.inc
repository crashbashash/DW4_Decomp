void igFolder_ListDirectories(void **arg0) {
    void *temp_a0;

    *arg0 = 0;
    temp_a0 = *arg0;
    if (temp_a0 != 0) {
        *(int *)((char *)(temp_a0) + 4) = (int) (*(int *)((char *)(temp_a0) + 4) + 1);
    }
}

namespace Gap {
namespace Sg {

/* The full path of a shader file in the shader folder, null without a folder or when the file cannot be opened. */
igSmartPointer< ::igStringObj> igIniShaderManager::getShaderFilePath(const char *shaderFileName)
{
    igFolder *folder = _shaderFolder.p;
    if (folder == 0) {
        return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
    }
    igMemoryPoolView *pool = g_useOwnerAllocator != 0 ? Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent) : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
    igSmartPointer<igFile> file = igSmartPointer<igFile>(igFile::_instantiateFromPool(pool));
    igSmartPointer< ::igStringObj> result((::igStringObj *)0, kRetainReference);
    igFile *opened = file->fopen(stringText(folder->getPathToFile(shaderFileName).p), "r");
    if (opened != 0) {
        igMemoryPoolView *stringPool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleString);
        result.release();
        result.p = (::igStringObj *)igStringObj_Create((int)stringPool);
        igStringObj_Set(result, file->_fileName.p);
        file->fclose();
    }
    return result;
}
}
}

Gap::Sg::igJoint *igInverseKinematicsHandle_GetJoint(Gap::Sg::igInverseKinematicsHandle *handle, int index) {
    return (Gap::Sg::igJoint *)handle->_joints->get(index);
}

/* The nearest triangle of a geometry attribute the ray hits after (primIndex, polyIndex): igGeometryAttr1_5::intersectRay
 * for either geometry class, with the vertices, the indices and the strip lengths taken from the attribute. */
bool igIntersectTraversal_IntersectRay(HitTraversal *traversal, HitAttr *attr, const Gap::Math::igRay *ray, igVec3f &intersectPoint, igVec3f &norm, int &primIndex, int &polyIndex, int whichFaces, bool findNextIntersection) {
    Gap::Attrs::igGeometryAttr1_5 *geometry;
    igGeometryAttr2 *geometry2;
    unsigned short *indices;
    bool hit;
    unsigned int primitiveCount;
    unsigned int offset;
    IG_GFX_DRAW primitiveType;
    char *positions;
    unsigned int stride;
    igVertexArrayLock lock;
    geometry = dw4_cast_or_null<Gap::Attrs::igGeometryAttr1_5>((Gap::Core::igObject *)attr);
    if (geometry != 0) {
        geometry2 = 0;
    } else {
        geometry2 = dw4_cast_or_null<igGeometryAttr2>((Gap::Core::igObject *)attr);
    }
    indices = 0;
    hit = false;
    igSmartPointer<Gap::Gfx::igIndexArray> indexArray(0, kRetainReference);
    igSmartPointer<Gap::Gfx::igPrimLengthArray> lengths(0, kRetainReference);
    igVertexArrayLock_Init(&lock);
    if (geometry != 0) {
        igVertexFormat format = geometry->_vertexArray->getVertexFormat();
        if (format.getBlendIndexCount() != 0 || format.getBlendWeightCount() != 0) {
            return false;
        }
        offset = geometry->_offset;
        primitiveCount = geometry->_numPrims;
        primitiveType = (IG_GFX_DRAW)geometry->_primType;
        lock.setType(IG_GFX_POSITION);
        lock.componentIndex = 0;
        lock.count = 0;
        geometry->_vertexArray->getEditableComponent(&lock, 0);
        positions = lock.data;
        stride = lock.stride;
        if (geometry->_indexArray != 0) {
            indices = geometry->_indexArray->getEditableIndices16(0, 0, -1);
            indexArray = geometry->_indexArray;
        }
        lengths = geometry->getPrimLengthArray();
    } else if (geometry2 != 0) {
        const igSmartPointer<Gap::Gfx::igVertexArray2> vertices = igGeometryAttr2_GetVertexArray(geometry2);
        if (vertices->findVertexData(IG_VERTEX_COMPONENT_INDEX, 0) != 0 || vertices->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0) != 0) {
            return false;
        }
        offset = geometry2->_offset;
        primitiveCount = geometry2->_numPrims;
        primitiveType = (IG_GFX_DRAW)geometry2->_primType;
        geometry2->_vertexArray->getCount(0);
        Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)vertices->findVertexData(IG_VERTEX_COMPONENT_POSITION, 0)->_data, &g_igVec3fList_metaObject);
        positions = (char *)list->getArray();
        stride = sizeof(igVec3f);
        if (igGeometryAttr2_GetIndexArray(geometry2).get()) {
            indices = igGeometryAttr2_GetIndexArray(geometry2)->getEditableIndices16(0, 0, -1);
            indexArray = igGeometryAttr2_GetIndexArray(geometry2);
        }
        /* Retail asks the igGeometryAttr1_5 pointer here too, which is null on this path. */
        lengths = geometry->getPrimLengthArray();
    } else {
        return false;
    }
    if (!findNextIntersection || primIndex == -1 || polyIndex == -1) {
        primIndex = -1;
        polyIndex = -1;
    }
    int step = 0;
    bool supported = true;
    bool alternating = false;
    switch (primitiveType) {
    case IG_GFX_DRAW_TRIANGLES:
        step = 3;
        break;
    case IG_GFX_DRAW_TRIANGLE_STRIP:
        step = 1;
        if (whichFaces != Gap::Math::igRay::BOTH_SIDES) {
            alternating = true;
        }
        break;
    case IG_GFX_DRAW_POINTS:
    case IG_GFX_DRAW_LINES:
    case IG_GFX_DRAW_LINE_STRIP:
    case IG_GFX_DRAW_TRIANGLE_FAN:
    default:
        supported = false;
        break;
    }
    if (supported) {
        unsigned int prim;
        int vertex;
        for (prim = 0, vertex = 0; prim < primitiveCount; prim++) {
            int remaining;
            if (lengths != 0) {
                remaining = lengths->getPrimLength(prim) - 2;
            } else {
                remaining = 0;
            }
            for (;;) {
                int first;
                int second;
                int third;
                if (alternating && (vertex & 1) == 1) {
                    first = 0;
                    second = 2;
                    third = 1;
                } else {
                    first = 0;
                    second = 1;
                    third = 2;
                }
                int a = offset + (indices != 0 ? indices[vertex + first] : vertex + first);
                int b = offset + (indices != 0 ? indices[vertex + second] : vertex + second);
                int c = offset + (indices != 0 ? indices[vertex + third] : vertex + third);
                if (!(Gap::Math::igIntersect::intersectRay(ray, *(igVec3f *)(positions + a * stride), *(igVec3f *)(positions + b * stride),
                                                             *(igVec3f *)(positions + c * stride), intersectPoint, norm, whichFaces) < 0.0f)
                        && ((int)prim > primIndex || ((int)prim == primIndex && polyIndex < vertex))) {
                    primIndex = prim;
                    hit = true;
                    polyIndex = vertex;
                    break;
                }
                remaining -= step;
                vertex += step;
                if (remaining <= 0) {
                    break;
                }
            }
            if (hit) {
                break;
            }
            if (lengths != 0) {
                vertex += 2;
            }
        }
    }
    if (geometry != 0) {
        geometry->_vertexArray->commitComponentEdits(lock, 1);
    }
    if (indices != 0) {
        indexArray->commitIndexEdits(indices, 1, 0, -1);
    }
    return hit;
}
