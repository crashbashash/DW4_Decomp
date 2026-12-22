/* What the original's linker removed of classes whose other functions the game still has: their registration. See removed.inc.
 * The trace is the destructor of igGeometry behind igNode, and that of a pointer to an igIntListList, which igMorphBase has. In the
 * GameCube version the four stand there in this order. */
namespace Gap {
namespace Sg {

igMetaObject *igMultiResolutionMeshInstance::_Meta;

void *igMultiResolutionMeshInstance::retrieveVTablePointer()
{
    igMultiResolutionMeshInstance temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igMultiResolutionMeshInstance::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGeometry::arkRegisterInternal, igGeometry::getClassMeta, getClassMetaSafe,
                         "igMultiResolutionMeshInstance", sizeof(igMultiResolutionMeshInstance), retrieveVTablePointer, 0, 0, 0);
}

igMetaObject *igMorphInstance2::_Meta;

void *igMorphInstance2::retrieveVTablePointer()
{
    igMorphInstance2 temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igMorphInstance2::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGeometry::arkRegisterInternal, igGeometry::getClassMeta, getClassMetaSafe,
                         "igMorphInstance2", sizeof(igMorphInstance2), retrieveVTablePointer, 0, 0, 0);
}

igMetaObject *igMorphInstance::_Meta;

void *igMorphInstance::retrieveVTablePointer()
{
    igMorphInstance temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igMorphInstance::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGeometry::arkRegisterInternal, igGeometry::getClassMeta, getClassMetaSafe,
                         "igMorphInstance", sizeof(igMorphInstance), retrieveVTablePointer, 0, 0, 0);
}

void *igMorphBase::retrieveVTablePointer()
{
    igMorphBase temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igMorphBase::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igObject::arkRegisterInternal, igObject::getClassMeta, getClassMetaSafe,
                         "igMorphBase", sizeof(igMorphBase), retrieveVTablePointer, 0, 0, 0);
}
}
}
