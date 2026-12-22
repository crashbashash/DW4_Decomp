namespace Gap {
namespace Bec {

igMetaObject *beCopyTransform::_Meta;
igMetaField *beCopyTransform::k_srcTransform;

igMetaObject *beCopyTransform::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCopyTransform::retrieveVTablePointer()
{
    beCopyTransform temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCopyTransform::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCopyTransform::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igTransform::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igTransform::arkRegisterInternal,
        Gap::Sg::igTransform::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCopyTransform",
        sizeof(beCopyTransform),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        beCopyTransform_StaticInitCallback,
        regFunctions
    );
}

void beCopyTransform::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_srcTransform" };
    static igMetaField **enumStorage[] = { &k_srcTransform };
    static int offsets[] = { 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igTransform::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

void beCopyTransform_StaticInitCallback(void)
{
    beCopyTransform_RegisterTraversal();
}

