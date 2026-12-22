namespace Gap {
namespace Sg {

igMetaObject *igPsx2EnvironmentMapShader::_Meta;
igMetaField *igPsx2EnvironmentMapShader::k_envMapBlendFunc;
igMetaField *igPsx2EnvironmentMapShader::k_envMapTexGenMatrix;
igMetaField *igPsx2EnvironmentMapShader::k_multiPassEnable;

igMetaObject *igPsx2EnvironmentMapShader::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2EnvironmentMapShader::retrieveVTablePointer()
{
    igPsx2EnvironmentMapShader temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Sg {

void igPsx2EnvironmentMapShader::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2EnvironmentMapShader::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBlendFunctionAttr::arkRegister, igTexGenMatrixAttr::arkRegister, igMultiPassStateAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igEnvironmentMapShader2::arkRegisterInternal,
        igEnvironmentMapShader2::getClassMeta,
        getClassMetaSafe,
        "igPsx2EnvironmentMapShader",
        sizeof(igPsx2EnvironmentMapShader),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2EnvironmentMapShader::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_envMapBlendFunc", "_envMapTexGenMatrix", "_multiPassEnable" };
    static igMetaField **enumStorage[] = { &k_envMapBlendFunc, &k_envMapTexGenMatrix, &k_multiPassEnable };
    static int offsets[] = { 112, 116, 120 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igBlendFunctionAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTexGenMatrixAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igMultiPassStateAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igEnvironmentMapShader2::getClassMetaSafe;
}
}
}
