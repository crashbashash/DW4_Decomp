/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Opt {
void *igInterfaceDeclarationList::retrieveVTablePointer()
{
    igInterfaceDeclarationList temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igInterfaceDeclarationList::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(false, &_Meta, igCompoundList::arkRegisterInternal, igCompoundList::getClassMeta, getClassMetaSafe,
                         "igInterfaceDeclarationList", sizeof(igInterfaceDeclarationList), retrieveVTablePointer, 0, 0, 0);
}
}
}
