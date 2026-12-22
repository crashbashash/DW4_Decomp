void Gap::libIGCollision_arkRegister()
{
    igCreateCollisionDatabase::arkRegister();
    igCollisionInfo::arkRegister();
    igCollisionGroup::arkRegister();
    igCollisionGroupList::arkRegister();
    igCollisionGridHelper::arkRegister();
    igCollisionGrid::arkRegister();
    igCollisionCell::arkRegister();
    igCollisionCellList::arkRegister();
    igBoundingSphereMaker::arkRegister();
}

bool g_CollisionLibrary_registered;

void Gap::_libIGCollision_Init()
{
    if (!g_CollisionLibrary_registered) {
        g_CollisionLibrary_registered = 1;
    }
}
