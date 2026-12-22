/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Opt {
void *igIterateObject::retrieveVTablePointer()
{
    igIterateObject temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igIterateObject::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(false, &_Meta, igIterator::arkRegisterInternal, igIterator::getClassMeta, getClassMetaSafe,
                         "igIterateObject", sizeof(igIterateObject), retrieveVTablePointer, 0, 0, 0);
}
}
}
