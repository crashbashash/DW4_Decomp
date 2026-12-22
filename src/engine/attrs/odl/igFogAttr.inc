namespace Gap {
namespace Attrs {

igMetaObject *igFogAttr::_Meta;
igMetaField *igFogAttr::k_mode;
igMetaField *igFogAttr::k_nearVal;
igMetaField *igFogAttr::k_farVal;
igMetaField *igFogAttr::k_density;
igMetaField *igFogAttr::k_color;

igMetaObject *igFogAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFogAttr::retrieveVTablePointer()
{
    igFogAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFogAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFogAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igFogAttr",
        sizeof(igFogAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Attrs {

void igFogAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool };
    static const char *names[] = { "_mode", "_nearVal", "_farVal", "_density", "_color" };
    static igMetaField **enumStorage[] = { &k_mode, &k_nearVal, &k_farVal, &k_density, &k_color };
    static int offsets[] = { 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(2);
        metaField->_getMetaEnumFunction = IG_GFX_FOG_MODE_GetMetaEnum;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1000.0f);
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
