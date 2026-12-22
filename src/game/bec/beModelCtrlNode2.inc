namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlNode2::_Meta;
igMetaField *beModelCtrlNode2::k_time;
igMetaField *beModelCtrlNode2::k_timeScale;
igMetaField *beModelCtrlNode2::k_timeBias;
igMetaField *beModelCtrlNode2::k_overrideAttrList;

beModelCtrlNode2 *beModelCtrlNode2::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlNode2 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beModelCtrlNode2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlNode2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlNode2::retrieveVTablePointer()
{
    beModelCtrlNode2 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlNode2::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlNode2::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Attrs::igAttrList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igTransform::arkRegisterInternal,
        Gap::Sg::igTransform::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlNode2",
        sizeof(beModelCtrlNode2),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        beModelCtrlNode2_StaticInitCallback,
        regFunctions
    );
}

void beModelCtrlNode2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, igObjectRefMetaField_Create };
    static const char *names[] = { "_time", "_timeScale", "_timeBias", "_overrideAttrList" };
    static igMetaField **enumStorage[] = { &k_time, &k_timeScale, &k_timeBias, &k_overrideAttrList };
    static int offsets[] = { 112, 120, 128, 136 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(1.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Attrs::igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

void beModelCtrlNode2_StaticInitCallback(void)
{
    beModelCtrlNode2_RegisterTraversalFunction();
}

