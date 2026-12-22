namespace Gap {
namespace Bec {

igMetaObject *beLOA::_Meta;
igMetaField *beLOA::k_range;
igMetaField *beLOA::k_maxAlpha;
igMetaField *beLOA::k_addAlpha;
igMetaField *beLOA::k_oldTime;
igMetaField *beLOA::k_status;
igMetaField *beLOA::k_color;
igMetaField *beLOA::k_overrideAttrList;
igMetaField *beLOA::k_blendStateAttr;
igMetaField *beLOA::k_blendFunctionAttr;
igMetaField *beLOA::k_colorAttr;

igMetaObject *beLOA::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLOA::retrieveVTablePointer()
{
    beLOA temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beLOA::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beLOA::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Attrs::igAttrList::arkRegister, Gap::Attrs::igBlendStateAttr::arkRegister, Gap::Attrs::igBlendFunctionAttr::arkRegister, Gap::Attrs::igColorAttr::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igGroup::arkRegisterInternal,
        Gap::Sg::igGroup::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beLOA",
        sizeof(beLOA),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        beLOA_StaticInitCallback,
        regFunctions
    );
}

void beLOA::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec4fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_range", "_maxAlpha", "_addAlpha", "_oldTime", "_status", "_color", "_overrideAttrList", "_blendStateAttr", "_blendFunctionAttr", "_colorAttr" };
    static igMetaField **enumStorage[] = { &k_range, &k_maxAlpha, &k_addAlpha, &k_oldTime, &k_status, &k_color, &k_overrideAttrList, &k_blendStateAttr, &k_blendFunctionAttr, &k_colorAttr };
    static int offsets[] = { 32, 36, 40, 48, 56, 60, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Attrs::igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Attrs::igBlendStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Attrs::igBlendFunctionAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Attrs::igColorAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

void beLOA_StaticInitCallback(void)
{
    beLOA_RegisterTraversalFunction();
}

