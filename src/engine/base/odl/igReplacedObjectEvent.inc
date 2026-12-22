/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Opt {
void *igReplacedObjectEvent::retrieveVTablePointer()
{
    igReplacedObjectEvent temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igReplacedObjectEvent::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(false, &_Meta, igHierarchyChangedEvent::arkRegisterInternal, igHierarchyChangedEvent::getClassMeta, getClassMetaSafe,
                         "igReplacedObjectEvent", sizeof(igReplacedObjectEvent), retrieveVTablePointer, 0, 0, 0);
}
}
}
