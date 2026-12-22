namespace Gap {
namespace Sg {

/* The nearest triangle of a geometry attribute the ray hits after (primIndex, polyIndex): igGeometryAttr1_5::intersectRay
 * for either geometry class, with the vertices, the indices and the strip lengths taken from the attribute. */
bool igIntersectTraversal::intersectRay(igAttr *geoAttr, const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, int &primIndex, int &polyIndex, int whichFaces, bool findNextIntersection)
{
    igGeometryAttr1_5 *geometry;
    igGeometryAttr2 *geometry2;
    unsigned short *indices;
    bool hit;
    unsigned int primitiveCount;
    unsigned int offset;
    IG_GFX_DRAW primitiveType;
    char *positions;
    unsigned int stride;
    geometry = dw4_cast_or_null<igGeometryAttr1_5>(geoAttr);
    if (geometry != 0) {
        geometry2 = 0;
    } else {
        geometry2 = dw4_cast_or_null<igGeometryAttr2>(geoAttr);
    }
    indices = 0;
    hit = false;
    igSmartPointer<igIndexArray> indexArray(0, kRetainReference);
    igSmartPointer<igPrimLengthArray> lengths(0, kRetainReference);
    igComponentEditInfo lock;
    if (geometry != 0) {
        igVertexFormat format = geometry->_vertexArray->getVertexFormat();
        if (format.getBlendIndexCount() != 0 || format.getBlendWeightCount() != 0) {
            return false;
        }
        offset = geometry->_offset;
        primitiveCount = geometry->_numPrims;
        primitiveType = (IG_GFX_DRAW)geometry->_primType;
        lock._componentType.setType(IG_GFX_POSITION);
        lock._startIndex = 0;
        lock._numComponents = 0;
        geometry->_vertexArray->getEditableComponent(&lock, 0);
        positions = (char *)lock._componentData;
        stride = lock._stride;
        if (geometry->_indexArray != 0) {
            indices = geometry->_indexArray->getEditableIndices16(0, 0, -1);
            indexArray = geometry->_indexArray;
        }
        lengths = geometry->getPrimLengthArray();
    } else if (geometry2 != 0) {
        const igSmartPointer<igVertexArray2> vertices = igGeometryAttr2_GetVertexArray(geometry2);
        if (vertices->findVertexData(IG_VERTEX_COMPONENT_INDEX, 0) != 0 || vertices->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0) != 0) {
            return false;
        }
        offset = geometry2->_offset;
        primitiveCount = geometry2->_numPrims;
        primitiveType = (IG_GFX_DRAW)geometry2->_primType;
        geometry2->_vertexArray->getCount(0);
        Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)vertices->findVertexData(IG_VERTEX_COMPONENT_POSITION, 0)->_data.p, &g_igVec3fList_metaObject);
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

void igIntersectTraversal::registerClass(igMetaObject *meta) {
    _registerClass(travProcs, meta);
}

void igIntersectTraversal::userConstruct(int flag)
{
    igTraversal::userConstruct(flag);
    if (flag == 0) {
        cacheTravProcs();
    }
}

/* Second copy of the slot 8 forwarder. */
void igIntersectTraversal::userDestruct()
{
    igTraversal::userDestruct();
}

void igIntersectTraversal::userRegister() {
    travProcs = igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
}

void igIntersectTraversal::userUnregister() {
    igObject::release(travProcs);
}

void igIntersectTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igTraversal::_registerClass(tpl, meta);
    if (igMetaObject_IsOfType(meta, igNode::getClassTypeSafe())) {
        if (igMetaObject_IsOfType(meta, igGeometry::getClassTypeSafe())) {
            _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseGeometry);
            return;
        }
        if (igMetaObject_IsOfType(meta, igTransform::getClassTypeSafe())) {
            _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseTransform);
            return;
        }
        if (igMetaObject_IsOfType(meta, igGroup::getClassTypeSafe())) {
            _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseGroup);
            return;
        }
        _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseNode);
    }
}

void igIntersectTraversal::resetFields(int flags) {
    igObject::resetFields(flags);
    _volumes = Gap::Math::igVolume::getRegisteredVolumesCopy(getMemoryPool());
    reset();
}

void igIntersectTraversal::reset()
{
    _matStack->reset();
    _matStack->push(g_matrix44Identity);
    _nodeStack->removeAll();
}

void igIntersectTraversal::begin(igNode *root)
{
    igTraversal::begin(root);
}

void igIntersectTraversal::end(igNode *root)
{
    igTraversal::end(root);
}

/* Tests the node's bound with the probe's volume and rays and a geometry's polygons with the rays, as the mode asks,
 * and calls the hit function for each hit. A bound that is missed ends the test of the node with IG_TRAVERSAL_PRUNE. */
int igIntersectTraversal::intersect(igNode *node)
{
    igHit volumeHit;
    igHit boundHit;
    float inverse[16];
    igHit polygonHit;
    igVolume *bound = node->_bound;
    if (bound == 0) {
        return 0;
    }
    if (_matStack->_count > 1) {
        igVolume *own = bound;
        igMetaObject *meta = bound->getMeta();
        igVolumeList *volumes = _volumes;
        bound = volumes->getArray()[meta->_id];
        bound->copy(own, 1);
        bound->transform(getTopMatrix());
    }
    if (_mode & VOLUME_VOLUME) {
        if (_probe->_volume->intersect(bound)) {
            volumeHit._type = VOLUME_VOLUME;
            volumeHit._path = _nodeStack;
            const igMatrix44f *matrix = &getTopMatrix();
            volumeHit._ray = 0;
            volumeHit._modelMat = matrix;
            volumeHit._probe = _probe;
            const int result = _hitProc(this, node, &volumeHit);
            if (result != 0) {
                return result;
            }
        } else {
            return 1;
        }
    }
    if (_mode & RAYS_VOLUME) {
        if (node->isOfType(igGeometry::getClassMeta()) || node->isOfType(Gap::Sg::igCompiledGraph::getClassMeta())) {
            bool hit;
            unsigned int i;
            igRayList *rays;
            unsigned int count;
            rays = _probe->_rays;
            hit = false;
            count = rays->_count;
            for (i = 0; i < count; i++) {
                igRay *ray = rays->get(i);
                if (bound->intersect(ray)) {
                    boundHit._type = RAYS_VOLUME;
                    boundHit._path = _nodeStack;
                    const igMatrix44f *matrix = &getTopMatrix();
                    boundHit._ray = ray;
                    boundHit._modelMat = matrix;
                    boundHit._probe = _probe;
                    hit = true;
                    const int result = _hitProc(this, node, &boundHit);
                    if (result != 0) {
                        return result;
                    }
                }
            }
            if (!hit) {
                return 1;
            }
        }
    }
    if (_mode & RAYS_POLYGON) {
        if (node->isOfType(igGeometry::getClassMeta())) {
            const igMatrix44f *matrix;
            unsigned int attrCount;
            unsigned int rayCount;
            int whichFaces;
            igAttrList *attrs;
            igRayList *rays;
            unsigned int r;
            igMatrixStack *stack = _matStack;
            const int depth = stack->_count;
            matrix = &stack->get(depth - 1);
            if (depth > 1) {
                igMatrix44f_Invert(inverse, matrix->m);
            }
            attrs = ((igGeometry *)node)->_attributes;
            attrCount = attrs->_count;
            rays = _probe->_rays;
            rayCount = rays->_count;
            for (r = 0; r < rayCount; r++) {
                igRay *ray = rays->get(r);
                whichFaces = _probe->_intersectFaceType->get(r);
                unsigned int a;
                if (_matStack->_count > 1) {
                    _ray->copy(ray, 1);
                    _ray->transform((const igMatrix44f &)inverse);
                    ray = _ray;
                }
                for (a = 0; a < attrCount; a++) {
                    igAttr *attr = attrs->get(a);
                    if (attr->isOfType(igGeometryAttr::getClassMeta()) || attr->isOfType(igGeometryAttr2::getClassMeta())) {
                        polygonHit._primIndex = -1;
                        polygonHit._polyIndex = -1;
                        while (intersectRay(attr, ray, polygonHit._geomPos, polygonHit._normal, polygonHit._primIndex, polygonHit._polyIndex, whichFaces, true)) {
                            igRay *own = rays->get(r);
                            polygonHit._type = RAYS_POLYGON;
                            polygonHit._path = _nodeStack;
                            polygonHit._attrIndex = a;
                            polygonHit._modelMat = matrix;
                            polygonHit._ray = own;
                            polygonHit._probe = _probe;
                            Vec3f_TransformProjective((float *)&polygonHit._pos, (const float *)&polygonHit._geomPos, matrix->m);
                            {
                                float dx = own->_pos[0] - polygonHit._pos[0];
                                float dy = own->_pos[1] - polygonHit._pos[1];
                                float dz = own->_pos[2] - polygonHit._pos[2];
                                polygonHit._len = sqrtf(dx * dx + dy * dy + dz * dz);
                            }
                            const int result = _hitProc(this, node, &polygonHit);
                            if (result != 0) {
                                return result;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
}
}

igSmartPointer<Gap::Gfx::igIndexArray> igGeometryAttr2_GetIndexArray(igGeometryAttr2 *attr) {
    return attr->_indexArray;
}

int igIntersectTraversal_TraverseNode(Gap::Sg::igTraversal *traversal, Gap::Core::igObject *object) {
    return 0;
}

int igIntersectTraversal_TraverseGroup(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igGroup *group) {
    int result;
    if (group->getChildCount() == 0) {
        return 0;
    }
    traversal->_nodeStack->append(group);
    result = traversal->intersect(group);
    if (result == 0) {
        result = igTraversal_TraverseChildren(traversal, group);
    }
    Gap::Sg::igNodeList *stack = traversal->_nodeStack;
    stack->remove(stack->_count - 1);
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igIntersectTraversal_TraverseTransform(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igTransform *transform) {
    int result;
    if (traversal->_nodeSelectProcEnabled) {
        const int selection = traversal->_nodeSelectProc((igTraversal *)traversal, (igNode *)transform);
        if (selection == 1) {
            return 0;
        }
        if (selection == 2) {
            igMetaObject *meta = Gap::Sg::igNode::getClassMeta();
            if (transform->getMeta() != meta) {
                return passStop(igTraversal_TraverseChildren(traversal, transform));
            }
        }
    }
    transform->update(traversal->getTime());
    traversal->_nodeStack->append(transform);
    result = traversal->intersect(transform);
    if (result == 0) {
        traversal->_matStack->pushPreMultiply(transform->_m);
        result = igTraversal_TraverseChildren(traversal, transform);
        Gap::Utils::igMatrixStack *matrices = traversal->_matStack;
        float popped[16];
        matrices->_count--;
        igMatrix44f_Copy(popped, ((igMatrix44f *)matrices->_data)[matrices->_count].m);
    }
    Gap::Sg::igNodeList *stack = traversal->_nodeStack;
    stack->remove(stack->_count - 1);
    return passStop(result);
}

/* Selects the geometry, gives it a bounding box from its attributes when it has none, and tests it with itself on
 * the node stack. */
int igIntersectTraversal_TraverseGeometry(Gap::Sg::igIntersectTraversal *self, Gap::Sg::igGeometry *geometry) {
    if (self->_nodeSelectProcEnabled) {
        int selection = self->_nodeSelectProc((::igTraversal *)self, (::igNode *)geometry);
        if (selection == 1) {
            return 0;
        }
        if (selection == 2) {
            if (geometry->getMeta() != Gap::Sg::igNode::getClassMeta()) {
                return passStop(igTraversal_TraverseChildren(self, geometry));
            }
        }
    }
    Gap::Math::igVolume *bound = geometry->_bound;
    if (bound == 0) {
        bool found = false;
        unsigned int count = geometry->_attributes->getCount();
        igVec3f min;
        igVec3f max;
        igVec3f boundMin;
        igVec3f boundMax;
        boundMin[0] = boundMin[1] = boundMin[2] = 1e20f;
        boundMax[0] = boundMax[1] = boundMax[2] = -1e20f;
        for (unsigned int i = 0; i < count; i++) {
            Gap::Attrs::igAttr *attr = geometry->_attributes->get(i);
            if (attr->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta())) {
                const igVertexFormat &format = ((Gap::Attrs::igGeometryAttr *)attr)->_vertexArray->getVertexFormat();
                if (format.getBlendIndexCount() != 0 || format.getBlendWeightCount() != 0) {
                    continue;
                }
                found = true;
                igGeometryAttr_GetBound((Gap::Attrs::igGeometryAttr *)attr, &min, &max);
                if (min[0] < boundMin[0]) {
                    boundMin[0] = min[0];
                }
                if (max[0] > boundMax[0]) {
                    boundMax[0] = max[0];
                }
                if (min[1] < boundMin[1]) {
                    boundMin[1] = min[1];
                }
                if (max[1] > boundMax[1]) {
                    boundMax[1] = max[1];
                }
                if (min[2] < boundMin[2]) {
                    boundMin[2] = min[2];
                }
                if (max[2] > boundMax[2]) {
                    boundMax[2] = max[2];
                }
            } else if (attr->isOfType(igGeometryAttr2::getClassMeta())) {
                Gap::Gfx::igVertexData *weights = igGeometryAttr2_GetVertexArray((igGeometryAttr2 *)attr)->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
                /* Retail skips an attribute with no weight stream, the reverse of the test above. */
                if (weights == 0) {
                    continue;
                }
                found = true;
                igGeometryAttr2_GetBound((igGeometryAttr2 *)attr, &min, &max);
                if (min[0] < boundMin[0]) {
                    boundMin[0] = min[0];
                }
                if (max[0] > boundMax[0]) {
                    boundMax[0] = max[0];
                }
                if (min[1] < boundMin[1]) {
                    boundMin[1] = min[1];
                }
                if (max[1] > boundMax[1]) {
                    boundMax[1] = max[1];
                }
                if (min[2] < boundMin[2]) {
                    boundMin[2] = min[2];
                }
                if (max[2] > boundMax[2]) {
                    boundMax[2] = max[2];
                }
            }
        }
        if (found) {
            igSmartPointer<Gap::Math::igAABox> box(Gap::Math::igAABox::_instantiateFromPool(self->getMemoryPool()));
            box->_min = boundMin;
            box->_max = boundMax;
            geometry->_bound = (Gap::Math::igVolume *)box.p;
            bound = (Gap::Math::igVolume *)box.p;
        }
    }
    int result = 0;
    if (bound != 0) {
        self->_nodeStack->append(geometry);
        result = self->intersect(geometry);
        Gap::Sg::igNodeList *stack = self->_nodeStack;
        stack->remove(stack->getCount() - 1);
    }
    return passStop(result);
}
