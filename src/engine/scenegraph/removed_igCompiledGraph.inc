/* What the original's linker removed of classes whose other functions the game still has: their registration. See removed.inc.
 * The trace is the constructors and destructors of the pointers this class has, behind igCompressedAnimationSequenceQS. */
namespace Gap {
namespace Sg {

void *igCompiledGraph::retrieveVTablePointer()
{
    igCompiledGraph temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igCompiledGraph::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGroup::arkRegisterInternal, igGroup::getClassMeta, getClassMetaSafe,
                         "igCompiledGraph", sizeof(igCompiledGraph), retrieveVTablePointer, 0, 0, 0);
}
}
}
