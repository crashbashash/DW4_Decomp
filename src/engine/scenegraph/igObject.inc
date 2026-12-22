/* Bounds of the geometry's vertex positions, grown about their centre by g_unitScale. */
void FUN_001b1fa0(igGeometryAttr *geometry, igVec3f *min, igVec3f *max) {
    igVertexArrayLock lock;
    igVec3f *v;
    min->vec[0] = min->vec[1] = min->vec[2] = 1.00000002e+20f;
    max->vec[0] = max->vec[1] = max->vec[2] = -1.00000002e+20f;
    igVertexArrayLock_Init(&lock);
    lock.component = 0;
    lock.firstVertex = 0;
    lock.componentIndex = geometry->_offset;
    lock.count = 0;
    ((igVertexArrayView *)geometry->_vertexArray)->lock(&lock, 0);
    for (unsigned int i = 0; i < lock.count; i++) {
        v = (igVec3f *)(lock.getData() + i * lock.getStride());
        if (!(min->vec[0] <= v->vec[0])) min->vec[0] = v->vec[0];
        if (!(min->vec[1] <= v->vec[1])) min->vec[1] = v->vec[1];
        if (!(min->vec[2] <= v->vec[2])) min->vec[2] = v->vec[2];
        v = (igVec3f *)(lock.getData() + i * lock.getStride());
        if (max->vec[0] < v->vec[0]) max->vec[0] = v->vec[0];
        if (max->vec[1] < v->vec[1]) max->vec[1] = v->vec[1];
        if (max->vec[2] < v->vec[2]) max->vec[2] = v->vec[2];
    }
    igVec3f half = (*max - *min) * 0.5f;
    half.multiply(g_unitScale);
    igVec3f center = (*min + *max) * 0.5f;
    *min = center - half;
    *max = center + half;
    ((igVertexArrayView *)geometry->_vertexArray)->unlock(&lock, 0);
}

/* matching construct: the receiver class is not established (the +12 vertex array and +32 index base are accessed through igGeometryAttr2_GetVertexArray / f32 below), so it keeps a local layout; _objList data, _data and the vertex array reference are 4-byte handles, so the handle and the array stay ONE variable */
void FUN_001b21d0(A_1b21d0 *arg0, igVec3f *arg1, igVec3f *arg2) {
    igVec3fList *s3;
    unsigned s4, s5;
    igVec3f *v;
    arg1->vec[0] = arg1->vec[1] = arg1->vec[2] = 1.00000002e+20f;
    arg2->vec[0] = arg2->vec[1] = arg2->vec[2] = -1.00000002e+20f;
    s3 = (igVec3fList *)igGeometryAttr2_GetVertexArray((igGeometryAttr2 *)arg0)->findVertexData(1, 0);
    if (s3 != 0) {
        s3 = (igVec3fList *)((igVertexData *)s3)->_data;
        if (s3 != 0 && ((Gap::Core::igObject *)s3)->isOfType(Gap::Math::igVec3fList::getClassMeta()) != 0) {
            s3 = (igVec3fList *)s3;
        } else {
            s3 = 0;
        }
        s4 = arg0->f32;
        while (s5 = arg0->f32, s4 < s5 + arg0->v34()) {
            v = (igVec3f *)((char *)s3->_data + s4 * 12);
            if (!(arg1->vec[0] <= v->vec[0])) arg1->vec[0] = v->vec[0];
            if (!(arg1->vec[1] <= v->vec[1])) arg1->vec[1] = v->vec[1];
            if (!(arg1->vec[2] <= v->vec[2])) arg1->vec[2] = v->vec[2];
            v = (igVec3f *)((char *)s3->_data + s4 * 12);
            if (arg2->vec[0] < v->vec[0]) arg2->vec[0] = v->vec[0];
            if (arg2->vec[1] < v->vec[1]) arg2->vec[1] = v->vec[1];
            if (arg2->vec[2] < v->vec[2]) arg2->vec[2] = v->vec[2];
            s4++;
        }
    }
}

igSmartPointer<Gap::Gfx::igVertexArray2> igGeometryAttr2_GetVertexArray(igGeometryAttr2 *attr) {
    return attr->_vertexArray;
}

int FUN_001b23e0(int arg0, Y *arg1) {
    igVec3f sp40;
    igVec3f sp30;
    igSmartPointer<X_1b23e0> created(((X_1b23e0 *)Gap::Math::igAABox::_instantiateFromPool(((Gap::Core::igObject *)arg0)->getMemoryPool())));
    FUN_001b1fa0((igGeometryAttr *)arg1, (igVec3f *)&sp40, (igVec3f *)&sp30);
    created.get()->a = sp40;
    created.get()->b = sp30;
    ((Gap::Math::igVolume *)arg0)->extendBy((Gap::Math::igVolume *)created.get());
    return (((int)((unsigned int) (*arg1->f12->vX() & 0xF0) >> 4)) & 0xFF) <= 0;
}

int FUN_001b24d0(int arg0, int arg1) {
    igSmartPointer<BoundsObject> bounds(((BoundsObject *)Gap::Math::igAABox::_instantiateFromPool(((Gap::Core::igObject *)arg0)->getMemoryPool())));
    igVec3f min;
    igVec3f max;
    FUN_001b21d0((A_1b21d0 *)arg1, (igVec3f *)&min, (igVec3f *)&max);
    bounds.get()->min = min;
    bounds.get()->max = max;
    ((Gap::Math::igVolume *)arg0)->extendBy((Gap::Math::igVolume *)bounds.get());
    int missing = (int)igGeometryAttr2_GetVertexArray((igGeometryAttr2 *)arg1)->findVertexData(5, 0);
    return !missing;
}

bool igGeometry_ExtendBound(int arg0, void *arg1) {
    List_1b2600 *l;
    int n;
    bool ok;
    int i;
    Elem *e;
    ok = true;
    l = ((Owner *)arg1)->list;
    n = l->count;
    for (i = 0; i < n; i++) {
        e = l->data[i];
        if (((Gap::Core::igObject *)e)->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta()) != 0) {
            if (FUN_001b23e0(arg0, (Y *)e) == 0) {
                ok = false;
            }
        } else if (DAT_0055f158[0] == e->vX()) {
            if (FUN_001b24d0(arg0, (int)(e)) == 0) {
                ok = false;
            }
        } else {
            ok = false;
        }
    }
    return ok;
}

/* The transform slot that recomputes the matrix at a 64-bit time. */
class TransformAtTime { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual int updateAt(long long); };

int igTransform_ExtendBound(int arg0, void *arg1, long long time) {
    if (*(int *)((char *)(arg1) + 96) == 0) {
        ((TransformAtTime *)arg1)->updateAt(time);
        ((Gap::Math::igAABox *)arg0)->transform(*(const igMatrix44f *)(((char *)arg1 + 0x20)));
    }
    return 1;
}

namespace Gap {
namespace Sg {

void igTransform::update(long long time)
{
    if (_transformInput != 0) {
        _transformInput->getMatrix(_m, time);
    }
}
}
}

