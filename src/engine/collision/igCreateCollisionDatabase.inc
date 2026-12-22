namespace Gap {
namespace Collision {

/* Builds the collision grid over `root`: sized to the scene's bound, with one static collision group per collidable
 * geometry, each bounded by its sphere in world space. Writes the database when _fileName names one. */
bool igCreateCollisionDatabase::apply(igSmartPointer<igNode> &root)
{
    if (root == 0)
        return false;
    igAABox *bound = igAABox::dynamicCast(root->getBound());
    if (bound == 0)
        return false;
    if (_staticGroupType == 0 || !igMetaObject_IsOfType(_staticGroupType, igCollisionGroup::getClassMetaSafe()))
        _staticGroupType = igCollisionGroup::getClassMetaSafe();
    if (_gridType != 0 && igMetaObject_IsOfType(_gridType, igCollisionGrid::getClassMetaSafe())) {
        igSmartPointer< ::igObject> grid = igMetaObject_CreateInstanceDefaultRef(_gridType);
        _grid = grid;
    } else {
        _grid = igCollisionGrid::_instantiateRef();
    }
    if (_sizeX <= 0)
        _sizeX = 1;
    if (_sizeY <= 0)
        _sizeY = 1;
    if (_sizeZ <= 0)
        _sizeZ = 1;
    _grid->setSize(_sizeX, _sizeY, _sizeZ);
    igCollisionGrid *grid = _grid;
    grid->_bound->empty();
    grid->_bound->extendBy(bound);
    _grid->createCells();
    igMetaObject *geometryMeta = Gap::Sg::igGeometry::getClassMeta();
    igSmartPointer<Gap::Opt::igIterateGraph> iterator = Gap::Opt::igIterateGraph::_instantiateRefFromPool(getMemoryPool());
    for (iterator->beginOfType(root, geometryMeta); iterator->getCurrent() != 0; iterator->getNextOfType(geometryMeta)) {
        igNode *geometry = iterator->getCurrent();
        if (!(geometry->getFlags() & igNode::IS_COLLIDABLE))
            continue;
        igSmartPointer<igSphere> sphere;
        {
            igSmartPointer<igBoundingSphereMaker> maker = igBoundingSphereMaker::_instantiateRef();
            sphere = maker->createBoundingSphere(geometry);
        }
        if (sphere != 0) {
            igMatrix44f world = iterator->evaluateModelViewMatrix();
            sphere->transform(world);
            igSmartPointer<igCollisionGroup> group = igMetaObject_CreateInstanceDefaultRef(_staticGroupType);
            group->setName(geometry->getName());
            group->setBound(sphere);
            group->resetPositions();
            _grid->insertStaticGroup(group);
        }
    }
    if (_fileName != 0)
        writeDatabase();
    return true;
}

bool igCreateCollisionDatabase::configure(int sectionHandle)
{
    return true;
}

int igCreateCollisionDatabase::canOptimize(igNode *root)
{
    return 1;
}

/* Writes the grid to an IGB file as the grid of an igCollisionInfo. */
void igCreateCollisionDatabase::writeDatabase()
{
    igSmartPointer<Gap::Core::igIGBFile> file = Gap::Core::igIGBFile::_instantiateRef();
    file->setDirectoryName(_fileName);
    igSmartPointer<igCollisionInfo> info = igCollisionInfo::_instantiateRef();
    info->setGrid(_grid);
    file->appendInfo(info);
    file->writeFile(_fileName);
}
}
}
