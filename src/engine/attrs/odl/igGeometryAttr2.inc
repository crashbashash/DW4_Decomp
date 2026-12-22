/* Of this class only _Meta is in the game: igGeometry's traversals ask for it. The original's linker left out the rest. See
 * removed.h. */
namespace Gap {
namespace Attrs {
igMetaObject *igGeometryAttr2::_Meta;

void *igGeometryAttr2::retrieveVTablePointer()
{
    igGeometryAttr2 temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igGeometryAttr2::arkRegisterInternal()
{
    _libIGAttrs_Init();
    return igArkRegister(false, &_Meta, igVisualAttribute::arkRegisterInternal, igVisualAttribute::getClassMeta, getClassMetaSafe,
                         "igGeometryAttr2", sizeof(igGeometryAttr2), retrieveVTablePointer, 0, 0, 0);
}
}
}
