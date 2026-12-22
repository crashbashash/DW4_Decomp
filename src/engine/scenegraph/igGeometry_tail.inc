namespace Gap {
namespace Sg {

int igIntersectTraversal::intersect(igNode *traversedNode) {
    HitTraversal *self = (HitTraversal *)this;
    HitNode *node = (HitNode *)traversedNode;
    HitReport volumeReport;
    HitReport segmentReport;
    HitMatrix inverse;
    HitReport pointReport;
    HitBound *bound = node->bound;
    if (bound == 0) {
        return 0;
    }
    if (self->matrices->count > 1) {
        HitBound *previous = bound;
        HitMetaView *m = bound->getMeta();
        HitBoundList *cache = self->cache;
        bound = cache->data[m->index];
        ((Gap::Core::igObject *)bound)->copy((Gap::Core::igObject *)previous, 1);
        FUN_001901b0(bound, topMatrix(self));
    }
    if (self->flags & 1) {
        if (FUN_0018ffa0((void **)self->query->volume, (void **)bound) != 0) {
            int r;
            HitMatrix *m;
            volumeReport.type = 1;
            volumeReport.context = self->context;
            m = topMatrix(self);
            volumeReport.object = 0;
            volumeReport.matrix = m;
            volumeReport.query = self->query;
            r = self->callback(self, node, &volumeReport);
            if (r != 0) {
                return r;
            }
        } else {
            return 1;
        }
    }
    if (self->flags & 2) {
        if (((Gap::Core::igObject *)node)->isOfType((igMetaObject *)Gap::Sg::igGeometry::getClassMeta()) != 0 || ((Gap::Core::igObject *)node)->isOfType(((igMetaObject **)g_igCompiledGraph_metaObject)[0]) != 0) {
            bool hit;
            unsigned int i;
            HitSegmentList *segments;
            unsigned int count;
            segments = self->query->segments;
            hit = false;
            count = segments->count;
            for (i = 0; i < count; i++) {
                HitSegment *segment = segments->data[i];
                if (FUN_00190010((void **)bound, (int)segment) != 0) {
                    int r;
                    HitMatrix *m;
                    segmentReport.type = 2;
                    segmentReport.context = self->context;
                    m = topMatrix(self);
                    segmentReport.object = segment;
                    segmentReport.matrix = m;
                    segmentReport.query = self->query;
                    hit = true;
                    r = self->callback(self, node, &segmentReport);
                    if (r != 0) {
                        return r;
                    }
                }
            }
            if (!hit) {
                return 1;
            }
        }
    }
    if (self->flags & 4) {
        if (((Gap::Core::igObject *)node)->isOfType(Gap::Sg::igGeometry::getClassMeta()) != 0) {
            HitMatrix *matrix;
            unsigned int attrCount;
            unsigned int segmentCount;
            int whichFaces;
            HitAttrList *attrs;
            HitSegmentList *segments;
            unsigned int s;
            HitMatrixStack *stack = self->matrices;
            int n = stack->count;
            matrix = &stack->data[n - 1];
            if (n > 1) {
                igMatrix44f_Invert((float *)&inverse, (const float *)matrix);
            }
            attrs = node->attrs;
            attrCount = attrs->count;
            segments = self->query->segments;
            segmentCount = segments->count;
            for (s = 0; s < segmentCount; s++) {
                HitBound *volume = (HitBound *)segments->data[s];
                whichFaces = self->query->_intersectFaceType->get(s);
                unsigned int a;
                if (self->matrices->count > 1) {
                    ((Gap::Core::igObject *)self->scratch)->copy((Gap::Core::igObject *)volume, 1);
                    igRay_Transform((igRay *)self->scratch, (const float *)((const void *)&inverse));
                    volume = self->scratch;
                }
                for (a = 0; a < attrCount; a++) {
                    HitAttr *attr = attrs->data[a];
                    if (((Gap::Core::igObject *)attr)->isOfType((igMetaObject *)(((void *)Gap::Attrs::igGeometryAttr::getClassMeta()))) != 0 || ((Gap::Core::igObject *)attr)->isOfType(((igMetaObject **)DAT_0055f158)[0]) != 0) {
                        int *f = &pointReport.first;
                        int *g = &pointReport.second;
                        *f = -1;
                        *g = -1;
                        while (igIntersectTraversal_IntersectRay(self, attr, (igRay *)volume, pointReport.point, pointReport.normal, pointReport.first, pointReport.second, whichFaces, true)) {
                            HitSegment *segment = segments->data[s];
                            int r;
                            pointReport.type = 4;
                            pointReport.context = self->context;
                            pointReport.index = a;
                            pointReport.matrix = matrix;
                            pointReport.object = segment;
                            pointReport.query = self->query;
                            Vec3f_TransformProjective((float *)&pointReport.local, (const float *)&pointReport.point, (const float *)matrix);
                            {
                                float dx = segment->x - pointReport.local.vec[0];
                                float dy = segment->y - pointReport.local.vec[1];
                                float dz = segment->z - pointReport.local.vec[2];
                                pointReport.distance = sqrtf(dx * dx + dy * dy + dz * dz);
                            }
                            r = self->callback(self, node, &pointReport);
                            if (r != 0) {
                                return r;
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

int igIntersectTraversal_TraverseNode(void) {
    return 0;
}

int igIntersectTraversal_TraverseGroup(A_1cf990 *arg0, B_1cf990 *arg1) {
    Ls_1cf990 *l;
    int n;
    int r;
    int k;
    Ls_1cf990 *m;
    S_1cf990 *o;
    l = arg1->f28;
    if (l != 0) {
        n = l->n;
    } else {
        n = 0;
    }
    if (n == 0) return 0;
    ((Gap::Core::igObjectList *)arg0->f36)->append((Gap::Core::igObject *)arg1);
    r = ((Gap::Sg::igIntersectTraversal *)arg0)->intersect((Gap::Sg::igNode *)arg1);
    if (r == 0) {
        r = igTraversal_TraverseChildren((igTraversal *)arg0, (igNode *)arg1);
    }
    m = arg0->f36;
    k = m->n - 1;
    o = m->data[k];
    if (o != 0) {
        o->f4 = o->f4 - 1;
        if (((unsigned long long) ((long long) o->f4 << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)o);
        }
    }
    List_RemoveWordAt((igDataList *)m, k);
    m->data[m->n] = 0;
    if (r == 2) return 2;
    return 0;
}

int igIntersectTraversal_TraverseTransform(ModelTraversal *self, TraversalNode *node) {
    int result;
    if (self->enabled != 0) {
        int r = self->callback(self, node);
        if (r == 1) {
            return 0;
        }
        if (r == 2) {
            int meta = (int)Gap::Sg::igNode::getClassMeta();
            int got = node->getMeta();
            if (got != meta) {
                return passStop(igTraversal_TraverseChildren((igTraversal *)(self), (igNode *)node));
            }
        }
    }
    node->setContext(self->context());
    ((Gap::Core::igObjectList *)self->nodes)->append((Gap::Core::igObject *)node);
    result = ((Gap::Sg::igIntersectTraversal *)self)->intersect((Gap::Sg::igNode *)node);
    if (result == 0) {
        ((Gap::Utils::igMatrixStack *)self->matrices)->pushPreMultiply(node->transform);
        result = igTraversal_TraverseChildren((igTraversal *)(self), (igNode *)node);
        {
            MatrixStack *s = self->matrices;
            TraversalMatrix m;
            s->count = s->count - 1;
            igMatrix44f_Copy((float *)&m, (const float *)&s->data[s->count]);
        }
    }
    {
        int last;
        NodeStack *s = self->nodes;
        NodeRefObject *o;
        last = s->count - 1;
        o = s->data[last];
        if (o != 0) {
            o->_refCount = o->_refCount - 1;
            if (((unsigned long long)((long long)(int)o->_refCount << 0x29) >> 0x29) == 0) {
                igObject_Destroy((igObject *)o);
            }
        }
        List_RemoveWordAt((igDataList *)s, last);
        s->data[s->count] = 0;
    }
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
                return passStop(igTraversal_TraverseChildren((::igTraversal *)self, (::igNode *)geometry));
            }
        }
    }
    igVolume *bound = geometry->_bound;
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
                FUN_001b1fa0((::igGeometryAttr *)attr, &min, &max);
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
                igVertexData *weights = igGeometryAttr2_GetVertexArray((igGeometryAttr2 *)attr)->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
                /* Retail skips an attribute with no weight stream, the reverse of the test above. */
                if (weights == 0) {
                    continue;
                }
                found = true;
                FUN_001b21d0((A_1b21d0 *)attr, &min, &max);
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
            igSmartPointer<igAABox> box((igAABox *)igAABox_CreateInstance((int)self->getMemoryPool()));
            box->_min = boundMin;
            box->_max = boundMax;
            geometry->_bound = (igVolume *)box.p;
            bound = (igVolume *)box.p;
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

void FUN_001d0130(SceneTransformNode *self, SceneRenderer *renderer, SceneMatrix *parent, int context) {
    SceneMatrix world;
    int i;
    int count;
    SceneDrawItem *item;
    SceneDrawItemPool *pool;
    void *state;
    int meta;
    int got;
    SceneTransformNode *child;
    self->setContext(context);
    igMatrix44f_SetIdentity((float *)&world);
    igMatrix44f_Multiply((float *)&world, (const float *)&self->local, (const float *)parent);
    igMatrix44f_Multiply((float *)(self->block + g_igMatrixObject_mMetaField->_offset), (const float *)&self->bind, (const float *)&world);
    count = 0;
    if (self->children != 0) {
        count = self->children->count;
    }
    for (i = 0; i < count; i++) {
        child = self->children->data[i];
        meta = (int)g_unlinkedTransformClass_metaObject;
        got = child->getMeta();
        if (meta == got) {
            FUN_001d0130(child, renderer, &world, context);
        } else {
            pool = renderer->pool;
            if (!(pool->used < pool->capacity)) {
                igObjectPool_Grow((::igObjectPool *)pool, (igObject *(*)(int))((void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool));
            }
            item = pool->data[pool->used++];
            item->setMatrix(&world);
            state = renderer->state;
            ((Gap::Sg::igAttrStackManager *)state)->pushAttr((Gap::Attrs::igAttr *)item);
            ((Gap::Sg::igTraversal *)renderer)->dispatch((Gap::Core::igObject *)child);
            ((Gap::Sg::igAttrStackManager *)state)->popAttr((Gap::Attrs::igAttr *)item);
        }
    }
}

