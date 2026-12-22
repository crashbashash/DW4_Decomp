namespace Gap {
namespace Attrs {

igMetaObject *igLightAttr::_Meta;
igMetaField *igLightAttr::k_lightType;
igMetaField *igLightAttr::k_lightId;
igMetaField *igLightAttr::k_position;
igMetaField *igLightAttr::k_ambient;
igMetaField *igLightAttr::k_diffuse;
igMetaField *igLightAttr::k_specular;
igMetaField *igLightAttr::k_direction;
igMetaField *igLightAttr::k_falloff;
igMetaField *igLightAttr::k_cutoff;
igMetaField *igLightAttr::k_attenuation;
igMetaField *igLightAttr::k_shininess;
igMetaField *igLightAttr::k_cachedPosition;
igMetaField *igLightAttr::k_cachedDirection;
igMetaField *igLightAttr::k_vc;
igMetaField *igLightAttr::k_changed;
igMetaField *igLightAttr::k_cacheable;

igMetaObject *igLightAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLightAttr::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLightAttr::retrieveVTablePointer()
{
    igLightAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igLightAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLightAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, 0 };

    _libIGAttrs_Init();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igLightAttr",
        sizeof(igLightAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Attrs {

void igLightAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_lightType", "_lightId", "_position", "_ambient", "_diffuse", "_specular", "_direction", "_falloff", "_cutoff", "_attenuation", "_shininess", "_cachedPosition", "_cachedDirection", "_vc", "_changed", "_cacheable" };
    static igMetaField **enumStorage[] = { &k_lightType, &k_lightId, &k_position, &k_ambient, &k_diffuse, &k_specular, &k_direction, &k_falloff, &k_cutoff, &k_attenuation, &k_shininess, &k_cachedPosition, &k_cachedDirection, &k_vc, &k_changed, &k_cacheable };
    static int offsets[] = { 12, 16, 20, 32, 48, 64, 80, 92, 96, 100, 112, 116, 128, 140, 144, 145 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
        metaField->_invarianceFunction = igLightAttr::lightChanged;
        metaField->_getMetaEnumFunction = IG_GFX_LIGHT_TYPE_GetMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_shallowCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(igVec4f(0.6f, 0.6f, 0.6f, 1.0f));
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 1.0f));
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(180.0f);
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(igVec3f(1.0f, 0.0f, 0.0f));
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_invarianceFunction = igLightAttr::lightChanged;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(igVec3f(0.0f, 0.0f, -1.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
