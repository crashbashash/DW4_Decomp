/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Attrs {
void *igTextureInfo::retrieveVTablePointer()
{
    igTextureInfo temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igTextureInfo::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igInfo::arkRegisterInternal, igInfo::getClassMeta, getClassMetaSafe,
                         "igTextureInfo", sizeof(igTextureInfo), retrieveVTablePointer, 0, 0, 0);
}
}
}
