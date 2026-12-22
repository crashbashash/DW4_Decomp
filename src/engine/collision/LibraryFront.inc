void CollisionLibrary_RegisterClasses(void) {
    Gap::Collision::igCreateCollisionDatabase::arkRegister();
    Gap::Collision::igCollisionInfo::arkRegister();
    Gap::Collision::igCollisionGroup::arkRegister();
    Gap::Collision::igCollisionGroupList::arkRegister();
    Gap::Collision::igCollisionGridHelper::arkRegister();
    Gap::Collision::igCollisionGrid::arkRegister();
    Gap::Collision::igCollisionCell::arkRegister();
    Gap::Collision::igCollisionCellList::arkRegister();
    Gap::Collision::igBoundingSphereMaker::arkRegister();
}

unsigned char g_CollisionLibrary_registered;

void CollisionLibrary_MarkRegistered(void) {
    if (g_CollisionLibrary_registered == 0) {
        g_CollisionLibrary_registered = 1;
    }
}

