/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Opt {
void *igTypeChangedListener::retrieveVTablePointer()
{
    igTypeChangedListener temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igTypeChangedListener::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(false, &_Meta, igObjectChangedListener::arkRegisterInternal, igObjectChangedListener::getClassMeta, getClassMetaSafe,
                         "igTypeChangedListener", sizeof(igTypeChangedListener), retrieveVTablePointer, 0, 0, 0);
}
}
}
