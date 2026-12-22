void CollisionLibrary_RegisterClasses(void) {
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

void CollisionLibrary_MarkRegistered(void) {
    if (g_CollisionLibrary_registered == 0) {
        g_CollisionLibrary_registered = 1;
    }
}
