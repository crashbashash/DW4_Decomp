namespace Gap {
namespace Sg {

void igCompileTraversal::registerClass(igMetaObject *arg0) {
    int tpl = (int)DAT_00562648[0];
    _registerClass((igTraversalFunctionList *)(igTraversalFunctionList *)tpl, arg0);
}

void igCompileTraversal::userRegister() {
    *(int *)0x562648 = (int)Gap::Sg::igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(*(int *)0x587038));
}

void igCompileTraversal::userUnregister() {
    void *temp_a0;

    temp_a0 = *(void **)0x562648;
    if (temp_a0 != 0) {
        *(int *)((char *)temp_a0 + 4) = (int) (*(int *)((char *)temp_a0 + 4) - 1);
        if (((unsigned long long) ((long long) *(int *)((char *)temp_a0 + 4) << 0x29) >> 0x29) == 0) {
            igObject_Destroy((::igObject *)temp_a0);
        }
    }
}

void igCompileTraversal::userConstruct(int flag)
{
    igCommonTraversal::userConstruct(flag);
    if (flag == 0) {
        cacheTravProcs();
    }
}

void igCompileTraversal::reset() {
    clearEntries((RefCountedEntryList *)_mvmList.get());
    clearEntries((RefCountedEntryList *)_xformInfoList.get());
    *(int *)((char *)_transformList.get() + 8) = 0;
    clearEntries((RefCountedEntryList *)_bmpaList.get());
    _containsShader = false;
    _isSkin = false;
}

void igCompileTraversal::userDestruct()
{
    igCommonTraversal::userDestruct();
    reset();
}

void igCompileTraversal::_registerClass(igTraversalFunctionList *arg0, igMetaObject *arg1) {
    Gap::Sg::igCommonTraversal::_registerClass((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1);
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igProjectiveShadowShader::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseProjectiveShadowShader);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, g_igDOFShader_metaObject) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)FUN_001bcd90);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igEnvironmentMapShader2::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseEnvironmentMapShader2);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, g_igMultiTextureShader_metaObject) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)FUN_001bcda0);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, g_igCartoonShader_metaObject) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)FUN_001bcdb0);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, g_igBumpMapShader_metaObject) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)FUN_001bcdc0);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igPlanarShadowShader::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraversePlanarShadowShader);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, g_igShader_metaObject) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)FUN_001bcde0);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igGeometry::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseGeometry);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, g_igJoint_metaObject) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseJointTransform);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igTransform::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseTransform);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, g_igCompiledGraph_metaObject) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)FUN_001bd0e0);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igModelViewMatrixBoneSelect::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseModelViewMatrixBoneSelect);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igBlendMatrixSelect::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseBlendMatrixSelect);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igActor::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseActor);
        return;
    }
    if (igMetaObject_IsOfType((igMetaObject *)arg1, Gap::Sg::igSegment::getClassMeta()) != 0) {
        Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)arg0, (igMetaObject *)arg1, (igTraversalFunction *)igCompileTraversal_TraverseSegment);
    }
}

void igCompileTraversal::begin(igNode *arg1) {
    int a1 = (int)_vc.get();
    if (a1 != 0) {
        L0 *stack = (L0 *)_attrStack.get();
        ((VC104 *)(stack->f16->f16[stack->f68[Gap::Attrs::igClearAttr::getClassMeta()->_id]]->f20))->vX(a1, (int)stack);
    }
    {
    igSmartPointer<T_1bb880> matrix((T_1bb880 *)((void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(((Gap::Core::igObject *)this)->getMemoryPool())));
    igSmartPointer<T_1bb880> info((T_1bb880 *)((void *)igCompiledTransform_Create(((Gap::Core::igObject *)this)->getMemoryPool())));
    T_1bb880 **slot = &info->f12;
    T_1bb880 *old = *slot;
    if (old != 0) {
        --old->_refCount;
        if ((old->_refCount & 0x7FFFFF) == 0) {
            igObject_Destroy(old);
        }
    }
    *slot = 0;
    info->f8 = -1;
    info->f32 = 0;
    _currentBoneIndex = 1;
    int identity[16];
    igMatrix44f_SetIdentity((float *)identity);
    ((Gap::Sg::igCommonTraversal *)((int)(::igCompileTraversal *)this))->setViewMatrix((const igMatrix44f *)identity);
    matrix->setMatrix((int)&_viewMat);
    ((Gap::Core::igObjectList *)_mvmList)->append((Gap::Core::igObject *)matrix.p);
    ((Gap::Core::igObjectList *)_xformInfoList.get())->append((Gap::Core::igObject *)info.p);
    ((igAttrStackManager *)(_attrStack.get()))->pushAttr((igAttr *)matrix.p);
    }
    if (_userTimeState != 0) {
        ((VC128L *)this)->vX(_timeLong);
    }
    igTraversal::begin(arg1);
}

void igCompileTraversal::end(igNode *arg1) {
    popMatrix();
    ::igCompileTraversal *flat = (::igCompileTraversal *)this;
    ((Gap::Sg::igSorter *)flat->_sorter)->closeDisplayList((Gap::Sg::igAttrStackManager *)flat->_attrStack);
    if (_userTimeState != 0) {
        ((DW4VC_132_0 *)(((char *)((::igCompileTraversal *)this) + 0)))->vX();
    }
    igTraversal::end(arg1);
}
}
}

int igCompileTraversal_TraverseTransform(int arg0, int arg1) {
    return igTransform_CompileChildrenAndPopMatrix(igTransform_CompilePushMatrix((Gap::Sg::igTransform *)arg1, (Gap::Sg::igCompileTraversal *)arg0), (igTransform *)arg1, (igCompileTraversal *)arg0);
}

/* A joint: a transform whose class this build does not register (its meta object stays empty), with an
 * inverse joint matrix and a matrix object the compiled graph lists. */
struct UnlinkedTransformView : Gap::Sg::igTransform {
    char _pad108[64];
    ::igMatrixObject *_matrixObject;
};

/* Compiles one transform: its matrix attribute (model-view for the plain target, vertex-blend for a blend
 * unit) is made, pushed on the attribute stack and kept on the transform; returns the compiled matrix. */
float *igTransform_CompilePushMatrix(Gap::Sg::igTransform *self, Gap::Sg::igCompileTraversal *traversal) {
    /* matching construct: regalloc.py — top, mvm, info and the matrix-object list's append index declared ahead
     * of manager and base (allocator ids); that append is written out over the flat list */
    igObject *top;
    Gap::Attrs::igModelViewMatrixAttr *mvm;
    Gap::Sg::igCompiledTransform *info;
    int index;
    self->update(traversal->getTime());
    int target = self->_target;
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    float *base = 0;
    if (target == 0) {
        top = topAttr(((AttrObjectStackList *)manager->_attrStacks.p)->_data[manager->getAttrHandle(Gap::Attrs::igModelViewMatrixAttr::getClassMeta())]);
        mvm = Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool());
        info = igCompiledTransform_Create(traversal->getMemoryPool());
        traversal->_transformList->append(self);
        const char *name = self->getName();
        if (name != 0) {
            igStringObj_Set(info->_name, name);
        }
        info->_source = self->_transformInput;
        if (info->_source == 0) {
            mvm->setMatrix(self->_m);
        }
        info->_parentIdx = traversal->_mvmList->find((Gap::Attrs::igModelViewMatrixAttr *)top, 0);
        info->_boneIndex = traversal->_currentBoneIndex;
        traversal->_currentBoneIndex = traversal->_currentBoneIndex + 1;
        if (self->isOfType(g_igJoint_metaObject)) {
            if (traversal->_jointChainCount_ == 1) {
                info->_isJointChainStart = true;
            }
            info->_invJoint = (igMatrix44f *)((char *)self + g_igJoint_inverseOriginalTransformField->_offset);
            info->_moIdx = traversal->_moList->_count;
            igObject *matrixObject = ((UnlinkedTransformView *)self)->_matrixObject;
            igTDataList<igObject *> *objects = (igTDataList<igObject *> *)traversal->_moList.p;
            index = objects->getCount();
            if (index < objects->_capacity) {
                objects->_count = objects->_count + 1;
            } else {
                ((Gap::Core::igDataList *)objects)->resizeAndSetCount(index + 1, 4);
            }
            objects->_data[index] = matrixObject;
        }
        traversal->_mvmList->append(mvm);
        traversal->_xformInfoList->append(info);
        mvm->release();
        info->release();
        manager->pushAttr(mvm);
        self->_mvm = mvm;
        return (float *)&mvm->_m;
    }
    int unit = target - 1;
    top = topAttr(((AttrObjectStackList *)manager->_attrStacks.p)->_data[manager->getAttrHandle(Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), unit)]);
    if (top != 0) {
        base = (float *)((char *)top + g_igVertexBlendMatrixAttr_mField[0]->_offset);
    }
    Gap::Attrs::igVertexBlendMatrixAttr *attr = (Gap::Attrs::igVertexBlendMatrixAttr *)takePooled((igObjectPool *)traversal->_blendMatrixPool.p, (void *)Gap::Attrs::igVertexBlendMatrixAttr::_instantiateFromPool);
    attr->setUnitID((short)unit);
    if (base != 0) {
        igMatrix44f_Multiply((float *)((char *)attr + g_igVertexBlendMatrixAttr_mField[0]->_offset), (float *)&self->_m, base);
    } else {
        attr->setMatrix(self->_m);
    }
    manager->pushAttr(attr);
    self->_mvm = attr;
    return (float *)((char *)attr + g_igVertexBlendMatrixAttr_mField[0]->_offset);
}

int igTransform_CompileChildrenAndPopMatrix(float *matrix, igTransform *self, igCompileTraversal *traversal) {
    int result;
    igAttrStackManager *manager;
    int target;
    manager = (igAttrStackManager *)traversal->_attrStack;
    target = self->_target;
    result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)self);
    if (target == 0) {
        ((Gap::Sg::igAttrStackManager *)manager)->popAttr((igMetaObject *)Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    } else {
        ((Gap::Sg::igAttrStackManager *)manager)->popAttr((igMetaObject *)Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), target - 1);
    }
    return result == 2 ? 2 : 0;
}

int igCompileTraversal_TraverseJointTransform(igTraversal *traversal, igTransform *node) {
    int result;
    igCompileTraversal *self = (igCompileTraversal *)traversal;
    self->_jointChainCount_++;
    if (self->_jointChainCount_ == 1) {
        igAttrStackManager *manager = (igAttrStackManager *)self->_attrStack;
        igObject *top = topAttr(((AttrObjectStackList *)manager->_attrStacks)->_data[((int *)manager->_attrStackIndexTable)[Gap::Attrs::igModelViewMatrixAttr::getClassMeta()->_id]]);
        igTDataList<igObject *> *mvms = (igTDataList<igObject *> *)self->_mvmList;
        self->_jointBaseMvmIndex = mvms->find(top);
    }
    result = igCompileTraversal_TraverseTransform((int)traversal, (int)node);
    self->_jointChainCount_--;
    return result;
}

/* A geometry's compiled transform record (igCompiledTransform_Create creates it). */
struct XformInfo_1bc1e0 : igObject {
    int _matrixIndex;
    igSmartPointer<igObject> _transform;
    char _pad16[12];
    unsigned char _shared;
    char _pad29[3];
    int _blendIndex;
};
class MatrixAttrView_1bc1e0 : public igVirtualObject {
public:
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void setMatrix(const void *matrix);
};
class GeometryAttrView_1bc1e0 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual int getMeta();
};
struct BoolAttr_1bc1e0 { char _pad0[12]; unsigned char _enabled; };
static inline void releaseKnown_1bc1e0(igObject *o) {
    o->release();
}
static inline AttrObjectStack *stackFor_1bc1e0(igAttrStackManager *m, igMetaObject *meta) {
    return ((AttrObjectStackList *)m->_attrStacks)->_data[((int *)m->_attrStackIndexTable)[meta->_id]];
}
static inline igObject *current_1bc1e0(AttrObjectStack *s) {
    if (s->_cachedOverride >= 0) return s->_data[s->_cachedOverride];
    if (s->_count != 0) return s->get(s->_count - 1);
    return (igObject *)s->_default;
}
/* Grows [mn, mx] to cover [bmin, bmax], one component at a time through igVec3f::operator[]. */
static inline void grow_1bc1e0(igVec3f &mn, igVec3f &mx, const igVec3f &bmin, const igVec3f &bmax) {
    if (FUN_001bcd70(bmin.vec, 0) < *FUN_001bcd60(mn.vec, 0)) *FUN_001bcd60(mn.vec, 0) = FUN_001bcd70(bmin.vec, 0);
    if (FUN_001bcd70(bmax.vec, 0) > *FUN_001bcd60(mx.vec, 0)) *FUN_001bcd60(mx.vec, 0) = FUN_001bcd70(bmax.vec, 0);
    if (FUN_001bcd70(bmin.vec, 1) < *FUN_001bcd60(mn.vec, 1)) *FUN_001bcd60(mn.vec, 1) = FUN_001bcd70(bmin.vec, 1);
    if (FUN_001bcd70(bmax.vec, 1) > *FUN_001bcd60(mx.vec, 1)) *FUN_001bcd60(mx.vec, 1) = FUN_001bcd70(bmax.vec, 1);
    if (FUN_001bcd70(bmin.vec, 2) < *FUN_001bcd60(mn.vec, 2)) *FUN_001bcd60(mn.vec, 2) = FUN_001bcd70(bmin.vec, 2);
    if (FUN_001bcd70(bmax.vec, 2) > *FUN_001bcd60(mx.vec, 2)) *FUN_001bcd60(mx.vec, 2) = FUN_001bcd70(bmax.vec, 2);
}

int igCompileTraversal_TraverseGeometry(igCompileTraversal *self, igGeometry *geometry) {
    if (geometry->_trigger == 0) {
        return 0;
    }
    int n = ((igTDataList<igObject *> *)geometry->_attributes)->_count;
    igVec3f mn;
    igVec3f mx;
    mn[0] = mn[1] = mn[2] = 1e20f;
    mx[0] = mx[1] = mx[2] = -1e20f;
    igTDataList<igObject *> *list = (igTDataList<igObject *> *)geometry->_attributes;
    int i;
    /* matching construct: `found` declared after `i` gives it s3 (retail); declared first it takes s0 */
    bool found = false;
    for (i = 0; i < n; i++) {
        igVec3f bmin;
        igVec3f bmax;
        igObject *attr = list->_data[i];
        if (((Gap::Core::igObject *)attr)->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta()) != 0) {
            FUN_001b1fa0((igGeometryAttr *)attr, &bmin, &bmax);
            grow_1bc1e0(mn, mx, bmin, bmax);
            found = true;
        } else if (DAT_0055f158[0] == ((GeometryAttrView_1bc1e0 *)attr)->getMeta()) {
            FUN_001b21d0((A_1b21d0 *)attr, (igVec3f *)&bmin, (igVec3f *)&bmax);
            grow_1bc1e0(mn, mx, bmin, bmax);
            found = true;
        }
    }
    if (found) {
        if (self->_bound == 0) {
            Gap::Math::igAABox *box = Gap::Math::igAABox::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool());
            ((igSmartPointer<Gap::Math::igAABox> &)self->_bound) = box;
            ((Gap::Math::igAABox *)(Gap::Math::igVolume *)self->_bound)->_min = mn;
            ((Gap::Math::igAABox *)(Gap::Math::igVolume *)self->_bound)->_max = mx;
            releaseKnown_1bc1e0((::igObject *)box);
        } else {
            igVec3f curMin = ((Gap::Math::igAABox *)(Gap::Math::igVolume *)self->_bound)->_min;
            igVec3f curMax = ((Gap::Math::igAABox *)(Gap::Math::igVolume *)self->_bound)->_max;
            grow_1bc1e0(curMin, curMax, mn, mx);
            ((Gap::Math::igAABox *)(Gap::Math::igVolume *)self->_bound)->_min = curMin;
            ((Gap::Math::igAABox *)(Gap::Math::igVolume *)self->_bound)->_max = curMax;
        }
    }
    if ((geometry->_flags & 0x20) != 0) {
        return 0;
    }
    {
        /* matching construct: the meta before the stack test, and `hasList` before `restore` (s4 vs s3) */
        igMetaObject *listMeta = g_igVertexBlendMatrixListAttr_metaObject;
        bool hasList = !(stackFor_1bc1e0((igAttrStackManager *)self->_attrStack, listMeta)->_count == 0);
        igObject *restore = 0;
        bool pushed = false;
        if (hasList) {
            igSmartPointer<XformInfo_1bc1e0> info((XformInfo_1bc1e0 *)igCompiledTransform_Create(((Gap::Core::igObject *)self)->getMemoryPool()));
            info->_transform = 0;
            info->_matrixIndex = -2;
            info->_blendIndex = -1;
            info->_shared = 0;
            igObject *mvm = (igObject *)Gap::Attrs::igModelViewMatrixAttr::getIdentityAttr();
            ((Gap::Core::igObjectList *)self->_mvmList)->append((Gap::Core::igObject *)mvm);
            ((Gap::Core::igObjectList *)self->_xformInfoList)->append((Gap::Core::igObject *)info.p);
            ((Gap::Sg::igAttrStackManager *)self->_attrStack)->pushAttr((Gap::Attrs::igAttr *)mvm);
            restore = topAttr(stackFor_1bc1e0((igAttrStackManager *)self->_attrStack, listMeta));
            ((Gap::Sg::igAttrStackManager *)self->_attrStack)->pushAttr((Gap::Attrs::igAttr *)restore);
        } else if (((BoolAttr_1bc1e0 *)current_1bc1e0(stackFor_1bc1e0((igAttrStackManager *)self->_attrStack, Gap::Attrs::igVertexBlendStateAttr::getClassMeta())))->_enabled != 0) {
            igTDataList<igObject *> *palettes = (igTDataList<igObject *> *)self->_boneMatrixPaletteList;
            igObject *palette = palettes->_count > 0 ? palettes->get(palettes->_count - 1) : 0;
            if (palette != 0) {
                igSmartPointer<MatrixAttrView_1bc1e0> mvm((MatrixAttrView_1bc1e0 *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool()));
                igSmartPointer<XformInfo_1bc1e0> info((XformInfo_1bc1e0 *)igCompiledTransform_Create(((Gap::Core::igObject *)self)->getMemoryPool()));
                info->_transform = 0;
                info->_matrixIndex = 0;
                info->_blendIndex = -1;
                info->_shared = 0;
                mvm->setMatrix(&g_matrix44Identity);
                ((Gap::Core::igObjectList *)self->_mvmList)->append((Gap::Core::igObject *)mvm.p);
                ((Gap::Core::igObjectList *)self->_xformInfoList)->append((Gap::Core::igObject *)info.p);
                ((Gap::Sg::igAttrStackManager *)self->_attrStack)->pushAttr((Gap::Attrs::igAttr *)mvm.p);
                pushed = true;
            }
        }
        ((Gap::Sg::igSorter *)self->_sorter)->addGeometry((Gap::Sg::igGeometry *)geometry, (Gap::Sg::igAttrStackManager *)self->_attrStack);
        if (hasList) {
            ((Gap::Sg::igAttrStackManager *)self->_attrStack)->popAttr((Gap::Attrs::igAttr *)restore);
            ((Gap::Sg::igAttrStackManager *)self->_attrStack)->popAttr((igMetaObject *)((struct B_1b11b0 *)Gap::Attrs::igModelViewMatrixAttr::getClassMeta()));
        } else if (pushed) {
            ((Gap::Sg::igAttrStackManager *)self->_attrStack)->popAttr((igMetaObject *)((struct B_1b11b0 *)Gap::Attrs::igModelViewMatrixAttr::getClassMeta()));
        }
    }
    return 0;
}

float *FUN_001bcd60(float *v, int i) {
    return &v[i];
}

float FUN_001bcd70(const float *v, int i) {
    return v[i];
}

int igCompileTraversal_TraverseProjectiveShadowShader(igCompileTraversal *self) {
    self->_containsShader = 1;
    return 2;
}

int FUN_001bcd90(void *arg0) {
    *(char *)((char *)(arg0) + 484) = 1;
    return 2;
}

int FUN_001bcda0(void *arg0) {
    *(char *)((char *)(arg0) + 484) = 1;
    return 2;
}

int FUN_001bcdb0(void *arg0) {
    *(char *)((char *)(arg0) + 484) = 1;
    return 2;
}

int FUN_001bcdc0(void *arg0) {
    *(char *)((char *)(arg0) + 484) = 1;
    return 2;
}

int igCompileTraversal_TraversePlanarShadowShader(igCompileTraversal *self) {
    self->_containsShader = 1;
    return 2;
}

int FUN_001bcde0(void *arg0) {
    *(char *)((char *)(arg0) + 484) = 1;
    return 2;
}

int igCompileTraversal_TraverseEnvironmentMapShader2(igCompileTraversal *self, void **arg1) {
    ((Gap::Core::igObjectList *)self->_environmentShader2List)->append((Gap::Core::igObject *)arg1);
    ((DW4VC_176_1 *)(arg1))->vX((int)(self));
    return 0;
}

int igCompileTraversal_TraverseModelViewMatrixBoneSelect(igCompileTraversal *self, int *arg1) {
    X_1bce40 *temp_s2;
    X_1bce40 *temp_v0;
    int temp_s0;
    int temp_s1;
    temp_s0 = self->_attrStack;
    self->_isSkin = 1;
    temp_s2 = ((X_1bce40 *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool()));
    temp_v0 = ((X_1bce40 *)igCompiledTransform_Create(((Gap::Core::igObject *)self)->getMemoryPool()));
    temp_v0->f8 = arg1[8];
    ((Gap::Core::igObjectList *)self->_mvmList)->append((Gap::Core::igObject *)temp_s2);
    ((Gap::Core::igObjectList *)self->_xformInfoList)->append((Gap::Core::igObject *)temp_v0);
    temp_s2->f4 = temp_s2->f4 - 1;
    if (((unsigned long long) ((long long) temp_s2->f4 << 0x29) >> 0x29) == 0) {
        igObject_Destroy((igObject *)temp_s2);
    }
    temp_v0->f4 = temp_v0->f4 - 1;
    if (((unsigned long long) ((long long) temp_v0->f4 << 0x29) >> 0x29) == 0) {
        igObject_Destroy((igObject *)temp_v0);
    }
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushAttr((Gap::Attrs::igAttr *)temp_s2);
    temp_s1 = igTraversal_TraverseChildren((igTraversal *)self, (igNode *)arg1);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popAttr((Gap::Attrs::igAttr *)temp_s2);
    if (temp_s1 == 2) {
        return 2;
    }
    return 0;
}

int igCompileTraversal_TraverseBlendMatrixSelect(A_1bcf70 *arg0, B_1bcf70 *arg1) {
    Obj_1bcf70 *o;
    int s0;
    s0 = arg0->f52;
    arg0->f496 = 1;
    o = ((Obj_1bcf70 *)Gap::Attrs::igBlendMatrixPaletteAttr::_instantiateFromPool(((Gap::Core::igObject *)arg0)->getMemoryPool()));
    ((Gap::Core::igObjectList *)arg0->f504)->append((Gap::Core::igObject *)o);
    o->refs = o->refs - 1;
    if ((o->refs & 0x7FFFFF) == 0) igObject_Destroy((igObject *)o);
    unsigned int n = arg1->f40->count;
    if (o->f24 < n) {
        if (o->f12 != 0) ((Gap::Core::igObject *)o)->free((void *)o->f12);
        if (o->f16 != 0) ((Gap::Core::igObject *)o)->free(o->f16);
        o->f16 = ((int *)((Gap::Core::igObject *)o)->malloc(n * 4));
        o->f24 = n;
    }
    o->f20 = n;
    int i = 0;
    while (i < arg1->f40->count) {
        o->f16[i] = arg1->f40->data[i];
        i++;
    }
    ((Gap::Sg::igAttrStackManager *)s0)->pushAttr((Gap::Attrs::igAttr *)o);
    int r = igCommonTraversal_TraverseAttrSet((igCommonTraversal *)arg0, (igAttrSet *)arg1);
    ((Gap::Sg::igAttrStackManager *)s0)->popAttr((Gap::Attrs::igAttr *)o);
    if (r == 2) return 2;
    return 0;
}

int FUN_001bd0e0(int arg0, void *arg1) {
    if (*(int *)((char *)(*(int *)((char *)(arg1) + 32)) + 8) > 0) {
        ((DW4VC_124_0 *)(((char *)(arg1) + 0)))->vX();
    }
    if (igTraversal_TraverseChildren((igTraversal *)arg0, (igNode *)arg1) == 2) {
        return 2;
    }
    return 0;
}

int igCompileTraversal_TraverseActor(void) {
    return 0;
}

int igCompileTraversal_TraverseSegment(void) {
    return 0;
}

template <class T> static inline void setValueAt(igTDataList<T> *list, int i, T value) {
    if (list->_count != 0 && i >= 0 && i < list->_count) {
        list->_data[i] = value;
    }
}
template <class T> static inline void appendValue(igTDataList<T> *list, T value) {
    int n = list->_count;
    if (n < list->_capacity) {
        list->_count = list->count() + 1;
    } else {
        ((Gap::Core::igDataList *)list)->resizeAndSetCount(n + 1, 4);
    }
    list->_data[n] = value;
}

static inline void appendAttr(igTDataList<Gap::Attrs::igAttr *> *const &list, Gap::Attrs::igAttr *attr) {
    int n;
    igTDataList<Gap::Attrs::igAttr *> *attrs = list;
    n = attrs->_count;
    if (n < attrs->_capacity) {
        attrs->_count = attrs->count() + 1;
    } else {
        ((Gap::Core::igDataList *)attrs)->resizeAndSetCount(n + 1, 4);
    }
    attrs->_data[n] = attr;
}

/* Appends a display list's attributes to the graph's, nested display lists expanded in place. */
void igCompiledGraph_AppendDisplayList(Gap::Sg::igCompiledGraph *graph, Gap::Attrs::igDisplayListAttr *displayList) {
    int i;
    int n;
    n = displayList->_contents->_count;
    for (i = 0; i < n; i++) {
        int count;
        Gap::Attrs::igAttr *attr = displayList->_contents->getArray()[i];
        if (attr->isOfType(Gap::Attrs::igDisplayListAttr::getClassMeta()) != 0) {
            igCompiledGraph_AppendDisplayList(graph, (Gap::Attrs::igDisplayListAttr *)attr);
        } else {
            igTDataList<Gap::Attrs::igAttr *> *attributes = graph->_attributes;
            count = attributes->_count;
            if (count < attributes->_capacity) {
                attributes->_count = attributes->count() + 1;
            } else {
                ((Gap::Core::igDataList *)attributes)->resizeAndSetCount(count + 1, 4);
            }
            attributes->_data[count] = attr;
        }
    }
}

void igAttrSet_ShareCompiledAttrs(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal) {
    igTDataList<Gap::Attrs::igAttr *> *defaults =
        (igTDataList<Gap::Attrs::igAttr *> *)((igAttrStackManager *)traversal->_attrStack)->_attrDefaults;
    int i;
    int count;
    if (graph->_defaultAttrMode == 0) {
        i = 0;
        while (i < graph->_attributes->_count) {
            if (defaults->find(graph->_attributes->_data[i]) != -1) {
                List_RemoveWordAt((igDataList *)graph->_attributes, i);
            } else {
                i++;
            }
        }
        return;
    }
    i = graph->_attributes->_count;
    if (graph->_defaultAttrMode == 1) {
        while (i != 0) {
            i--;
            if (defaults->find(graph->_attributes->_data[i]) == -1) {
                break;
            }
            List_RemoveWordAt((igDataList *)graph->_attributes, graph->_attributes->_count - 1);
        }
    }
    count = graph->_attributes->_count;
    for (i = 0; i < count; i++) {
        Gap::Attrs::igAttr *attr = graph->_attributes->_data[i];
        if (defaults->find(attr) != -1) {
            bool unique;
            appendValue((igTDataList<Gap::Attrs::igAttr **> *)graph->_defaultAttrSlots, &graph->_attributes->_data[i]);
            int shared = graph->_sharedAttrs->_count;
            unique = true;
            if (Gap::Attrs::igLightStateAttr::getClassMeta() != attr->getMeta()) {
                int j;
                for (j = 0; j < shared; j++) {
                    Gap::Attrs::igAttr *other = (Gap::Attrs::igAttr *)graph->_sharedAttrs->get(j);
                    if (other->isAlikeShallow(attr)) {
                        setValueAt(graph->_attributes, i, other);
                        appendAttr((igTDataList<Gap::Attrs::igAttr *> *)graph->_defaultAttrs, other);
                        unique = false;
                        break;
                    }
                }
            }
            if (unique) {
                Gap::Attrs::igAttr *copy = (Gap::Attrs::igAttr *)attr->cloneViaMetadata(0);
                setValueAt(graph->_attributes, i, copy);
                appendAttr((igTDataList<Gap::Attrs::igAttr *> *)graph->_defaultAttrs, copy);
                graph->_sharedAttrs->append(copy);
                copy->release();
            }
        }
    }
}

/* Records every place in the graph's attribute list that holds one of the traversal's model-view matrices,
 * with the matrix's index. */
void igCompiledGraph_RecordMatrixSlots(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal) {
    typedef igTDataList<Gap::Attrs::igAttr *> AttrList;
    int index;
    igTDataList<int> *indices;
    int n;
    int i;
    int j;
    Gap::Attrs::igAttr **slot;
    Gap::Attrs::igAttr *matrix;
    int index2;
    igTDataList<Gap::Attrs::igAttr **> *slots;
    n = ((AttrList *)traversal->_mvmList)->count();
    for (i = 0; i < n; i++) {
        matrix = ((AttrList *)traversal->_mvmList)->_data[i];
        j = graph->_attributes->find(matrix);
        while (j != -1) {
            indices = (igTDataList<int> *)graph->_matrixIndices;
            index = indices->_count;
            if (index < indices->_capacity) {
                indices->_count = indices->count() + 1;
            } else {
                ((Gap::Core::igDataList *)indices)->resizeAndSetCount(index + 1, 4);
            }
            indices->_data[index] = i;
            slot = graph->_attributes->_data + j;
            slots = (igTDataList<Gap::Attrs::igAttr **> *)graph->_matrixSlots;
            index2 = slots->_count;
            if (index2 < slots->_capacity) {
                slots->_count = slots->count() + 1;
            } else {
                ((Gap::Core::igDataList *)slots)->resizeAndSetCount(index2 + 1, 4);
            }
            slots->_data[index2] = slot;
            j = graph->_attributes->find(matrix, j + 1);
        }
    }
}

typedef igTDataList<void *> MatrixObjectPtrList;

static inline void setMatrixCount(Gap::Attrs::igBlendMatrixPaletteAttr *palette, unsigned int count) {
    if (palette->_capacity < count) {
        if (palette->_matrixCache != 0) {
            palette->free((void *)palette->_matrixCache);
        }
        if (palette->_matrixIndices != 0) {
            palette->free((void *)palette->_matrixIndices);
        }
        palette->_matrixIndices = (int)palette->malloc(count * 4);
        palette->_capacity = count;
    }
    palette->_currentMatrixCount = count;
}

/* Gives every blend-matrix list a palette of its own, its matrices replaced by their indices in the
 * traversal's matrix-object list, records the palettes, and puts the graph's copy of the matrix-optimization
 * state in place of the traversal's. */
int igCompiledGraph_BuildBlendPalettes(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal) {
    int count = graph->_attributes->_count;
    int i;
    for (i = 0; i < count; i++) {
        Gap::Attrs::igAttr *attr = graph->_attributes->_data[i];
        if (attr->isOfType(g_igVertexBlendMatrixListAttr_metaObject) != 0) {
            Gap::Sg::igBlendListRecord *record = Gap::Sg::igBlendListRecord::_instantiateFromPool(((Gap::Core::igObject *)traversal)->getMemoryPool());
            Gap::Attrs::igBlendMatrixPaletteAttr *palette;
            unsigned int n;
            int j;
            graph->_blendRecords->append(record);
            record->release();
            palette = Gap::Attrs::igBlendMatrixPaletteAttr::_instantiateFromPool(((Gap::Core::igObject *)traversal)->getMemoryPool());
            record->_attr = palette;
            palette->release();
            record->_fwdPtr = (Gap::Attrs::igAttr *)&graph->_attributes->_data[i];
            setValueAt(graph->_attributes, i, (Gap::Attrs::igAttr *)palette);
            igVertexBlendMatrixListAttr *blendList = (igVertexBlendMatrixListAttr *)attr;
            n = ((MatrixObjectPtrList *)blendList->_matrixList)->_count;
            setMatrixCount(palette, n);
            for (j = 0; j < (int)n; j++) {
                int index = ((MatrixObjectPtrList *)traversal->_moList)->find(((MatrixObjectPtrList *)blendList->_matrixList)->_data[j]);
                if (index == -1) {
                    index = 0;
                }
                ((int *)palette->_matrixIndices)[(unsigned int)j] = index;
            }
        } else if (attr->isOfType(Gap::Attrs::igBlendMatrixPaletteAttr::getClassMeta()) != 0) {
            Gap::Sg::igBlendListRecord *record = Gap::Sg::igBlendListRecord::_instantiateFromPool(((Gap::Core::igObject *)traversal)->getMemoryPool());
            graph->_blendRecords->append(record);
            record->release();
            record->_attr = (Gap::Attrs::igBlendMatrixPaletteAttr *)attr;
            record->_fwdPtr = (Gap::Attrs::igAttr *)&graph->_attributes->_data[i];
            setValueAt(graph->_attributes, i, attr);
        } else if (Gap::Attrs::igMatrixOptStateAttr::getClassMeta() == attr->getMeta()) {
            Gap::Attrs::igAttr *state = graph->_matrixOptimization;
            setValueAt(graph->_attributes, i, state);
        }
    }
    return 0;
}

/* Compiles the graph's children for the visual context: 0 on success, 1 without children, 3 when the subtree
 * holds a shader, 4 when nothing was compiled; the result is kept in _status. */
int igCompiledGraph_Compile(Gap::Sg::igCompiledGraph *self, Gap::Gfx::igVisualContext *vc) {
    Gap::Attrs::igDisplayListAttr *output;
    if (self->_attributes->_count > 0) {
        self->reset();
    }
    Gap::Sg::igCompileTraversal *traversal = (Gap::Sg::igCompileTraversal *)FUN_001a2ef0((int)((Gap::Core::igObject *)vc)->getMemoryPool());
    traversal->setVisualContext(vc);
    self->_matrixOptimization = (Gap::Attrs::igMatrixOptStateAttr *)traversal->_matrixOptimization->cloneViaMetadata(0);
    self->_matrixOptimization->release();
    igMatrix44f viewMatrix;
    igMatrix44f_SetIdentity(viewMatrix.m);
    Gap::Sg::igGroup *group = Gap::Sg::igGroup::_instantiateFromPool(traversal->getMemoryPool());
    int count = self->getChildCount();
    if (count == 0) {
        group->release();
        traversal->release();
        return self->_status = 1;
    }
    for (int i = 0; i < count; i++) {
        group->appendChild(self->getChild(i));
    }
    traversal->setViewMatrix(&viewMatrix);
    traversal->apply(group);
    output = (Gap::Attrs::igDisplayListAttr *)((igCommonTraversalDispatchView *)traversal)->getOutput();
    group->release();
    if (traversal->_containsShader) {
        traversal->release();
        return self->_status = 3;
    }
    igCompiledGraph_AppendDisplayList(self, output);
    if (self->_attributes->_count == 0) {
        traversal->release();
        return self->_status = 4;
    }
    int i;
    int n = traversal->_mvmList->_count;
    for (i = 0; i < n; i++) {
        self->_mvmList->append(traversal->_mvmList->get(i));
    }
    n = traversal->_xformInfoList->_count;
    for (i = 0; i < n; i++) {
        self->_xformInfoList->append(traversal->_xformInfoList->get(i));
    }
    self->_moCount = traversal->_moList->_count;
    if (g_compileKeepBound != 0 && traversal->_bound != 0 && self->_bound == 0) {
        Gap::Math::igAABox *box = Gap::Math::igAABox::_instantiateFromPool(traversal->getMemoryPool());
        box->_min = traversal->_bound->_min;
        box->_max = traversal->_bound->_max;
        self->_bound = box;
        box->release();
    }
    n = ((Gap::Core::igObjectList *)traversal->_environmentShader2List.p)->_count;
    for (i = 0; i < n; i++) {
        ((Gap::Core::igObjectList *)self->_environmentShader2List.p)->append(((Gap::Core::igObjectList *)traversal->_environmentShader2List.p)->get(i));
    }
    igAttrSet_ShareCompiledAttrs(self, (igCompileTraversal *)traversal);
    igCompiledGraph_RecordMatrixSlots(self, (igCompileTraversal *)traversal);
    int status = self->_status = igCompiledGraph_BuildBlendPalettes(self, (igCompileTraversal *)traversal);
    if (status != 0) {
        self->reset();
        self->_status = status;
        traversal->release();
        return status;
    }
    traversal->release();
    return 0;
}

static inline int hasFree(const igObjectPool *pool) {
    const int count = pool->_count;
    return pool->_freeIndex < count;
}
static inline igObject *nextPooled(igObjectPool *pool, void *create) {
    int index;
    if (!hasFree(pool)) {
        ((Gap::Sg::igObjectPool *)pool)->grow((Gap::Core::igObject *(*)(igMemoryPoolView *))create);
    }
    index = pool->_freeIndex;
    pool->_freeIndex = index + 1;
    return ((igObject **)pool->_data)[index];
}

static inline void multiplyInPlace(igMatrix44f &product, const igMatrix44f &a, const igMatrix44f &b) {
    float *p = product.m;
    const float *x = a.m;
    const float *y = b.m;
    MultiplyMatrices(p, x, y);
}

static inline igMatrix44f *matrixOf(const igMetaField *field, Gap::Core::igObject *object) { return (igMatrix44f *)((char *)object + field->_offset); }
static inline bool isCompiled(const Gap::Sg::igCompiledGraph *graph) { return graph->_attributes->_count > 0 ? true : false; }

static inline int isZero(int count) { return count == 0; }
static inline igObject *entryOf(AttrObjectStack *stack, int index) { return stack->_data[index]; }
static inline igObject *topOfStack(AttrObjectStack *stack) {
    int count = stack->_count;
    if (isZero(count)) {
        return 0;
    }
    return entryOf(stack, count - 1);
}
static inline igObject *topFor(const Gap::Sg::igAttrStackManager *manager, const igMetaObject *meta) {
    return topOfStack(((AttrObjectStackList *)manager->_attrStacks.p)->get(manager->getAttrHandle(meta)));
}
static inline igObject *currentOf(AttrObjectStack *stack) {
    if (stack->_cachedOverride >= 0) {
        return entryOf(stack, stack->_cachedOverride);
    }
    if (stack->_count != 0) {
        return entryOf(stack, stack->_count - 1);
    }
    return (igObject *)stack->_default;
}
static inline igMatrix44f *lastPalette(const Gap::Sg::igNonRefCountedTransformList *palettes) {
    return palettes->_count > 0 ? (igMatrix44f *)palettes->get(palettes->_count - 1) : 0;
}
/* The kit's sortedFind (alchemy-kit_202309 igCore/igTDataList.h), and the typed list's two forwards to it. */
static inline igLightAttr *const *lightArray(const Gap::Attrs::igNonRefCountedAttrList *list) { return (igLightAttr *const *)(void *)list->_data; }
static inline int sortedFindValue(const Gap::Attrs::igNonRefCountedAttrList *list, igLightAttr *const &value) {
    int left, right, middle;
    igLightAttr *curVal;
    left = middle = 0;
    right = (int)list->_count - 1;
    while (left < right) {
        middle = (left + right) >> 1;
        curVal = lightArray(list)[middle];
        if (curVal < value) {
            left = middle + 1;
        } else if (curVal > value) {
            right = middle - 1;
        } else {
            return middle;
        }
    }
    if (list->_count == 0) {
        return -1;
    }
    curVal = lightArray(list)[left];
    if ((value < curVal) || (value > curVal)) {
        return -1;
    }
    return left;
}
static inline int sortedFindObject(const Gap::Attrs::igNonRefCountedAttrList *list, const igLightAttr *object) {
    return sortedFindValue(list, (igLightAttr *const &)object);
}
static inline int sortedFindLight(const Gap::Attrs::igNonRefCountedAttrList *list, const igLightAttr *light) {
    return sortedFindObject(list, (igLightAttr *const &)light);
}
/* The kit's igAttrStackManager::getLightAttrHandle. */
static inline int getLightAttrHandle(const Gap::Sg::igAttrStackManager *manager, Gap::Attrs::igLightStateAttr *lightState) {
    igLightAttr *light = (igLightAttr *)lightState->_light.p;
    const int place = sortedFindLight(manager->_lightAttrAddrs, light);
    const int offset = manager->_lightAttrStackAddrs->get(place);
    return manager->getAttrHandle(lightState, offset);
}
static inline void setBlendMatrixCount(Gap::Attrs::igBlendMatricesAttr *attr, unsigned int count) {
    if (attr->_matrixCacheCapacity < count) {
        if (attr->_matrixCache != 0) {
            attr->free((void *)attr->_matrixCache);
        }
        attr->_matrixCache = (int)attr->mallocAligned(count << 6, 16);
        attr->_matrixCacheCapacity = count;
    }
    attr->_currentMatrixCount = count;
}

/* Brings a compiled graph up to date with the traversal: compiles it when it has not been, stores the current
 * attributes in the slots that share them, and gives the graph fresh model-view and blend matrices, from the bone
 * palette when one is pushed and from the graph's own transforms otherwise. Returns the graph's status, 0 when it
 * can be drawn compiled.
 * Byte-only order: the function-level locals are declared in the order their stack slots and saved registers take. */
int igCompiledGraph_Update(Gap::Sg::igCompiledGraph *graph, Gap::Sg::igCompileTraversal *traversal) {
    int mvmCount;
    Gap::Sg::igCompiledTransform *info;
    igMatrix44f *base;
    Gap::Attrs::igModelViewMatrixAttr *local;
    long long time;
    int indexCount;
    igMatrix44f *bones;
    int i;
    int slot;
    Gap::Core::igNonRefCountedObjectList *objects;

    if (graph->getStatus() != 0) {
        return graph->_status;
    }
    if (!isCompiled(graph)) {
        int status = igCompiledGraph_Compile(graph, traversal->_vc);
        if (status != 0) {
            return status;
        }
    }
    base = &((Gap::Attrs::igModelViewMatrixAttr *)topFor(traversal->_attrStack, Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m;
    time = traversal->getTimeAsLong();
    graph->_currentMvms->_count = 0;
    int slotCount = graph->_defaultAttrSlots->_count;
    for (i = 0; i < slotCount; i++) {
        Gap::Attrs::igAttr *attr = graph->_defaultAttrs->get(i);
        if (Gap::Attrs::igLightStateAttr::getClassMeta() == ((Gap::Core::igObject *)attr)->getMeta()) {
            continue;
        }
        Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
        int handle;
        if (Gap::Attrs::igLightStateAttr::getClassMeta() == ((Gap::Core::igObject *)attr)->getMeta()) {
            handle = getLightAttrHandle(manager, (Gap::Attrs::igLightStateAttr *)attr);
        } else {
            handle = manager->getAttrHandle(attr);
        }
        AttrObjectStack *stack = ((AttrObjectStackList *)traversal->_attrStack->_attrStacks.p)->get(handle);
        Gap::Attrs::igAttr **slot = graph->_defaultAttrSlots->get(i);
        *slot = (Gap::Attrs::igAttr *)currentOf(stack);
    }
    int shaderCount = graph->_environmentShader2List->_count;
    for (int i = 0; i < shaderCount; i++) {
        ((igTDataList<Gap::Sg::igEnvironmentMapShader2 *> *)graph->_environmentShader2List.p)->_data[i]->update(traversal);
    }
    bones = lastPalette(traversal->_boneMatrixPaletteList);
    indexCount = graph->_matrixIndices->_count;
    mvmCount = graph->_mvmList->_count;
    slot = 0;
    if (bones == 0) {
        objects = (Gap::Core::igNonRefCountedObjectList *)traversal->_matrixObjectList.p;
        objects->_count = 0;
        igObjectPool *objectPool = (igObjectPool *)traversal->_matrixObjectPool.p;
        int objectCount = graph->_moCount;
        for (i = 0; i < objectCount; i++) {
            Gap::Core::igObject *object = (Gap::Core::igObject *)nextPooled(objectPool, (void *)Gap::Utils::igMatrixObject::_instantiateFromPool);
            objects->append(object);
        }
        Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)nextPooled((igObjectPool *)traversal->_matrixPool.p, (void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
        graph->_currentMvms->append(mvm);
        igMatrix44f_Copy(mvm->_m.m, base->m);
        while (slot < indexCount && graph->_matrixIndices->get(slot) == 0) {
            *graph->_matrixSlots->get(slot++) = mvm;
        }
        for (i = 1; i < mvmCount; i++) {
            local = ((igTDataList<Gap::Attrs::igModelViewMatrixAttr *> *)graph->_mvmList.p)->get(i);
            info = ((igTDataList<Gap::Sg::igCompiledTransform *> *)graph->_xformInfoList.p)->_data[i];
            Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)nextPooled((igObjectPool *)traversal->_matrixPool.p, (void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
            graph->_currentMvms->append(mvm);
            Gap::Sg::igTransformSource *source = info->_source;
            if (source != 0) {
                source->getMatrix(local->_m, time);
            }
            if (info->_parentIdx >= 0) {
                multiplyInPlace(mvm->_m, local->_m, ((Gap::Attrs::igModelViewMatrixAttr **)graph->_currentMvms->_data)[info->_parentIdx]->_m);
            } else {
                igMatrix44f_Copy(mvm->_m.m, local->_m.m);
            }
            while (slot < indexCount && graph->_matrixIndices->get(slot) == i) {
                *graph->_matrixSlots->get(slot++) = mvm;
            }
            if (info->_invJoint != 0) {
                multiplyInPlace(*matrixOf(g_igMatrixObject_mMetaField, objects->get(info->_moIdx)), *info->_invJoint, mvm->_m);
            }
        }
        int count = graph->_blendRecords->_count;
        for (i = 0; i < count; i++) {
            Gap::Sg::igBlendListRecord *record = ((igTDataList<Gap::Sg::igBlendListRecord *> *)graph->_blendRecords)->_data[i];
            Gap::Attrs::igBlendMatrixPaletteAttr *palette = record->_attr.p;
            Gap::Attrs::igBlendMatricesAttr *blend = (Gap::Attrs::igBlendMatricesAttr *)nextPooled((igObjectPool *)traversal->_blendMatricesAttrPool.p, (void *)Gap::Attrs::igBlendMatricesAttr::_instantiateFromPool);
            setBlendMatrixCount(blend, palette->_currentMatrixCount);
            unsigned int j;
            int *index = (int *)palette->_matrixIndices;
            igMatrix44f *out = (igMatrix44f *)blend->_matrixCache;
            for (j = 0; j < palette->_currentMatrixCount; j++) {
                igMatrix44f_Copy(out->m, matrixOf(g_igMatrixObject_mMetaField, objects->get(*index++))->m);
                out++;
            }
            *(Gap::Attrs::igAttr **)record->_fwdPtr = blend;
        }
        return 0;
    }
    for (i = 0; i < mvmCount; i++) {
        info = ((igTDataList<Gap::Sg::igCompiledTransform *> *)graph->_xformInfoList.p)->_data[i];
        Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)nextPooled((igObjectPool *)traversal->_matrixPool.p, (void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
        graph->_currentMvms->append(mvm);
        if (info->_boneIndex <= 0) {
            igMatrix44f_Copy(mvm->_m.m, bones->m);
        } else {
            igMatrix44f_Multiply(mvm->_m.m, bones[info->_boneIndex].m, bones->m);
        }
        while (slot < indexCount && graph->_matrixIndices->get(slot) == i) {
            *graph->_matrixSlots->get(slot++) = mvm;
        }
    }
    int count = graph->_blendRecords->_count;
    igMatrix44f *blends = lastPalette(traversal->_blendMatrixPaletteList);
    for (i = 0; i < count; i++) {
        Gap::Sg::igBlendListRecord *record = ((igTDataList<Gap::Sg::igBlendListRecord *> *)graph->_blendRecords)->_data[i];
        Gap::Attrs::igBlendMatrixPaletteAttr *palette = record->_attr.p;
        Gap::Attrs::igBlendMatricesAttr *blend = (Gap::Attrs::igBlendMatricesAttr *)nextPooled((igObjectPool *)traversal->_blendMatricesAttrPool.p, (void *)Gap::Attrs::igBlendMatricesAttr::_instantiateFromPool);
        setBlendMatrixCount(blend, palette->_currentMatrixCount);
        unsigned int j;
        int *index = (int *)palette->_matrixIndices;
        igMatrix44f *out = (igMatrix44f *)blend->_matrixCache;
        for (j = 0; j < palette->_currentMatrixCount; j++) {
            igMatrix44f_Copy(out->m, blends[*index++].m);
            out++;
        }
        *(Gap::Attrs::igAttr **)record->_fwdPtr = blend;
    }
    return 0;
}
