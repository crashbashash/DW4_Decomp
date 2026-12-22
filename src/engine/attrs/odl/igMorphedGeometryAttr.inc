/* Not in the game: the original's linker left these five out. See removed.h. */
namespace Gap {
namespace Attrs {
void *igMorphedGeometryAttr::retrieveVTablePointer()
{
    igMorphedGeometryAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igMorphedGeometryAttr::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igVisualAttribute::arkRegisterInternal, igVisualAttribute::getClassMeta, getClassMetaSafe,
                         "igMorphedGeometryAttr", sizeof(igMorphedGeometryAttr), retrieveVTablePointer, 0, 0, 0);
}

void *igVector3MorphData::retrieveVTablePointer()
{
    igVector3MorphData temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igVector3MorphData::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igMorphData::arkRegisterInternal, igMorphData::getClassMeta, getClassMetaSafe,
                         "igVector3MorphData", sizeof(igVector3MorphData), retrieveVTablePointer, 0, 0, 0);
}

void *igVec3fAlignedList::retrieveVTablePointer()
{
    igVec3fAlignedList temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igVec3fAlignedList::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igVec3fList::arkRegisterInternal, igVec3fList::getClassMeta, getClassMetaSafe,
                         "igVec3fAlignedList", sizeof(igVec3fAlignedList), retrieveVTablePointer, 0, 0, 0);
}

void *igMorphDataList::retrieveVTablePointer()
{
    igMorphDataList temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igMorphDataList::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igObjectList::arkRegisterInternal, igObjectList::getClassMeta, getClassMetaSafe,
                         "igMorphDataList", sizeof(igMorphDataList), retrieveVTablePointer, 0, 0, 0);
}

__internalFunctionList *igMorphData::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(true, &_Meta, igObject::arkRegisterInternal, igObject::getClassMeta, getClassMetaSafe,
                         "igMorphData", sizeof(igMorphData), 0, 0, 0, 0);
}
}
}
