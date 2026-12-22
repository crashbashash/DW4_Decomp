namespace Gap {
namespace Sg {

/* The nearest triangle of a geometry attribute the ray hits after (primIndex, polyIndex): igGeometryAttr1_5::intersectRay
 * for either geometry class, with the vertices, the indices and the strip lengths taken from the attribute. */
bool igIntersectTraversal::intersectRay(igAttr *geoAttr, const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, int &primIndex, int &polyIndex, int whichFaces, bool findNextIntersection)
{
    igGeometryAttr2 *geometry2;
    bool hit;
    unsigned int primitiveCount;
    unsigned int offset;
    IG_GFX_DRAW primitiveType;
    char *positions;
    unsigned int stride;
    igGeometryAttr1_5 *geometry = dw4_cast_or_null<igGeometryAttr1_5>(geoAttr);
    if (geometry != 0) {
        geometry2 = 0;
    } else {
        geometry2 = dw4_cast_or_null<igGeometryAttr2>(geoAttr);
    }
    unsigned short *indices = 0;
    hit = false;
    igSmartPointer<igIndexArray> indexArray(0);
    igSmartPointer<igPrimLengthArray> lengths(0);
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
        const igSmartPointer<igVertexArray2> vertices = geometry2->getVertexArray();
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
        if (geometry2->getIndexArray().get()) {
            indices = geometry2->getIndexArray()->getEditableIndices16(0, 0, -1);
            indexArray = geometry2->getIndexArray();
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
        if (whichFaces != igRay::BOTH_SIDES) {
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
        geometry->_vertexArray->commitComponentEdits(lock, IG_GFX_COMMIT_UNCHANGED);
    }
    if (indices != 0) {
        indexArray->commitIndexEdits(indices, 1, 0, -1);
    }
    return hit;
}

void igIntersectTraversal::registerClass(igMetaObject *meta) {
    _registerClass(travProcs, meta);
}

void igIntersectTraversal::userInstantiate(bool fromPersistentObject)
{
    igTraversal::userInstantiate(fromPersistentObject);
    if (!fromPersistentObject) {
        cacheTravProcs();
    }
}

/* Second copy of the slot 8 forwarder. */
void igIntersectTraversal::userRelease()
{
    igTraversal::userRelease();
}

void igIntersectTraversal::userRegister() {
    travProcs = igTraversalFunctionList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
}

void igIntersectTraversal::userUnregister() {
    igObject::release(travProcs);
}

void igIntersectTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igTraversal::_registerClass(tpl, meta);
    if (meta->isOfType(igNode::getClassTypeSafe())) {
        if (meta->isOfType(igGeometry::getClassTypeSafe())) {
            _setFunction(tpl, meta, igIntersectGeometry);
            return;
        }
        if (meta->isOfType(igTransform::getClassTypeSafe())) {
            _setFunction(tpl, meta, igIntersectTransform);
            return;
        }
        if (meta->isOfType(igGroup::getClassTypeSafe())) {
            _setFunction(tpl, meta, igIntersectGroup);
            return;
        }
        _setFunction(tpl, meta, igIntersectNode);
    }
}

void igIntersectTraversal::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    _volumes = igVolume::getRegisteredVolumesCopy(getMemoryPool());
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
IG_TRAVERSAL_RETURN igIntersectTraversal::intersect(igNode *node)
{
    igHit volumeHit;
    igHit boundHit;
    igMatrix44f inverse(0);
    igVolume *bound = node->_bound;
    if (bound == 0) {
        return IG_TRAVERSAL_CONTINUE;
    }
    if (_matStack->getCount() > 1) {
        igVolume *own = bound;
        igMetaObject *meta = bound->getMeta();
        igVolumeList *volumes = _volumes;
        bound = volumes->getArray()[meta->_id];
        bound->copy(own, kDeepCopy);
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
            const IG_TRAVERSAL_RETURN result = _hitProc(this, node, &volumeHit);
            if (result != IG_TRAVERSAL_CONTINUE) {
                return result;
            }
        } else {
            return IG_TRAVERSAL_PRUNE;
        }
    }
    if (_mode & RAYS_VOLUME) {
        if (node->isOfType(igGeometry::getClassMeta()) || node->isOfType(Gap::Sg::igCompiledGraph::getClassMeta())) {
            bool hit;
            igRayList *rays = _probe->_rays;
            hit = false;
            unsigned int count = rays->getCount();
            for (unsigned int i = 0; i < count; i++) {
                igRay *ray = rays->get(i);
                if (bound->intersect(ray)) {
                    boundHit._type = RAYS_VOLUME;
                    boundHit._path = _nodeStack;
                    const igMatrix44f *matrix = &getTopMatrix();
                    boundHit._ray = ray;
                    boundHit._modelMat = matrix;
                    boundHit._probe = _probe;
                    hit = true;
                    const IG_TRAVERSAL_RETURN result = _hitProc(this, node, &boundHit);
                    if (result != IG_TRAVERSAL_CONTINUE) {
                        return result;
                    }
                }
            }
            if (!hit) {
                return IG_TRAVERSAL_PRUNE;
            }
        }
    }
    if (_mode & RAYS_POLYGON) {
        if (node->isOfType(igGeometry::getClassMeta())) {
            unsigned int attrCount;
            igMatrixStack *stack = _matStack;
            const int depth = stack->getCount();
            const igMatrix44f *matrix = &stack->get(depth - 1);
            if (depth > 1) {
                inverse.invert(*matrix);
            }
            igAttrList *attrs = ((igGeometry *)node)->_attributes;
            attrCount = attrs->getCount();
            igRayList *rays = _probe->_rays;
            unsigned int rayCount = rays->getCount();
            for (unsigned int r = 0; r < rayCount; r++) {
                igRay *ray = rays->get(r);
                int whichFaces = _probe->_intersectFaceType->get(r);
                if (_matStack->getCount() > 1) {
                    _ray->copy(ray, kDeepCopy);
                    _ray->transform(inverse);
                    ray = _ray;
                }
                for (unsigned int a = 0; a < attrCount; a++) {
                    igAttr *attr = attrs->get(a);
                    if (attr->isOfType(igGeometryAttr::getClassMeta()) || attr->isOfType(igGeometryAttr2::getClassMeta())) {
                        igHit polygonHit;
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
                            polygonHit._pos.transformPoint(polygonHit._geomPos, *matrix);
                            {
                                float dx = own->_pos[0] - polygonHit._pos[0];
                                float dy = own->_pos[1] - polygonHit._pos[1];
                                float dz = own->_pos[2] - polygonHit._pos[2];
                                polygonHit._len = sqrtf(dx * dx + dy * dy + dz * dz);
                            }
                            const IG_TRAVERSAL_RETURN result = _hitProc(this, node, &polygonHit);
                            if (result != IG_TRAVERSAL_CONTINUE) {
                                return result;
                            }
                        }
                    }
                }
            }
        }
    }
    return IG_TRAVERSAL_CONTINUE;
}
}
}

namespace Gap {
namespace Sg {

IG_TRAVERSAL_RETURN igIntersectNode(igTraversal *traversal, igObject *object) {
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igIntersectGroup(igTraversal *trav, igObject *object) {
    igIntersectTraversal *traversal = (igIntersectTraversal *)trav;
    igGroup *group = (igGroup *)object;
    if (group->getChildCount() == 0) {
        return IG_TRAVERSAL_CONTINUE;
    }
    traversal->_nodeStack->append(group);
    IG_TRAVERSAL_RETURN result = traversal->intersect(group);
    if (result == IG_TRAVERSAL_CONTINUE) {
        result = igTraverseGroup(traversal, group);
    }
    igNodeList *stack = traversal->_nodeStack;
    stack->remove(stack->getCount() - 1);
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igIntersectTransform(igTraversal *trav, igObject *object) {
    igIntersectTraversal *traversal = (igIntersectTraversal *)trav;
    igTransform *transform = (igTransform *)object;
    if (traversal->_nodeSelectProcEnabled) {
        const IG_TRAVERSAL_SELECT_NODE_RETURN selection = traversal->_nodeSelectProc(traversal, transform);
        if (selection == IG_SELECT_NODE_IGNORE) {
            return IG_TRAVERSAL_CONTINUE;
        }
        if (selection == IG_SELECT_NODE_PASS_THROUGH) {
            igMetaObject *meta = igNode::getClassMeta();
            if (transform->getMeta() != meta) {
                if (igTraverseGroup(traversal, transform) == IG_TRAVERSAL_STOP) {
                    return IG_TRAVERSAL_STOP;
                }
                return IG_TRAVERSAL_CONTINUE;
            }
        }
    }
    transform->update(traversal->getTime());
    traversal->_nodeStack->append(transform);
    IG_TRAVERSAL_RETURN result = traversal->intersect(transform);
    if (result == IG_TRAVERSAL_CONTINUE) {
        traversal->_matStack->pushPreMultiply(transform->_m);
        result = igTraverseGroup(traversal, transform);
        traversal->_matStack->pop();
    }
    igNodeList *stack = traversal->_nodeStack;
    stack->remove(stack->getCount() - 1);
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

/* Selects the geometry, gives it a bounding box from its attributes when it has none, and tests it with itself on
 * the node stack. */
IG_TRAVERSAL_RETURN igIntersectGeometry(igTraversal *trav, igObject *object) {
    igIntersectTraversal *self = (igIntersectTraversal *)trav;
    igGeometry *geometry = (igGeometry *)object;
    if (self->_nodeSelectProcEnabled) {
        IG_TRAVERSAL_SELECT_NODE_RETURN selection = self->_nodeSelectProc(self, geometry);
        if (selection == IG_SELECT_NODE_IGNORE) {
            return IG_TRAVERSAL_CONTINUE;
        }
        if (selection == IG_SELECT_NODE_PASS_THROUGH) {
            if (geometry->getMeta() != igNode::getClassMeta()) {
                if (igTraverseGroup(self, geometry) == IG_TRAVERSAL_STOP) {
                    return IG_TRAVERSAL_STOP;
                }
                return IG_TRAVERSAL_CONTINUE;
            }
        }
    }
    igVolume *bound = geometry->_bound;
    if (bound == 0) {
        bool found = false;
        unsigned int count = geometry->_attributes->getCount();
        igVec3f min;
        igVec3f boundMin;
        igVec3f boundMax;
        boundMin[0] = boundMin[1] = boundMin[2] = 1e20f;
        boundMax[0] = boundMax[1] = boundMax[2] = -1e20f;
        for (unsigned int i = 0; i < count; i++) {
            igAttr *attr = geometry->_attributes->get(i);
            igVec3f max;
            if (attr->isOfType(igGeometryAttr::getClassMeta())) {
                const igVertexFormat &format = ((igGeometryAttr *)attr)->_vertexArray->getVertexFormat();
                if (format.getBlendIndexCount() != 0 || format.getBlendWeightCount() != 0) {
                    continue;
                }
                found = true;
                getGeometryBound((igGeometryAttr *)attr, &min, &max);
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
                igVertexData *weights = ((igGeometryAttr2 *)attr)->getVertexArray()->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
                /* Retail skips an attribute with no weight stream, the reverse of the test above. */
                if (weights == 0) {
                    continue;
                }
                found = true;
                getGeometryBound((igGeometryAttr2 *)attr, &min, &max);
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
            igSmartPointer<igAABox> box = igAABox::_instantiateRefFromPool(self->getMemoryPool());
            box->_min = boundMin;
            box->_max = boundMax;
            geometry->_bound = box;
            bound = box;
        }
    }
    IG_TRAVERSAL_RETURN result = IG_TRAVERSAL_CONTINUE;
    if (bound != 0) {
        self->_nodeStack->append(geometry);
        result = self->intersect(geometry);
        igNodeList *stack = self->_nodeStack;
        stack->remove(stack->getCount() - 1);
    }
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}
}
}
