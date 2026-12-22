igMetaObject *g_igAABox_metaObject;
igMetaField *g_igAABox_minMetaField;
igMetaField *g_igAABox_maxMetaField;

igAABox *igAABox_CreateInstance(int arg0) {
    igAABox_EnsureRegistered();
    return (igAABox *)igMetaObject_CreateInstance((igMetaObject *)g_igAABox_metaObject, (igMemoryPoolView *)arg0);
}

igMetaObject *igAABox_GetOrCreateMetaObject(void) {
    if (g_igAABox_metaObject == 0) {
        g_igAABox_metaObject = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    }
    return g_igAABox_metaObject;
}

igMetaObject *igAABox_GetMetaObject(void)
{
    igMetaObject *g = g_igAABox_metaObject;
    if (!g || ((g->_validity & 4) != 0) == false)
        igAABox_EnsureRegistered();
    return g_igAABox_metaObject;
}

int igAABox_GetVTable(void) {
    int tmp[8];
    int off;
    igObject_InitHeader((igObject *)&tmp[0]);
    tmp[0] = (int)&g_igAABox_vtable[0];
    off = g_objectSystem->vtableProbeOffset;
    return *(int *)((char *)tmp + off);
}

void igAABox_EnsureRegistered(void)
{
    igMetaObject_RunStaticInit(igAABox_Register);
}

CallbackArray *igAABox_Register(void) {
    FUN_00186a40();
    return igMetaObject_RegisterClass(
        0, /* abstract */
        &g_igAABox_metaObject,
        igVolume_Register,
        (igMetaObjectGetFunction)igVolume_GetPublishedMetaObject,
        igAABox_GetMetaObjectFunction,
        "igAABox",
        0x20, /* instance size */
        igAABox_GetVTable,
        &igAABox_InitFields,
        thunk_FUN_0018a8f0, /* extra callback item */
        0 /* callback list */
    );
}

void igAABox_GetMetaObjectFunction(void) {
    igAABox_GetMetaObject();
}

static FieldFactory g_igAABox_ctorTable[] = {
    (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool,
    (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool,
};

static const char *g_igAABox_fieldTable[] = {
    "_min",
    "_max",
};

static igMetaField **g_igAABox_fieldHandles[] = {
    &g_igAABox_minMetaField,
    &g_igAABox_maxMetaField,
};

static int g_igAABox_fieldOffsets[] = {
    8,
    20,
};

void igAABox_InitFields(void) {
    float va[4];
    float vb[4];
    int field;
    int field2;
    int base;
    void *meta;

    meta = (void *)g_igAABox_metaObject;
    base = igMetaObject_GetFieldCount((igMetaObject *)meta);
    igMetaObject_CreateFields((igMetaObject *)meta, (FieldFactory *)g_igAABox_ctorTable, 2);
    field = (int)igMetaObject_GetFieldAt((igMetaObject *)meta, base);
    va[0] = 3.402823466e+38f;
    va[1] = 3.402823466e+38f;
    va[2] = 3.402823466e+38f;
    ((Gap::Math::igVec3fMetaField *)field)->setDefault(*(const igVec3f *)va);
    field2 = (int)igMetaObject_GetFieldAt((igMetaObject *)meta, base + 1);
    vb[0] = -3.402823466e+38f;
    vb[1] = -3.402823466e+38f;
    vb[2] = -3.402823466e+38f;
    ((Gap::Math::igVec3fMetaField *)field2)->setDefault(*(const igVec3f *)vb);
    igMetaObject_NameFields((igMetaObject *)meta, (const char **)g_igAABox_fieldTable, (igMetaField ***)g_igAABox_fieldHandles, (int *)g_igAABox_fieldOffsets, base);
}

void thunk_FUN_0018a8f0(void) {
    FUN_0018a8f0();
}

void FUN_0018a8f0(void) {
    FUN_0018fbc0((void *)g_igAABox_metaObject, (void *)g_igAABox_metaObject, (int)igAABox_IntersectBox);
    FUN_0018fbc0((void *)g_igAABox_metaObject, igPlane_GetMetaObject(), (int)FUN_0018b110);
    FUN_0018fbc0((void *)g_igAABox_metaObject, igSphere_GetMetaObject(), (int)FUN_0018afa0);
    FUN_0018fca0((PairKeyedItem *)g_igAABox_metaObject, (PairKeyedItem *)g_igAABox_metaObject, (int)FUN_0018b350);
    FUN_0018fca0((PairKeyedItem *)g_igAABox_metaObject, (PairKeyedItem *)g_igPlane_metaObject, (int)FUN_0018b300);
    FUN_0018fca0((PairKeyedItem *)g_igAABox_metaObject, (PairKeyedItem *)g_igSphere_metaObject, (int)FUN_0018b450);
    FUN_0018fc30((IndexedWordPairKey *)g_igAABox_metaObject, (IndexedWordPairKey *)g_igAABox_metaObject, (int)FUN_0018b730);
    FUN_0018fc30((IndexedWordPairKey *)g_igAABox_metaObject, (IndexedWordPairKey *)g_igSphere_metaObject, (int)FUN_0018b7d0);
    FUN_0018fd10((int *)g_igAABox_metaObject, (int)FUN_0018b170);
    FUN_0018fd90((IndexedWordKey *)g_igAABox_metaObject, (int)FUN_0018b540);
    FUN_0018fd50((IndexedSlotKey *)g_igAABox_metaObject, (int)igAABox_ExtendByRay);
    FUN_0018fe10((int *)g_igAABox_metaObject, (int)igAABox_IntersectPoint);
    FUN_0018fdd0(g_igAABox_metaObject, (int)FUN_0018b890);
    FUN_0018fe50((IndexedSlotKey *)g_igAABox_metaObject, (int)thunk_igAABox_Transform);
    FUN_0018fe90((IndexedWordKey *)g_igAABox_metaObject, (int)FUN_0018b940);
    FUN_0018fed0(g_igAABox_metaObject, (int)FUN_0018b970);
    FUN_0018ff10((int *)g_igAABox_metaObject, (int)igAABox_GetCenter);
}

void FUN_0018aaa0(S *arg0, float *arg1) {
    float z, y, x;
    arg1[0] = arg0->f[0];
    arg1[1] = arg0->f[1];
    arg1[2] = arg0->f[2];
    z = arg0->f[5]; y = arg0->f[1]; x = arg0->f[0];
    arg1[3] = x; arg1[4] = y; arg1[5] = z;
    z = arg0->f[2]; y = arg0->f[4]; x = arg0->f[0];
    arg1[6] = x; arg1[7] = y; arg1[8] = z;
    z = arg0->f[5]; y = arg0->f[4]; x = arg0->f[0];
    arg1[9] = x; arg1[10] = y; arg1[11] = z;
    z = arg0->f[2]; y = arg0->f[1]; x = arg0->f[3];
    arg1[12] = x; arg1[13] = y; arg1[14] = z;
    z = arg0->f[5]; y = arg0->f[1]; x = arg0->f[3];
    arg1[15] = x; arg1[16] = y; arg1[17] = z;
    z = arg0->f[2]; y = arg0->f[4]; x = arg0->f[3];
    arg1[18] = x; arg1[19] = y; arg1[20] = z;
    arg1[21] = arg0->f[3];
    arg1[22] = arg0->f[4];
    arg1[23] = arg0->f[5];
}

void igAABox_GetCorner(const igAABox *box, unsigned int index, float *corner) {
    float c, b, a;
    switch (index) {
    case 7:
        corner[0] = box->_min[0];
        corner[1] = box->_min[1];
        corner[2] = box->_min[2];
        break;
    case 6:
        c = box->_max[2];
        b = box->_min[1];
        a = box->_min[0];
        corner[0] = a;
        corner[1] = b;
        corner[2] = c;
        break;
    case 5:
        c = box->_min[2];
        b = box->_max[1];
        a = box->_min[0];
        corner[0] = a;
        corner[1] = b;
        corner[2] = c;
        break;
    case 4:
        c = box->_max[2];
        b = box->_max[1];
        a = box->_min[0];
        corner[0] = a;
        corner[1] = b;
        corner[2] = c;
        break;
    case 3:
        c = box->_min[2];
        b = box->_min[1];
        a = box->_max[0];
        corner[0] = a;
        corner[1] = b;
        corner[2] = c;
        break;
    case 2:
        c = box->_max[2];
        b = box->_min[1];
        a = box->_max[0];
        corner[0] = a;
        corner[1] = b;
        corner[2] = c;
        break;
    case 1:
        c = box->_min[2];
        b = box->_max[1];
        a = box->_max[0];
        corner[0] = a;
        corner[1] = b;
        corner[2] = c;
        break;
    case 0:
        corner[0] = box->_max[0];
        corner[1] = box->_max[1];
        corner[2] = box->_max[2];
        break;
    }
}

static inline void igAABox_SetCorner(igVec3f &corner, const float &x, const float &y, const float &z) {
    corner.set(x, y, z);
}
static inline void igAABox_ExtendByPoint(igAABox *box, const igVec3f &p) {
    box->_min.makeMin(p);
    box->_max.makeMax(p);
}

/* Replaces the box with the bounds of its eight corners carried through the matrix. */
void igAABox_Transform(igAABox *box, const float *matrix) {
    igVec3f corner[8];
    igVec3f x, y, z;
    int i;
    if (!(box->_min[0] <= box->_max.vec[0])) {
        return;
    }
    float ex = box->_max.vec[0] - box->_min[0];
    float ey = box->_max[1] - box->_min.vec[1];
    float ez = box->_max[2] - box->_min.vec[2];
    x.set(ex, ex, ex);
    y.set(ey, ey, ey);
    z.set(ez, ez, ez);
    x[0] *= matrix[0];
    x[1] *= matrix[1];
    x[2] *= matrix[2];
    y[0] *= matrix[4];
    y[1] *= matrix[5];
    y[2] *= matrix[6];
    z[0] *= matrix[8];
    z[1] *= matrix[9];
    z[2] *= matrix[10];
    igAABox_SetCorner(corner[0], box->_min.vec[0], box->_min[1], box->_min[2]);
    Vec3f_TransformProjective(corner[0].vec, corner[0].vec, matrix);
    corner[1].add(corner[0], z);
    corner[2].add(corner[0], y);
    corner[3].add(corner[0], x);
    corner[4].add(corner[2], z);
    corner[5].add(corner[3], y);
    corner[6].add(corner[3], z);
    corner[7].add(corner[5], z);
    box->_min[0] = box->_min[1] = box->_min[2] = 3.4028235e38f;
    box->_max.vec[0] = box->_max.vec[1] = box->_max.vec[2] = -3.4028235e38f;
    for (i = 0; i < 8; i++) {
        igAABox_ExtendByPoint(box, corner[i]);
    }
}

int FUN_0018afa0(igAABox *box, igSphere *sphere) {
    float dist;
    int i;
    if (!(box->_min[0] <= box->_max[0]) || sphere->_radius < 0.0f) {
        return 0;
    }
    dist = 0.0f;
    for (i = 0; i < 3; i++) {
        float lo = box->_min[i];
        float c = sphere->_center[i];
        if (c < lo) {
            float s = c - lo;
            dist += s * s;
        } else if (box->_max[i] < c) {
            float s = c - box->_max[i];
            dist += s * s;
        }
    }
    {
        /* matching construct: hand enumeration under C++ — int result set then cleared, no bool narrowing */
        int hit = 1;
        if (!(dist <= sphere->_radius * sphere->_radius)) {
            hit = 0;
        }
        return hit;
    }
}

int igAABox_IntersectBox(const igAABox *box, const igAABox *other) {
    int overlap;

    /* matching construct: hand enumeration under C++ — int result set then cleared, no bool narrowing */
    overlap = 1;
    if (!(other->_min[0] <= box->_max[0])) {
        overlap = 0;
    }
    if (overlap != 0) {
        overlap = 1;
        if (!(box->_min[0] <= other->_max[0])) {
            overlap = 0;
        }
    }
    if (overlap != 0) {
        overlap = 1;
        if (!(other->_min[1] <= box->_max[1])) {
            overlap = 0;
        }
    }
    if (overlap != 0) {
        overlap = 1;
        if (!(box->_min[1] <= other->_max[1])) {
            overlap = 0;
        }
    }
    if (overlap != 0) {
        overlap = 1;
        if (!(other->_min[2] <= box->_max[2])) {
            overlap = 0;
        }
    }
    if (overlap != 0) {
        overlap = 1;
        if (!(box->_min[2] <= other->_max[2])) {
            overlap = 0;
        }
    }
    return overlap;
}

int FUN_0018b110(void *arg0, void *arg1) {
    float corner[4];

    if (!(*(float *)((char *)(arg0) + 8) <= *(float *)((char *)(arg0) + 20))) {
        return 0;
    }
    igAABox_GetCorner((igAABox *)arg0, ~*(int *)((char *)(arg1) + 24) & 7, corner);
    return igPlane_ContainsPoint((igPlane *)arg1, corner) == kContained;
}

int FUN_0018b170(void *volume, igRay *ray) {
    igAABox *box = (igAABox *)volume;
    float tNear, tFar;
    int i;
    if (igAABox_IntersectPoint(box, ray->_pos.vec) == 2) {
        return 1;
    }
    tNear = -3.402823466e+38f;
    tFar = 3.402823466e+38f;
    for (i = 0; i < 3; i++) {
        if (absf(ray->_dir[i]) < 5e-7f) {
            if (box->_max[i] < ray->_pos[i] || ray->_pos[i] < box->_min[i]) {
                return 0;
            }
        } else {
            float t0 = (box->_min[i] - ray->_pos[i]) / ray->_dir[i];
            float t1 = (box->_max[i] - ray->_pos[i]) / ray->_dir[i];
            if (!(t0 <= t1)) {
                float swap = t0;
                t0 = t1;
                t1 = swap;
            }
            if (!(t0 <= tNear)) {
                tNear = t0;
            }
            if (t1 < tFar) {
                tFar = t1;
            }
            if (!(tNear <= tFar) || tFar < 0.0f) {
                return 0;
            }
        }
    }
    {
        float dist = absf(tNear);
        /* matching construct: hand enumeration under C++ — int result set then cleared, no bool narrowing */
        int hit = 1;
        if (!(dist <= ray->_len)) {
            hit = 0;
        }
        return hit;
    }
}

int FUN_0018b300(igAABox *box, void *other) {
    unsigned char inside;
    if (!(box->_min[0] <= box->_max[0])) {
        return kOutside;
    }
    inside = FUN_0018c920(other, box);
    return inside ? kInside : kOutside;
}

int FUN_0018b350(B2 *arg0, B2 *arg1) {
    if (!(arg0->x0 <= arg0->x1) || !(arg1->x0 <= arg1->x1)) {
        return 0;
    }
    if (FUN_0018ffa0((void **)arg0, (void **)arg1) != 0) {
        if (arg0->x0 <= arg1->x0) {
            if (!(arg0->x1 < arg1->x1) && (arg0->y0 <= arg1->y0) && !(arg0->y1 < arg1->y1) && (arg0->z0 <= arg1->z0) && !(arg0->z1 < arg1->z1)) {
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

int FUN_0018b450(float *a, float *b) {
    float r, d0, d1, d2, d3, d4, d5;
    if (FUN_0018afa0((igAABox *)a, (igSphere *)b) == 0) return 0;
    d0 = b[2] - a[2];
    d1 = b[3] - a[3];
    d2 = b[4] - a[4];
    d3 = b[2] - a[5];
    d4 = b[3] - a[6];
    d5 = b[4] - a[7];
    r = b[5] * b[5];
    d0 = d0 * d0; d1 = d1 * d1; d2 = d2 * d2; d3 = d3 * d3; d4 = d4 * d4; d5 = d5 * d5;
    if (!(r <= d0 && r <= d1 && r <= d2 && r <= d3 && r <= d4 && r <= d5)) return 1;
    return 2;
}

int FUN_0018b540(void *parg0, P *b) {
    int a = (int)parg0;
    float v[3];
    float t;
    int s0, v0;
    if (!(((B3 *)a)->f8 <= ((B3 *)a)->f20)) return 0;
    s0 = igAABox_IntersectPoint((igAABox *)a, &b->f8) != 0;
    t = b->f32;
    v[0] = b->f8 + t * b->f20;
    v[1] = b->f12 + t * b->f24;
    v[2] = b->f16 + t * b->f28;
    v0 = igAABox_IntersectPoint((igAABox *)a, v) != 0;
    if (s0 != 0 && v0 != 0) return 2;
    if (s0 != 0 || v0 != 0 || FUN_0018b170((void *)a, (igRay *)b) != 0) return 1;
    return 0;
}

int igAABox_IntersectPoint(const igAABox *box, const float *point) {
    float x;
    float y;
    float z;
    x = point[0];
    if (box->_min[0] <= x && x <= box->_max[0]) {
        y = point[1];
        if ((box->_min[1] <= y) && (y <= box->_max[1])) {
            z = point[2];
            if ((box->_min[2] <= z) && (z <= box->_max[2])) {
                return 2;
            }
        }
    }
    return 0;
}

void igAABox_ExtendByRay(igAABox *box, igRay *ray) {
    Box *bounds = (Box *)box;
    float end[3];
    float len;
    FUN_0018b890(bounds, ray->_pos.vec);
    len = ray->_len;
    end[0] = ray->_pos[0] + len * ray->_dir[0];
    end[1] = ray->_pos[1] + len * ray->_dir[1];
    end[2] = ray->_pos[2] + len * ray->_dir[2];
    FUN_0018b890(bounds, end);
}

void FUN_0018b730(igAABox *box, igAABox *other) {
    box->_min.makeMin(other->_min);
    box->_max.makeMax(other->_max);
}

void FUN_0018b7d0(igAABox *box, igSphere *sphere) {
    float radius;

    radius = sphere->_radius;
    if (radius < 0.0f) {
        return;
    }
    igVec3f extent(radius, radius, radius);
    igVec3f low;
    low.subtract(sphere->_center, extent);
    igVec3f high;
    high.add(sphere->_center, extent);
    box->_min.makeMin(low);
    box->_max.makeMax(high);
}

void FUN_0018b890(struct Box *arg0, float *arg1) {
    float t;

    t = arg1[0];
    if (!(arg0->mn[0] <= t)) {
        arg0->mn[0] = t;
    }
    t = arg1[1];
    if (!(arg0->mn[1] <= t)) {
        arg0->mn[1] = t;
    }
    t = arg1[2];
    if (!(arg0->mn[2] <= t)) {
        arg0->mn[2] = t;
    }
    t = arg1[0];
    if (arg0->mx[0] < t) {
        arg0->mx[0] = t;
    }
    t = arg1[1];
    if (arg0->mx[1] < t) {
        arg0->mx[1] = t;
    }
    t = arg1[2];
    if (arg0->mx[2] < t) {
        arg0->mx[2] = t;
    }
}

void thunk_igAABox_Transform(igAABox *box, const float *matrix)
{
    igAABox_Transform(box, matrix);
}

void FUN_0018b940(igAABox *box) {
    box->_min[0] = box->_min[1] = box->_min[2] = 3.4028235e38f;
    box->_max[0] = box->_max[1] = box->_max[2] = -3.4028235e38f;
}

int FUN_0018b970(void *arg0) {
    int var_v0;

    var_v0 = 1;
    if (*(float *)((char *)(arg0) + 8) <= *(float *)((char *)(arg0) + 20)) {
        var_v0 = 0;
    }
    return var_v0;
}

void igAABox_GetCenter(const igAABox *box, float *center) {
    center[0] = box->_min[0] * 0.5f + box->_max[0] * 0.5f;
    center[1] = box->_min[1] * 0.5f + box->_max[1] * 0.5f;
    center[2] = box->_min[2] * 0.5f + box->_max[2] * 0.5f;
}

float igRay_IntersectTriangle(const igRay *ray, const igVec3f *a, const igVec3f *b, const igVec3f *c, igVec3f *hit, igVec3f *normal, ISET_SIDES whichFaces) {
    /* matching construct: enumeration — sideAB, sideBC and sideCA reused as temporaries in the hit-point calculation */
    igVec3f edge1, edge2, toA, toB, toC, crossAB, crossBC, crossCA;
    float denominator, t, sideAB, sideBC, sideCA;
    edge1.subtract(*b, *a);
    edge2.subtract(*c, *a);
    FUN_00192dd0(normal->vec, edge1.vec, edge2.vec);
    normal->scale(1.0f / normal->length());
    denominator = normal->dot(ray->_dir);
    if (whichFaces != BOTH_SIDES) {
        if ((isPos(denominator) && whichFaces == FRONT_SIDE) || (isNeg(denominator) && whichFaces == BACK_SIDE) || isZero(denominator) || denominator != denominator) {
            return -2.0f;
        }
    }
    t = -normal->dot(ray->_pos - *a) / denominator;
    if (isNeg(t) || !(t <= ray->_len)) {
        return -3.0f;
    }
    sideAB = t * ray->_dir.vec[0]; hit->vec[0] = ray->_pos.vec[0] + sideAB;
    sideBC = t * ray->_dir.vec[1]; hit->vec[1] = ray->_pos.vec[1] + sideBC;
    sideCA = t * ray->_dir.vec[2]; hit->vec[2] = ray->_pos.vec[2] + sideCA;
    toA.subtract(*a, *hit);
    toB.subtract(*b, *hit);
    toC.subtract(*c, *hit);
    FUN_00192dd0(crossAB.vec, toA.vec, toB.vec);
    FUN_00192dd0(crossBC.vec, toB.vec, toC.vec);
    FUN_00192dd0(crossCA.vec, toC.vec, toA.vec);
    sideAB = crossAB.vec[0] * normal->vec[0] + crossAB.vec[1] * normal->vec[1] + crossAB.vec[2] * normal->vec[2];
    sideBC = crossBC.vec[0] * normal->vec[0] + crossBC.vec[1] * normal->vec[1] + crossBC.vec[2] * normal->vec[2];
    sideCA = crossCA.vec[0] * normal->vec[0] + crossCA.vec[1] * normal->vec[1] + crossCA.vec[2] * normal->vec[2];
    if ((isNeg(sideAB) & isNeg(sideBC) & isNeg(sideCA)) || (isPos(sideAB) & isPos(sideBC) & isPos(sideCA))) {
        return t;
    }
    return -4.0f;
}

int ParseNumberList(const char *text, void *values, int count, int size, int isFloat) {
    char separator = 0;
    const char *p = text;
    char close = 0;
    int length;
    int index = 0;
    const char *start;
    char buffer[512];
    if (text == 0 || values == 0 || count == 0 || size == 0) {
        return 0;
    }
    while (*p && isspace(*p)) {
        p++;
    }
    switch (*p) {
    case '(':
        close = ')';
        p++;
        break;
    case '<':
        close = '>';
        p++;
        break;
    case '[':
        close = ']';
        p++;
        break;
    case '{':
        close = '}';
        p++;
        break;
    }
    while (count != 0) {
        while (*p && isspace(*p)) {
            p++;
        }
        char c = *p;
        if (!isdigit(c) && c != '-' && !(isFloat && c == '.')) {
fail: /* the return every other parse failure of the loop jumps to */
            return 0;
        }
        start = p;
        if (*p == '-') {
            p++;
        }
        if (!isdigit(*p) && !(isFloat && *p == '.')) {
            goto fail;
        }
        while (*p && isdigit(*p)) {
            p++;
        }
        if (isFloat) {
            if (*p == '.') {
                p++;
            }
            while (*p && isdigit(*p)) {
                p++;
            }
            if (*p == 'e' || *p == 'E') {
                p++;
                if (*p == '+' || *p == '-') {
                    p++;
                }
                if (!isdigit(*p)) {
                    goto fail;
                }
                while (*p && isdigit(*p)) {
                    p++;
                }
            }
        }
        length = p - start;
        if (length >= 512) {
            goto fail;
        }
        memcpy(buffer, start, length);
        buffer[length] = 0;
        if (isFloat) {
            double value;
            if (sscanf(buffer, "%lg", &value) == 0) {
                goto fail;
            }
            switch (size) {
            case 4:
                *(float *)values = value;
                break;
            case 8:
                *(double *)values = value;
                break;
            default:
                goto fail;
            }
        } else {
            int value;
            if (sscanf(buffer, "%d", &value) == 0) {
                goto fail;
            }
            switch (size) {
            case 1:
                *(char *)values = value;
                break;
            case 2:
                *(short *)values = value;
                break;
            case 4:
                *(int *)values = value;
                break;
            case 8:
                *(long long *)values = value;
                break;
            default:
                goto fail;
            }
        }
        values = (char *)values + size;
        count--;
        while (*p && isspace(*p)) {
            p++;
        }
        if (count == 0) {
            if (close) {
                if (*p != close) {
                    goto fail;
                }
                p++;
            }
        } else if (index == 0) {
            switch (*p) {
            case ',':
                separator = ',';
                p++;
                break;
            }
        } else if (separator) {
            if (*p != separator) {
                goto fail;
            }
            p++;
        }
        index++;
    }
    return p - text;
}
