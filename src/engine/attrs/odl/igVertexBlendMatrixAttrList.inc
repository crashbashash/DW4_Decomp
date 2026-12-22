/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Attrs {
void *igVertexBlendMatrixAttrList::retrieveVTablePointer()
{
    igVertexBlendMatrixAttrList temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igVertexBlendMatrixAttrList::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igObjectList::arkRegisterInternal, igObjectList::getClassMeta, getClassMetaSafe,
                         "igVertexBlendMatrixAttrList", sizeof(igVertexBlendMatrixAttrList), retrieveVTablePointer, 0, 0, 0);
}
}
}
