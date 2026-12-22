namespace Gap {
namespace Sg {

igShaderProcessor *igShaderProcessor::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igShaderProcessor *)_Meta->createInstance(pool);
}

igMetaObject *igShaderProcessor::_Meta;

igMetaObject *igShaderProcessor::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShaderProcessor::retrieveVTablePointer()
{
    igShaderProcessor temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igShaderProcessor::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShaderProcessor::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igShaderProcessor",
        sizeof(igShaderProcessor),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
