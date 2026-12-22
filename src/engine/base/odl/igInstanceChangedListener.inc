/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Opt {
void *igInstanceChangedListener::retrieveVTablePointer()
{
    igInstanceChangedListener temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igInstanceChangedListener::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(false, &_Meta, igObjectChangedListener::arkRegisterInternal, igObjectChangedListener::getClassMeta, getClassMetaSafe,
                         "igInstanceChangedListener", sizeof(igInstanceChangedListener), retrieveVTablePointer, 0, 0, 0);
}
}
}
