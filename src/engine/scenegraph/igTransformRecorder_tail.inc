namespace Gap {
namespace Sg {

void igTransformRecorder::setMvmMatrix(const igMatrix44f *matrix) {
    igMatrix44f_Copy(_mvm.m, matrix->m);
}

void igTransformRecorder::setMatrix(const igMatrix44f *matrix) {
    igMatrix44f_Copy(_m.m, matrix->m);
}
}
}

/* Traverses the children at the time the transform makes of the traversal's. */
int igCommonTraversal_TraverseTimeTransform(RecorderTraversalView *o, TransformRecorderVisitor *v) {
    int state;
    int r;
    RecorderFramePool *pool;
    int i;
    long long t;
    RecorderFrame *frame;
    pool = o->_frames;
    state = o->_state;
    if (!(pool->_used < pool->_capacity)) {
        ((Gap::Sg::igObjectPool *)pool)->grow((Gap::Core::igObject *(*)(igMemoryPoolView *))Gap::Attrs::igTimeAttr::_instantiateFromPool);
    }
    i = pool->_used;
    pool->_used = i + 1;
    frame = pool->_data[i];
    t = v->sample(o->channel());
    o->begin(t);
    frame->_time = t;
    ((Gap::Sg::igAttrStackManager *)state)->pushAttr((Gap::Attrs::igAttr *)frame);
    r = igTraversal_TraverseChildren((igTraversal *)(o), (igNode *)v);
    ((Gap::Sg::igAttrStackManager *)state)->popAttr((Gap::Attrs::igAttr *)frame);
    o->end();
    if (r == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseShader2(Gap::Sg::igTraversal *base, Gap::Sg::igShader2 *shader) {
    Gap::Sg::igCommonTraversal *traversal = (Gap::Sg::igCommonTraversal *)base;
    if (shader->configureRequired() && !shader->configure(traversal->_capabilityManager)) {
        return igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)shader);
    }
    shader->update(traversal);
    const bool useRenderPackage = shader->getRenderPackageState();
    if (useRenderPackage) {
        traversal->_sorter->beginCompoundRenderPackage(shader->isTransparent());
    }
    const int result = shader->shade(traversal);
    if (useRenderPackage) {
        traversal->_sorter->endCompoundRenderPackage();
    }
    return result;
}

int igCommonTraversal_TraverseEnvironmentMapShader2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader) {
    shader->setRenderPackageState(false);
    shader->shade(traversal);
    return 0;
}

/* The same with the state on; nothing in the game refers to it. */
int igCommonTraversal_TraverseEnvironmentMapShader2WithRenderPackage(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader) {
    shader->setRenderPackageState(true);
    shader->shade(traversal);
    return 0;
}

int igCommonTraversal_TraverseModelViewMatrixBoneSelect(DrawItemSource *arg0, DrawItemIndex *arg1) {
    char buf[64];
    DrawItemPool *pool = arg0->f72;
    int x = arg0->f52;
    int r;
    int idx;
    int cnt;
    PooledDrawItem *obj;
    int base;
    int off;
    BaseTable *a;
    if (pool->idx >= pool->cap) {
        ((Gap::Sg::igObjectPool *)pool)->grow((Gap::Core::igObject *(*)(igMemoryPoolView *))Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
    }
    idx = pool->idx;
    pool->idx = idx + 1;
    a = arg0->f248;
    obj = pool->data[idx];
    cnt = a->count;
    off = arg1->f32;
    if (cnt > 0) {
        int last = cnt - 1; base = a->data[last];
    } else {
        base = 0;
    }
    if (base == 0) {
        return 0;
    }
    if (off < 0) {
        return 0;
    }
    igMatrix44f_Multiply((float *)buf, (const float *)(base + (off << 6)), (const float *)base);
    obj->v(buf);
    ((Gap::Sg::igAttrStackManager *)x)->pushAttr((Gap::Attrs::igAttr *)obj);
    r = igTraversal_TraverseChildren((igTraversal *)arg0, (igNode *)arg1);
    ((Gap::Sg::igAttrStackManager *)x)->popAttr((igMetaObject *)(struct B_1b11b0 *)((int)Gap::Attrs::igModelViewMatrixAttr::getClassMeta()));
    if (r == 2) {
        return 2;
    }
    return 0;
}

/* Gathers the matrices the node's geometry blends by from the pushed palette and draws the node under them. */
int igCommonTraversal_TraverseBlendMatrixSelect(CompileTraversalHead *o, BlendNodeView *node) {
    char *out;
    char *palette;
    int slot;
    MatrixArrayList *l;
    int i;
    int state;
    MatrixFrame *frame;
    unsigned int n;
    int r;
    MatrixFramePool *pool;
    pool = o->_frames;
    state = o->_state;
    if (!(pool->_used < pool->_capacity)) {
        ((Gap::Sg::igObjectPool *)pool)->grow((Gap::Core::igObject *(*)(igMemoryPoolView *))Gap::Attrs::igBlendMatricesAttr::_instantiateFromPool);
    }
    slot = pool->_used;
    pool->_used = slot + 1;
    frame = pool->_data[slot];
    l = o->_palettes;
    palette = 0;
    if (l->_count > 0) {
        palette = paletteAt(l, l->_count - 1);
    }
    n = node->_boneIndices->_count;
    if (frame->_capacity < n) {
        if (frame->_matrices != 0) {
            ((Gap::Core::igObject *)frame)->free(frame->_matrices);
        }
        frame->_matrices = (char *)((Gap::Core::igObject *)frame)->mallocAligned(n << 6, 16);
        frame->_capacity = n;
    }
    frame->_count = n;
    out = frame->_matrices;
    for (i = 0; i < node->_boneIndices->_count; i++, out += 64) {
        igMatrix44f_Copy((float *)out, (const float *)(palette + (node->_boneIndices->_data[i] << 6)));
    }
    ((Gap::Sg::igAttrStackManager *)state)->pushAttr((Gap::Attrs::igAttr *)frame);
    r = igCommonTraversal_TraverseAttrSet((igCommonTraversal *)o, (igAttrSet *)node);
    ((Gap::Sg::igAttrStackManager *)state)->popAttr((Gap::Attrs::igAttr *)frame);
    if (r == 2) {
        return 2;
    }
    return 0;
}

/* Draws what the segment's name is overridden with, the override switched off below it, or else its children. */
int igCommonTraversal_TraverseSegment(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igSegment *segment) {
    int result;
    Gap::Sg::igNode *override = traversal->getSegmentOverride(segment->getName());
    if (override != 0) {
        traversal->pushSegmentOverride(segment->getName(), 0);
        result = traversal->dispatch(override);
        traversal->popSegmentOverride(segment->getName());
    } else {
        result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)segment);
    }
    return result;
}

int igCommonTraversal_TraverseTimeSwitch(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTimeSwitch *node) {
    const long long time = traversal->getTime();
    igSmartPointer<Gap::Sg::igNode> child(node->getNode((double)(time / 1000000000) + (double)(time % 1000000000) / 1000000000), kRetainReference);
    if (child == 0) {
        return 0;
    }
    return traversal->dispatch(child);
}

