namespace Gap {
namespace Collision {

/* Jack Ritter's bounding sphere (Graphics Gems, "An Efficient Bounding Sphere"): the farthest apart of the vertex pairs extreme in x, in y and in z gives a first
 * sphere, which a second pass over the vertices grows to take in each vertex still outside it. */
igSmartPointer<igSphere> igBoundingSphereMaker::createBoundingSphere(igGeometry *geometry) {
    igSmartPointer<igSphere> sphere = igSphere::_instantiateRef();
    igVec3f minX(IGMAXFLOAT, IGMAXFLOAT, IGMAXFLOAT);
    igVec3f minY(IGMAXFLOAT, IGMAXFLOAT, IGMAXFLOAT);
    igVec3f minZ(IGMAXFLOAT, IGMAXFLOAT, IGMAXFLOAT);
    igVec3f maxX(-IGMAXFLOAT, -IGMAXFLOAT, -IGMAXFLOAT);
    igVec3f maxY(-IGMAXFLOAT, -IGMAXFLOAT, -IGMAXFLOAT);
    igVec3f maxZ(-IGMAXFLOAT, -IGMAXFLOAT, -IGMAXFLOAT);
    igAttrList *attributes = geometry->_attributes.p;
    int count = attributes->_count;
    int i;

    for (i = 0; i < count; i++) {
        igAttr *object = attributes->getArray()[i];
        igGeometryAttr *attr = igGeometryAttr::dynamicCast(object);
        if (attr != 0) {
            unsigned int vertexCount = attr->_vertexArray->getCount();
            for (unsigned int v = 0; v < vertexCount; v++) {
                igVec3f position;
                attr->_vertexArray->getPosition(v, position);
                if (position[0] < minX[0]) minX = position;
                if (position[1] < minY[1]) minY = position;
                if (position[2] < minZ[2]) minZ = position;
                if (maxX[0] < position[0]) maxX = position;
                if (maxY[1] < position[1]) maxY = position;
                if (maxZ[2] < position[2]) maxZ = position;
            }
        }
    }
    /* matching construct: x's difference vector is summed after y's and z's sums, with spanX declared first; three
     * distance2 calls, or three difference vectors, give 4 bytes less */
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
    center.combine(0.5f, minX, 0.5f, maxX);
    igVec3f toEdge;
    toEdge.subtract(center, maxX);
    float radiusSquared = toEdge.length2();
    float radius = sqrtf(radiusSquared);
    for (i = 0; i < count; i++) {
        igAttr *object = attributes->getArray()[i];
        igGeometryAttr *attr = igGeometryAttr::dynamicCast(object);
        if (attr != 0) {
            unsigned int vertexCount = attr->_vertexArray->getCount();
            for (unsigned int v = 0; v < vertexCount; v++) {
                igVec3f position;
                attr->_vertexArray->getPosition(v, position);
                float distanceSquared = center.distance2(position);
                if (radiusSquared < distanceSquared) {
                    float distance = sqrtf(distanceSquared);
                    radius = (radius + distance) / 2.0f;
                    float keep = radius / distance;
                    radiusSquared = radius * radius;
                    float move = 1.0f - keep;
                    center.combine(keep, center, move, position);
                }
            }
        }
    }
    sphere->_center = center;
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
    if (node->isOfType(igGroup::getClassMeta())) {
        igGroup *group = (igGroup *)node;
        unsigned int count = group->getChildCount();
        for (unsigned int i = 0; i < count; i++)
            extendBound(group->getChild(i));
    }
    if (node->isOfType(igGeometry::getClassMeta())) {
        igSmartPointer<igSphere> sphere(createBoundingSphere((igGeometry *)node));
        igSphere::igSphereExtendBySphere(_sphere, sphere);
    } else if (node->isOfType(igTransform::getClassMeta())) {
        transformBound((igTransform *)node);
    }
}

igSmartPointer<igSphere> igBoundingSphereMaker::createBoundingSphere(igNode *root)
{
    igSmartPointer<igSphere> sphere = igSphere::_instantiateRef();
    _sphere = sphere;
    extendBound(root);
    _sphere = 0;
    return sphere;
}
}
}
