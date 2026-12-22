/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Opt {
void *igStripTriangles::retrieveVTablePointer()
{
    igStripTriangles temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igStripTriangles::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(false, &_Meta, igOptBase::arkRegisterInternal, igOptBase::getClassMeta, getClassMetaSafe,
                         "igStripTriangles", sizeof(igStripTriangles), retrieveVTablePointer, 0, 0, 0);
}
}
}
