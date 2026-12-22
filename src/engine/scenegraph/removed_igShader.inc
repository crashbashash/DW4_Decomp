/* What the original's linker removed of classes whose other functions the game still has: their registration. See removed.inc.
 * The trace is the destructors of its pointers to an igMatrix44fList and an igModelViewMatrixAttrList behind igShaderData. */
namespace Gap {
namespace Sg {

void *igShader::retrieveVTablePointer()
{
    igShader temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igShader::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGroup::arkRegisterInternal, igGroup::getClassMeta, getClassMetaSafe,
                         "igShader", sizeof(igShader), retrieveVTablePointer, 0, 0, 0);
}
}
}
