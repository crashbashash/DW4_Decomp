namespace Gap {
namespace Collision {

igMetaObject *igBoundingSphereMaker::_Meta;
igMetaField *igBoundingSphereMaker::k_sphere;

igBoundingSphereMaker *igBoundingSphereMaker::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igBoundingSphereMaker *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igBoundingSphereMaker::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoundingSphereMaker::retrieveVTablePointer()
{
    igBoundingSphereMaker temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igBoundingSphereMaker::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igBoundingSphereMaker::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igSphere::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igBoundingSphereMaker",
        sizeof(igBoundingSphereMaker),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBoundingSphereMaker::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igObjectRefMetaField_Create };
    static const char *names[] = { "_sphere" };
    static igMetaField **enumStorage[] = { &k_sphere };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Math::igSphere::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static inline Gap::Attrs::igGeometryAttr *asGeometryAttr(Gap::Core::igObject *object) {
    if (object != 0 && object->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta()) != 0)
        return (Gap::Attrs::igGeometryAttr *)object;
    return 0;
}

namespace Gap {
namespace Collision {

/* Ritter's bounding sphere: the farthest apart of the vertex pairs extreme in x, in y and in z gives a first
 * sphere, which a second pass over the vertices grows to take in each vertex still outside it. */
igSmartPointer<igSphere> igBoundingSphereMaker::createBoundingSphere(igGeometry *geometry) {
    igSmartPointer<igSphere> sphere(igSphere::_instantiateFromPool(0), AdoptReference());
    igVec3f minX(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
    igVec3f minY(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
    igVec3f minZ(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
    igVec3f maxX(-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
    igVec3f maxY(-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
    igVec3f maxZ(-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
    ::igObjectList *attributes = (::igObjectList *)geometry->_attributes.p;
    int count = attributes->_count;
    int i;

    for (i = 0; i < count; i++) {
        ::igObject *object = ((::igObject **)attributes->_data)[i];
        igGeometryAttr *attr = asGeometryAttr((Gap::Core::igObject *)object);
        if (attr != 0) {
            unsigned int vertexCount = attr->_vertexArray->getCount();
            for (unsigned int v = 0; v < vertexCount; v++) {
                igVec3f p;
                attr->_vertexArray->getPosition(v, p);
                if (p[0] < minX[0]) minX = p;
                if (p[1] < minY[1]) minY = p;
                if (p[2] < minZ[2]) minZ = p;
                if (maxX[0] < p[0]) maxX = p;
                if (maxY[1] < p[1]) maxY = p;
                if (maxZ[2] < p[2]) maxZ = p;
            }
        }
    }
    /* matching construct: manual search — x's difference vector summed after y's and z's sums, spanX declared first */
    float spanX;
    igVec3f diameter = maxX - minX;
    float spanY = (maxY[0] - minY[0]) * (maxY[0] - minY[0]) + (maxY[1] - minY[1]) * (maxY[1] - minY[1]) + (maxY[2] - minY[2]) * (maxY[2] - minY[2]);
    float spanZ = (maxZ[0] - minZ[0]) * (maxZ[0] - minZ[0]) + (maxZ[1] - minZ[1]) * (maxZ[1] - minZ[1]) + (maxZ[2] - minZ[2]) * (maxZ[2] - minZ[2]);
    spanX = diameter.length2();
    if (spanX < spanY) {
        minX = minY;
        maxX = maxY;
        spanX = spanY;
    }
    if (spanX < spanZ) {
        minX = minZ;
        maxX = maxZ;
    }
    igVec3f center;
    center[0] = 0.5f * minX[0] + 0.5f * maxX[0];
    center[1] = 0.5f * minX[1] + 0.5f * maxX[1];
    center[2] = 0.5f * minX[2] + 0.5f * maxX[2];
    igVec3f toEdge;
    toEdge.subtract(center, maxX);
    float radiusSquared = toEdge.length2();
    float radius = sqrtf(radiusSquared);
    for (i = 0; i < count; i++) {
        ::igObject *object = ((::igObject **)attributes->_data)[i];
        igGeometryAttr *attr = asGeometryAttr((Gap::Core::igObject *)object);
        if (attr != 0) {
            unsigned int vertexCount = attr->_vertexArray->getCount();
            for (unsigned int v = 0; v < vertexCount; v++) {
                igVec3f p;
                attr->_vertexArray->getPosition(v, p);
                float dx = center[0] - p[0];
                float dy = center[1] - p[1];
                float dz = center[2] - p[2];
                float distanceSquared = dx * dx + dy * dy + dz * dz;
                if (radiusSquared < distanceSquared) {
                    float distance = sqrtf(distanceSquared);
                    radius = (radius + distance) / 2.0f;
                    float keep = radius / distance;
                    radiusSquared = radius * radius;
                    float move = 1.0f - keep;
                    /* matching construct: manual search — x read through the const operator[] is reloaded, y and z are reused */
                    center[0] = keep * center[0] + move * ((const igVec3f &)p)[0];
                    center[1] = keep * center[1] + move * p[1];
                    center[2] = keep * center[2] + move * p[2];
                }
            }
        }
    }
    ((Gap::Math::igSphere *)sphere.p)->_center = center;
    sphere->_radius = radius;
    return sphere;
}

void igBoundingSphereMaker::transformBound(igTransform *transform)
{
    if (transform->_target == 0)
        _sphere->transform(transform->_m);
}

void igBoundingSphereMaker::extendBound(igNode *node)
{
    if (node->isOfType(Gap::Sg::igGroup::getClassMeta())) {
        igGroup *group = (igGroup *)node;
        unsigned int count = group->getChildCount();
        for (unsigned int i = 0; i < count; i++)
            extendBound(group->getChild(i));
    }
    if (node->isOfType(Gap::Sg::igGeometry::getClassMeta())) {
        igSmartPointer<igSphere> sphere(createBoundingSphere((igGeometry *)node));
        igSphere::igSphereExtendBySphere(_sphere, sphere);
    } else if (node->isOfType(Gap::Sg::igTransform::getClassMeta())) {
        transformBound((igTransform *)node);
    }
}

igSmartPointer<igSphere> igBoundingSphereMaker::createBoundingSphere(igNode *root)
{
    igSmartPointer<igSphere> sphere(igSphere::_instantiateFromPool(0), AdoptReference());
    _sphere = sphere;
    extendBound(root);
    _sphere = 0;
    return sphere;
}

void igCollisionCell::addStaticGroup(igCollisionGroup *group)
{
    _objects->insert(_staticCount, group);
    _staticCount++;
}

void igCollisionGrid::setSize(int sizeX, int sizeY, int sizeZ)
{
    _sizeX = sizeX;
    _sizeY = sizeY;
    _sizeZ = sizeZ;
    _cells->setCount(sizeX * sizeY * sizeZ);
}
}
}

