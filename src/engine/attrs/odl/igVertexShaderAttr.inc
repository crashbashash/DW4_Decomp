/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Attrs {
void *igVertexShaderAttr::retrieveVTablePointer()
{
    igVertexShaderAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igVertexShaderAttr::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igVisualAttribute::arkRegisterInternal, igVisualAttribute::getClassMeta, getClassMetaSafe,
                         "igVertexShaderAttr", sizeof(igVertexShaderAttr), retrieveVTablePointer, 0, 0, 0);
}
}
}
