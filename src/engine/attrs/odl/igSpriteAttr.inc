/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Attrs {
void *igSpriteAttr::retrieveVTablePointer()
{
    igSpriteAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igSpriteAttr::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igVisualAttribute::arkRegisterInternal, igVisualAttribute::getClassMeta, getClassMetaSafe,
                         "igSpriteAttr", sizeof(igSpriteAttr), retrieveVTablePointer, 0, 0, 0);
}
}
}
