namespace Gap {
namespace Bec {

igMetaObject *beCopyModelCtrl2::_Meta;
igMetaField *beCopyModelCtrl2::k_srcNode;

igMetaObject *beCopyModelCtrl2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCopyModelCtrl2::retrieveVTablePointer()
{
    beCopyModelCtrl2 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCopyModelCtrl2::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCopyModelCtrl2::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beModelCtrlNode2::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igTransform::arkRegisterInternal,
        Gap::Sg::igTransform::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCopyModelCtrl2",
        sizeof(beCopyModelCtrl2),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        beCopyModelCtrl2_StaticInitCallback,
        regFunctions
    );
}

void beCopyModelCtrl2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_srcNode" };
    static igMetaField **enumStorage[] = { &k_srcNode };
    static int offsets[] = { 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlNode2::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

void beCopyModelCtrl2_StaticInitCallback(void)
{
    beCopyModelCtrl2_RegisterTraversal();
}

