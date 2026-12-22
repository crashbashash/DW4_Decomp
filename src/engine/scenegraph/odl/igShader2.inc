/* The game never registers this class: its metaobject stays null, and the original's linker left the registration out. The
 * names of the fields are in the game in this place, because igEnvironmentMapShader2 shares them. */
namespace Gap {
namespace Sg {
igMetaObject *igShader2::_Meta;

__internalFunctionList *igShader2::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(true, &_Meta, igGroup::arkRegisterInternal, igGroup::getClassMeta, getClassMetaSafe,
                         "igShader2", sizeof(igShader2), 0, &arkRegisterInitialize, 0, 0);
}

void igShader2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isTransparent", "_configured", "_useRenderPackage" };
    static igMetaField **enumStorage[] = { &k_isTransparent, &k_configured, &k_useRenderPackage };
    static int offsets[] = { 32, 33, 34 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
