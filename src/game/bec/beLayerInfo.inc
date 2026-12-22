namespace Gap {
namespace Bec {

igMetaObject *beLayerInfo::_Meta;
igMetaField *beLayerInfo::k_groups;

igMetaObject *beLayerInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLayerInfo::retrieveVTablePointer()
{
    beLayerInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beLayerInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beLayerInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beLayerGroupList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beLayerInfo",
        sizeof(beLayerInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beLayerInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_groups" };
    static igMetaField **enumStorage[] = { &k_groups };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beLayerGroupList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

