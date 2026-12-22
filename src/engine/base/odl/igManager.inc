/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Opt {
void *igManager::retrieveVTablePointer()
{
    igManager temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igManager::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(false, &_Meta, igInterfaced::arkRegisterInternal, igInterfaced::getClassMeta, getClassMetaSafe,
                         "igManager", sizeof(igManager), retrieveVTablePointer, 0, 0, 0);
}
}
}
