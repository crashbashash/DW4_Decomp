static inline float minOf(float a, float b) { return a < b ? a : b; }

namespace Gap {
namespace Collision {

void igCollisionGrid::createCells()
{
    igAABox *bound = _bound;
    _deltas.subtract(bound->_max, bound->_min);
    _deltas[0] /= (float)_sizeX;
    _deltas[1] /= (float)_sizeY;
    _deltas[2] /= (float)_sizeZ;
    _maxRadius = minOf(_deltas[0], _deltas[1]);
    _maxRadius = minOf(_maxRadius, _deltas[2]);
    _maxRadius = _maxRadius * 0.5f;
    int index = 0;
    const igVec3f *origin = &_bound->_min;
    float x = (*origin)[0];
    float y = (*origin)[1];
    float z = (*origin)[2];
    for (int k = 0; k < _sizeZ; k++) {
        for (int j = 0; j < _sizeY; j++) {
            for (int i = 0; i < _sizeX; i++) {
                igSmartPointer<igCollisionCell> cell = igCollisionCell::_instantiateRef();
                float maxX = x + _deltas.vec[0];
                float maxY = y + _deltas.vec[1];
                float maxZ = z + _deltas.vec[2];
                cell->_grid = this;
                igCollisionCell *created = cell.p;
                created->_box->_min.set(x, y, z);
                created->_box->_max.set(maxX, maxY, maxZ);
                _cells->set(index, cell);
                index++;
                x += _deltas.vec[0];
            }
            origin = &_bound->_min;
            x = (*origin)[0];
            y += _deltas[1];
        }
        y = (*origin)[1];
        z += _deltas[2];
    }
}

void igCollisionGrid::getCellIndex(const float *point, int *x, int *y, int *z) const
{
    float px = point[0];
    float py = point[1];
    float pz = point[2];
    igAABox *bound = _bound.p;
    const igVec3f &min = bound->_min;
    const igVec3f &origin = bound->_min;
    float low;
    low = min[0];
    if (px < low)
        px = low;
    low = min[1];
    if (py < low)
        py = low;
    low = min[2];
    if (pz < low)
        pz = low;
    {
        float originX = origin[0];
        float originY = origin[1];
        float originZ = origin[2];
        px = px - originX;
        py = py - originY;
        pz = pz - originZ;
        px = px / _deltas[0];
        py = py / _deltas[1];
        pz = pz / _deltas[2];
    }
    *x = (int)px;
    if (_sizeX <= *x)
        *x = _sizeX - 1;
    *y = (int)py;
    if (_sizeY <= *y)
        *y = _sizeY - 1;
    *z = (int)pz;
    if (_sizeZ <= *z)
        *z = _sizeZ - 1;
}

void igCollisionGrid::insertStaticGroup(igCollisionGroup *group)
{
    igSphere *sphere = (igSphere *)group->_bound.p;
    int minX = -1;
    int minY = -1;
    int minZ = -1;
    int maxX = -1;
    int maxY = -1;
    int maxZ = -1;
    if (igSphere::getClassMeta() == sphere->getMeta()) {
        float radius = sphere->_radius;
        igVec3f corner;
        corner[0] = sphere->_center.vec[0] - radius;
        corner[1] = sphere->_center.vec[1] - radius;
        corner[2] = sphere->_center.vec[2] - radius;
        getCellIndex(corner.vec, &minX, &minY, &minZ);
        corner[0] = sphere->_center.vec[0] + radius;
        corner[1] = sphere->_center.vec[1] + radius;
        corner[2] = sphere->_center.vec[2] + radius;
        getCellIndex(corner.vec, &maxX, &maxY, &maxZ);
    }
    for (int z = minZ; z <= maxZ; z++) {
        int layer = _sizeY * z;
        for (int y = minY; y <= maxY; y++) {
            int row = _sizeX * (y + layer);
            for (int x = minX; x <= maxX; x++) {
                igCollisionCell *cell = _cells->get(x + row);
                if (cell->_box->intersect(group->_bound))
                    cell->addStaticGroup(group);
            }
        }
    }
}

int igCollisionGrid::resetGroupCollisions(igCollisionGroupList *groups, int start)
{
    int count = groups->getCount();
    while (start < count) {
        igCollisionGroup *group = groups->get(start);
        start++;
        group->_time = 1.0f;
        group->_collisionPosition = group->_position;
    }
    return 0;
}

int igCollisionGrid::clearCollisions()
{
    _dynamicCollisions->removeAll();
    _staticCollisions->removeAll();
    _lostGroups->removeAll();
    return 0;
}

void igCollisionGroup::resetPositions()
{
    _time = -1.0f;
    igSphere *sphere = (igSphere *)_bound.p;
    _position = sphere->_center;
    _lastPosition = sphere->_center;
    _collisionPosition = sphere->_center;
    _radius = sphere->_radius;
}
}
}

