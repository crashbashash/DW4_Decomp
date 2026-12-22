namespace Gap {
namespace Sg {

/* Name lookup: the info's own name resolves to its scene graph; any other name falls through to
 * igObject_GetFieldValueByName, which finds the reflected field of that name
 * (igMetaObject_FindFieldByName) and returns its value in this object. */
void *igSceneInfo::resolve(const char *key)
{
    if (strcmp(key, (const char *)_name.p) == 0) {
        return _sceneGraph;
    }
    return (void *)igObject_GetFieldValueByName((void **)this, (int)key);
}
}
}

void FUN_001d6410(TraversedNode *collector, TraversedNode *node, void *path) {
    unsigned count;
    unsigned i;
    int child;
    NodeList *children;
    if (node != 0) {
        if (((Gap::Core::igObject *)node)->isOfType(Gap::Sg::igGroup::getClassMeta()) != 0) {
            children = node->children;
            count = 0;
            if (children != 0) {
                count = children->count;
            }
            for (i = 0; i < count; i++) {
                child = node->children->data[i];
                ((Gap::Sg::igGraphPath *)path)->pushNode(i);
                FUN_001d6410(collector, (TraversedNode *)child, path);
                ((Gap::Sg::igGraphPath *)path)->popNode();
            }
        }
        if (((Gap::Core::igObject *)node)->isOfType(Gap::Sg::igCamera::getClassMeta()) != 0) {
            igSmartPointer<PathEntry> entry(((PathEntry *)Gap::Sg::igGraphPath::_instantiateFromPool(((Gap::Core::igObject *)collector)->getMemoryPool())));
            ((Gap::Sg::igGraphPath *)entry.p)->configure((Gap::Sg::igGraphPath *)path);
            ((Gap::Core::igObjectList *)collector->children)->append((Gap::Core::igObject *)entry.p);
        }
    }
}

igSmartPointer<igObject> *igSmartPointer_igGraphPath_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Sg {

void igSceneInfo::updateCameraList() {
    O_1d65e0 *self = (O_1d65e0 *)this;
    ::igObject *created = ((::igObject *)Gap::Sg::igGraphPathList::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool()));
    Gap::Core::igObject::ref((Gap::Core::igObject *)created);
    ::igObject *previous = self->f28;
    Gap::Core::igObject::release((Gap::Core::igObject *)previous);
    self->f28 = created;
    ::igObject *held = self->f28;
    held->release();
    igSmartPointer< ::igObject> second(((::igObject *)Gap::Sg::igGraphPath::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool())));
    ((Gap::Sg::igGraphPath *)(second.get()))->configure((Gap::Sg::igNode *)self->f20);
    FUN_001d6410((TraversedNode *)self, (TraversedNode *)self->f20, (void *)(second.get()));
}

void igSceneInfo::updateAnimationTime() {
    ChildOwner *self = (ChildOwner *)this;
    igSmartPointer<ChildObject> created((ChildObject *)Gap::Core::igDirectory::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool()));
    ((Gap::Core::igDirectory *)((int)(created.get())))->addObject((Gap::Core::igObject *)(::igObject *)self->f20, 0, 0);
    ((igSceneInfo *)self)->updateAnimationTime((igDirectory *)(created.get()));
}

void igSceneInfo::updateAnimationTime(igDirectory *dir) {
    // byte-only: the receiver and the directory are named locals (the register allocation follows their use order)
    OO_1d6790 *self = (OO_1d6790 *)this;
    AA *arg1 = (AA *)dir;
    long long temp_v1;
    unsigned int temp_s3;
    unsigned int var_s2;
    long long temp_s1;
    long long var_s0;
    void *temp_s6;
    EE_1d6790 *temp_v0;

    self->f32 = 0;
    self->f40 = 0;
    temp_s3 = arg1->n;
    var_s2 = 0;
    while (var_s2 < temp_s3) {
        temp_v0 = (EE_1d6790 *)((Gap::Core::igDirectory *)arg1)->get(var_s2);
        if (0 != ((Gap::Core::igObject *)temp_v0)->isOfType(Gap::Core::igObjectDirEntry::getClassMeta())) {
            temp_s6 = temp_v0->f24;
            if (((Gap::Core::igObject *)temp_s6)->isOfType(Gap::Sg::igTransformSource::getClassMeta()) != 0) {
                temp_s1 = ((DW4VC_124_0_1d6790 *)(temp_s6))->vX();
                var_s0 = ((DW4VC_128_0 *)(temp_s6))->vX();
                if (((Gap::Core::igObject *)temp_s6)->isOfType(Gap::Sg::igTransformSequence1_5::getClassMeta()) != 0) {
                    temp_v1 = temp_s1 + ((DW4VC_260_0 *)(temp_s6))->vX();
                    if (var_s0 < temp_v1) {
                        var_s0 = temp_v1;
                    }
                }
                if (temp_s1 < self->f32) {
                    self->f32 = temp_s1;
                }
                if (self->f40 < var_s0) {
                    self->f40 = var_s0;
                }
            }
        }
        var_s2++;
    }
}
}
}

int FUN_001d6900(Primitive **out) {
    float v[18];
    igSmartPointer<Primitive> quad((Primitive *)igGeometryAttr_Create((int)Memory_GetCurrentAllocator()));
    VertexFormat format;
    int i;
    format.flags = 0;
    format.flags = 1 | format.flags;
    quad->configure(&format, 6, 0, 0);
    quad->setPrimitives(3, 2, 0);
    v[2] = 0.0f;
    v[0] = -1.0f;
    i = 0;
    v[1] = -1.0f;
    v[3] = 1.0f;
    v[4] = -1.0f;
    v[5] = 0.0f;
    v[6] = -1.0f;
    v[7] = 1.0f;
    v[8] = 0.0f;
    v[9] = 1.0f;
    v[10] = 1.0f;
    v[11] = 0.0f;
    v[12] = -1.0f;
    v[16] = -1.0f;
    v[13] = 1.0f;
    v[14] = 0.0f;
    v[15] = 1.0f;
    v[17] = 0.0f;
    do {
        quad->vertices->setPosition(i, &v[i * 3]);
        i += 1;
    } while (i < 6);
    *out = quad.p;
    Primitive *retained = *out;
    if (retained != 0) {
        retained->_refCount = retained->_refCount + 1;
    }
    return 0;
}

void FUN_001d6a70(void) {
  Ref_1d6a70 *scratch;
  igVec3f eye, origin, up;
  Vec4 white;
  Vec4 forward;
  Lens *lens, *tint;
  DAT_005628f0[0]->mode = 2;
  DAT_005628f0[0]->flag24 = 1;
  DAT_005628f0[0]->w20 = -1;
  DAT_005628f0[0]->w36 = 1;
  DAT_00562908[0]->select(0);
  DAT_00562908[0]->set(1);
  DAT_00562918[0]->select(1);
  DAT_00562918[0]->set(1);
  DAT_00562920[0]->select(2);
  DAT_00562920[0]->set(1);
  DAT_00562928[0]->select(3);
  DAT_00562928[0]->set(1);
  DAT_00562930[0]->select(4);
  DAT_00562930[0]->set(1);
  DAT_00562910[0]->select(0);
  DAT_00562910[0]->set(0);
  DAT_005628f8[0]->set(0);
  lens = DAT_00562900[0];
  lens->w48 = (long long)0x3ff00000 << 32;
  lens->w64 = 0x3f800000;
  DAT_00562900[0]->mode = 2;
  white.x = 1.0f; white.y = 1.0f; white.z = 1.0f; white.w = 1.0f;
  tint = DAT_00562940[0];
  tint->color = white;
  tint->w60 = igVec4f_PackColor((float *)&white, 1);
  DAT_00562940[0]->mode = 3;
  DAT_00562948[0]->set(5);
  DAT_00562948[0]->select(0);
  DAT_00562950[0]->set(1);
  DAT_00562950[0]->select(0);
  DAT_00562958[0]->set(1);
  DAT_00562958[0]->select(1);
  DAT_00562960[0]->set(1);
  DAT_00562960[0]->select(2);
  DAT_00562968[0]->set(1);
  DAT_00562968[0]->select(0);
  DAT_00562970[0]->set(1);
  DAT_00562970[0]->select(1);
  DAT_00562978[0]->set(1);
  DAT_00562978[0]->select(2);
  DAT_00562980[0]->set(0, 0, 0, 0);
  DAT_00562988[0]->set(0, 0, 0, 1);
  DAT_00562990[0]->set(1, 1, 1, 0);
  DAT_00562998[0]->set(0);
  DAT_005629e8[0]->set(1);
  DAT_005629f0[0]->set(4);
  DAT_005629f0[0]->set2(5);
  DAT_00562938[0]->mode = 2;
  DAT_00562938[0]->select(0);
  FUN_001d6900((Primitive * *)&scratch);
  {
    SceneList *list = DAT_005629a0[0]->items;
    int n = list->count;
    int m;
    int i;
    for (i = 0; i < n; i++) {
      Ref_1d6a70 *o = (Ref_1d6a70 *)list->data[i];
      if (o != 0) {
        o->refs = o->refs - 1;
        if (((unsigned long long)((long long)o->refs << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)o);
      }
    }
    m = list->count;
    for (i = 0; i < m; i++) list->data[i] = 0;
    list->count = 0;
  }
  ((Gap::Core::igObjectList *)DAT_005629a0[0]->items)->append((Gap::Core::igObject *)scratch);
  FUN_00191860((char *)DAT_005629a8[0] + 12, -1.0f, 1.0f, -1.0f, 1.0f, -5.0f, 5.0f);
  up.vec[0] = 0.0f; up.vec[1] = 1.0f; up.vec[2] = 0.0f;
  origin.vec[0] = 0.0f; origin.vec[1] = 0.0f; origin.vec[2] = 0.0f;
  eye.vec[0] = 0.0f; eye.vec[1] = 0.0f; eye.vec[2] = 5.0f;
  igMatrix44f_MakeLookAt((float *)((char *)DAT_005629b0[0] + 12), (const float *)&eye, (const float *)&origin, (const float *)&up);
  {
    Ref_1d6a70 *o = scratch;
    if (o != 0) {
      o->refs = o->refs - 1;
      if (((unsigned long long)((long long)o->refs << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)o);
    }
  }
  DAT_005629c0[0]->set(0);
  DAT_005629b8[0]->set(0);
  forward.x = 0.0f; forward.y = 0.0f; forward.z = 0.0f; forward.w = 1.0f;
  DAT_005629c8[0]->set(&forward);
  DAT_005629e0[0]->set(1);
  DAT_005629d8[0]->set3(2);
  DAT_005629d8[0]->set(0);
  DAT_005629d0[0]->set(1);
  DAT_005629d0[0]->set2(1);
}

void FUN_001d7120(ProjectiveShadowView *s) {
    bool missing = !(s->format != 0);
    if (missing != false) { s->format = 0; }
    s->f184->s23(1);
    ShadowRef_1d7120 none(0);
    s->f184->s31((int)none.p);
    s->f156->s23(0);
    s->f156->s31((int)s->texture);
    s->f160->s23(1);
    s->f160->s31((int)s->texture);
    s->f164->s23(2);
    s->f164->s31((int)s->texture);
    s->texState->mode = 3;
    { ShadowRefObj *v = s->image; s->texState->set_source(v); }
    { ShadowRefObj *v = s->texture; s->texState->set_target(v); }
    s->texState->f28 = 0;
    s->texState->f32 = 0;
    s->texState->f36 = 0;
    s->texState->f40 = 0;
    s->texState->set_image(((ShadowRefObj *)DAT_005628f0[0]));
    s->texState->width = s->width;
    s->texState->height = s->height;
    s->image->s26(s->width);
    s->image->s27(s->height);
    s->image->s28(DAT_004e4820[s->format]);
    s->texture->s30(0);
    s->texture->s31(0);
    s->texture->s32(0);
    s->texture->s33(0);
    ((Gap::Attrs::igTextureAttr *)s->texture)->setImage((Gap::Gfx::igImage *)s->image, 0);
    ((ShadowTexState *)s->texture)->width = 3;
    if (igVisualContext_FindFirst() != 0) {
        ShadowStateObj *t = s->texture;
        t->s22((int)igVisualContext_FindFirst());
    }
    s->target->f24 = 1;
    s->target->f20 = -1;
    s->target->f36 = 2;
    s->target->f12 = 1;
    s->target->f16 = 0;
    { ShadowRefObj *v = s->texture; s->target->set_texture(v); }
    { int h = s->height; s->target->setSize(s->width, h); }
    s->target->f60 = 0;
    s->target->f56 = 16;
    s->target->f48 = 24;
    s->target->f52 = 8;
    { ShadowRefObj *v = s->target; s->holder->set_target(v); }
    s->f228->s30(1, 1, s->width - 2, s->height - 2, 0.0f, 1.0f);
    s->f176->s30(0, 0, s->width, s->height, 0.0f, 1.0f);
    ((ShadowFlagObj *)s->f100)->enabled = 1;
    ((ShadowFlagObj *)s->f104)->enabled = 1;
    s->f100->s23(0);
    s->f104->s23(0);
    FUN_001d7b10(s, s->f112);
}

void FUN_001d7630(void *arg0, float *arg1) {
    T_1d7630 *t = (T_1d7630 *)arg0;
    float m1[16];
    float m2[16];
    float m3[16];
    float m4[16];
    float v1[3];
    float v2[3];
    float v3[3];
    float *s2, *s0, *s4;
    float f20;
    Src_1d7630 *a = t->f192;
    if (a != 0) {
        t->p[0] = a->f116;
        t->p[1] = a->f120;
        t->p[2] = a->f124;
        Src_1d7630 *b = t->f192;
        t->q[0] = b->f128;
        t->q[1] = b->f132;
        t->q[2] = b->f136;
        t->f60 = t->f192->f96;
    }
    v1[0] = t->p[0] + t->q[0];
    v1[1] = t->p[1] + t->q[1];
    v1[2] = t->p[2] + t->q[2];
    igMatrix44f_MakeLookAt(m1, t->p, v1, t->f72);
    if (t->f208 != 0) {
        FUN_00191860((void *)m2, t->f224, t->f220, t->f216, t->f212, t->f64, t->f68);
    } else {
        float f12 = 0.0174532924f * (2.0f * t->f60);
        igMatrix44f_MakePerspective((float *)m2, f12, f12, 1.0f, t->f64, t->f68);
    }
    t->f92->vX(m1);
    t->f96->vX(m2);
    s2 = (float *)(t->f100 + g_igTextureMatrixAttr_mField[0]->_offset);
    igMatrix44f_Copy(s2, arg1);
    igMatrix44f_Multiply(s2, s2, m1);
    igMatrix44f_Multiply(s2, s2, m2);
    igMatrix44f_SetIdentity(m3);
    v2[0] = 0.5f; v2[2] = 0.0f; v2[1] = -0.5f;
    FUN_00190c60(m3, v2);
    v3[0] = 0.5f; v3[1] = 0.5f; v3[2] = 0.0f;
    igMatrix44f_SetTranslation(m3, v3);
    igMatrix44f_Multiply(s2, s2, m3);
    s0 = (float *)(t->f196 + DAT_0055ee30[0]->f8);
    s4 = (float *)(t->f200 + DAT_0055ee30[0]->f8);
    igMatrix44f_Copy(s4, arg1);
    igMatrix44f_Multiply(s4, s4, m1);
    f20 = t->f68 - t->f64;
    igMatrix44f_Copy(m4, DAT_004e0f30);
    m4[11] = 128.0f / f20;
    m4[15] = 128.0f + (128.0f * (t->f108 + t->f64)) / f20;
    igMatrix44f_Multiply(s4, s4, m4);
    m4[11] = -128.0f / f20;
    m4[15] = (128.0f * -t->f64) / f20;
    igMatrix44f_Copy(s0, m4);
}

void FUN_001d7910(void) {
    void *metas[7];
    ShaderTraversalPairs pairs;
    int i;
    int count;
    int child;
    ShaderTraversalPair *p;
    int n;
    int j;
    void **m;
    ((Gap::Core::igObject *)DAT_005628e0[0])->copy((Gap::Core::igObject *)Gap::Sg::igCommonTraversal::_getTraversalFunctions(), 1);
    ((Gap::Core::igObject *)DAT_005628e8[0])->copy((Gap::Core::igObject *)Gap::Sg::igCommonTraversal::_getTraversalFunctions(), 1);
    clearBytes((char *)metas, 28);
    metas[0] = ((void *)Gap::Sg::igLightStateSet::getClassMeta());
    metas[1] = ((void *)Gap::Sg::igEnvironmentMapShader2::getClassMeta());
    metas[2] = ((void *)g_igMultiTextureShader_metaObject[0]);
    metas[3] = ((void *)g_igCartoonShader_metaObject[0]);
    metas[4] = ((void *)g_igBumpMapShader_metaObject[0]);
    metas[5] = ((void *)g_igShader_metaObject[0]);
    metas[6] = ((void *)g_igShader2_metaObject);
    for (i = 0; i < 7; i++) {
        m = &metas[i];
        count = igMetaObject_CountTree((igMetaObject *)*m);
        for (child = 0; child < count; child++) {
            Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)DAT_005628e0[0], (igMetaObject *)(igMetaObject_GetTreeNode((igMetaObject *)*m, child)), (igTraversalFunction *)igTraversal_TraverseChildren);
        }
    }
    pairs = DAT_0048dac0;
    pairs._pairs[0]._meta = ((void *)g_igMultiTextureShader_metaObject[0]);
    pairs._pairs[1]._meta = ((void *)g_igCartoonShader_metaObject[0]);
    pairs._pairs[2]._meta = ((void *)g_igBumpMapShader_metaObject[0]);
    pairs._pairs[3]._meta = ((void *)Gap::Sg::igEnvironmentMapShader2::getClassMeta());
    for (i = 0; i < 4; i++) {
        p = &pairs._pairs[i];
        n = igMetaObject_CountTree((igMetaObject *)p->_meta);
        for (j = 0; j < n; j++) {
            Gap::Sg::igTraversal::_setFunction((Gap::Sg::igTraversalFunctionList *)DAT_005628e8[0], (igMetaObject *)(igMetaObject_GetTreeNode((igMetaObject *)p->_meta, j)), (igTraversalFunction *)p->_function);
        }
    }
}

void FUN_001d7b10(void *arg0, void *arg1) {
    float v[4];
    float *s = (float *)arg1;
    float *d = (float *)arg0;
    d[28] = s[0];
    d[29] = s[1];
    d[30] = s[2];
    d[31] = s[3];
    v[3] = s[3];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    ((DW4VCSR_128_0 *)(*(void **)((char *)arg0 + 204)))->vX(v);
}

void FUN_001d7b70(S0_1d7b70 *arg0, S1_1d7b70 *arg1) {
    int var_s5;
    int var_s6;
    int temp_s5;
    int var_s3;
    int var_s5_2;
    L_1d7b70 *temp_v0_2;
    int var_s2;
    int temp_s2;
    igTDataList<igTraversalFunctionPtr> *temp_s4;
    int temp_s3;
    int temp_s2_2;
    int temp_s5_2;
    igTDataList<igTraversalFunctionPtr> *temp_s2_3;
    L_1d7b70 *temp_v0;

    if (arg0->b32 == 0) {
        FUN_001d6a70();
        FUN_001d7120((ProjectiveShadowView *)arg0);
        FUN_001d7910();
        arg0->b32 = 1;
    }
    FUN_001d7630((void *)arg0, (float *)((char *)arg1 + 164));
    temp_s4 = (igTDataList<igTraversalFunctionPtr> *)Gap::Sg::igCommonTraversal::_getTraversalFunctions();
    Gap::Sg::igCommonTraversal::_setTraversalFunctions((Gap::Sg::igTraversalFunctionList *)DAT_005628e0[0]);
    if (arg0->b140 != 0) {
        temp_s2 = arg1->f52;
        FUN_001dc500((A_1dc500 *)arg1->f68, 0, 1);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)arg0->f148);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)arg0->f176);
        FUN_001d9ac0((struct A_1d9ac0 *)arg1->f68, ((int *)DAT_00562940)[0], temp_s2);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)arg0->f176);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629d0)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005628f8)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562910)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562948)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)arg0->f196);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562998)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushAttr((Gap::Attrs::igAttr *)arg0->f92);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushAttr((Gap::Attrs::igAttr *)arg0->f96);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->pushAttr((Gap::Attrs::igAttr *)arg0->f228);
        temp_s5 = arg0->f84->n;
        for (var_s3 = 0; var_s3 < temp_s5; var_s3++) {
            ((Gap::Sg::igTraversal *)arg1)->dispatch((Gap::Core::igObject *)arg0->f84->arr[var_s3]);
        }
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popAttr((Gap::Attrs::igAttr *)arg0->f228);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popAttr((Gap::Attrs::igAttr *)arg0->f96);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popAttr((Gap::Attrs::igAttr *)arg0->f92);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562998)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)arg0->f196);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562948)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562910)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005628f8)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629d0)[0]);
        ((Gap::Sg::igAttrStackManager *)temp_s2)->popOverride((Gap::Attrs::igAttr *)arg0->f148);
        ((Gap::Sg::igSorter *)arg1->f68)->endCompoundRenderPackage();
    }
    Gap::Sg::igCommonTraversal::_setTraversalFunctions((Gap::Sg::igTraversalFunctionList *)DAT_005628e8[0]);
    temp_s3 = arg1->f52;
    FUN_001dc500((A_1dc500 *)arg1->f68, 0, 0);
    temp_v0 = arg0->f28;
    var_s5 = 0;
    if (temp_v0 != 0) {
        var_s5 = temp_v0->n;
    }
    for (var_s2 = 0; var_s2 < var_s5; var_s2++) {
        ((Gap::Sg::igTraversal *)arg1)->dispatch((Gap::Core::igObject *)arg0->f28->arr[var_s2]);
    }
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562998)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629c0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005628f8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562988)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629c8)[0]);
    temp_s2_2 = arg1->f52;
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629a8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562910)[0]);
    ((Gap::Sg::igSorter *)arg1->f68)->addGeometry((Gap::Sg::igGeometry *)((igGeometry **)DAT_005629a0)[0], (Gap::Sg::igAttrStackManager *)temp_s2_2);
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562910)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s2_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629a8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629c8)[0]);
    temp_s2_3 = (igTDataList<igTraversalFunctionPtr> *)Gap::Sg::igCommonTraversal::_getTraversalFunctions();
    Gap::Sg::igCommonTraversal::_setTraversalFunctions((Gap::Sg::igTraversalFunctionList *)DAT_005628e0[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562908)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562938)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)arg0->f156);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562948)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)arg0->f100);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562968)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)arg0->f200);
    temp_v0_2 = arg0->f28;
    var_s6 = 0;
    if (temp_v0_2 != 0) {
        var_s6 = temp_v0_2->n;
    }
    for (var_s5_2 = 0; var_s5_2 < var_s6; var_s5_2++) {
        ((Gap::Sg::igTraversal *)arg1)->dispatch((Gap::Core::igObject *)arg0->f28->arr[var_s5_2]);
    }
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)arg0->f200);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562968)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)arg0->f100);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562948)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)arg0->f156);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562938)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562908)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562988)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562990)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629e0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629d8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)arg0->f204);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629e8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629f0)[0]);
    temp_s5_2 = arg1->f52;
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629a8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->pushOverride((Gap::Attrs::igAttr *)((int *)DAT_00562910)[0]);
    ((Gap::Sg::igSorter *)arg1->f68)->addGeometry((Gap::Sg::igGeometry *)((igGeometry **)DAT_005629a0)[0], (Gap::Sg::igAttrStackManager *)temp_s5_2);
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562910)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629b0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s5_2)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629a8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629f0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629e8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)arg0->f204);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629d8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629e0)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562990)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005628f8)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_00562998)[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s3)->popOverride((Gap::Attrs::igAttr *)((int *)DAT_005629c0)[0]);
    Gap::Sg::igCommonTraversal::_setTraversalFunctions((Gap::Sg::igTraversalFunctionList *)temp_s2_3);
    ((Gap::Sg::igSorter *)arg1->f68)->endCompoundRenderPackage();
    Gap::Sg::igCommonTraversal::_setTraversalFunctions((Gap::Sg::igTraversalFunctionList *)temp_s4);
}

char g_disableBumpDotProduct;

int getSgMaxLightStateCount(void) {
    int temp_s0;

    if (DAT_0048dae0[0] == -1) {
        temp_s0 = *(int *)((char *)g_objectSystem + 56);
        ((Gap::Core::igRegistry *)temp_s0)->getValue(7, "maxLightStateCount", *(int *)&DAT_0048dae0[0], 0x100, 1);
        ((Gap::Core::igRegistry *)temp_s0)->getValue(7, "disableBumpDotProduct", *(unsigned char *)&g_disableBumpDotProduct, 0, 1);
    }
    return DAT_0048dae0[0];
}

int FUN_001d8270(int arg0) {
    if ((igMetaObject *)arg0 == Gap::Attrs::igLightAttr::getClassMeta()) {
        return 1;
    }
    if (arg0 == ((int)Gap::Attrs::igLightStateAttr::getClassMeta())) {
        return getSgMaxLightStateCount();
    }
    return 0;
}

int FUN_001d82c0(void *arg0, int arg1, int arg2) {
    return *(int *)(*(int *)((char *)((*(int *)(*(int *)((char *)(*(int *)((char *)(arg0) + 32)) + 16) + (arg1 * 4)))) + 16) + (arg2 * 4));
}

int FUN_001d82f0(void *arg0, int arg1) {
    return *(int *)((char *)(*(int *)((char *)(arg0) + 44)) + 16) + (arg1 << 6);
}

int FUN_001d8310(void *arg0, int arg1) {
    return *(int *)(*(int *)((char *)(*(int *)((char *)(arg0) + 48)) + 16) + (arg1 * 4));
}

int FUN_001d8330(void *arg0, unsigned int arg1) {
    return ((1 << (arg1 & 0x1F)) & *(int *)(*(int *)((char *)(*(int *)((char *)(arg0) + 52)) + 16) + ((arg1 >> 5) * 4))) != 0;
}

