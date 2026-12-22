namespace Gap {
namespace Opt {

igMetaObject *igInterfaced::_Meta;
igMetaField *igInterfaced::k_optInterface;
igMetaField *igInterfaced::k_itemInterface;
igMetaField *igInterfaced::k_listenerInterface;
igMetaField *igInterfaced::k_messageInterface;
igMetaField *igInterfaced::k_lockInterface;
igMetaField *igInterfaced::k_logInterface;

igMetaObject *igInterfaced::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igInterfaced::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igInterfaced::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Opt::igOptInterface::arkRegister, Gap::Opt::igItemInterface::arkRegister, Gap::Opt::igListenerInterface::arkRegister, Gap::Opt::igMessageInterface::arkRegister, Gap::Opt::igLockInterface::arkRegister, Gap::Opt::igLogInterface::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igInterfaced",
        sizeof(igInterfaced),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igInterfaced::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_optInterface", "_itemInterface", "_listenerInterface", "_messageInterface", "_lockInterface", "_logInterface" };
    static igMetaField **enumStorage[] = { &k_optInterface, &k_itemInterface, &k_listenerInterface, &k_messageInterface, &k_lockInterface, &k_logInterface };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Opt::igOptInterface::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Opt::igItemInterface::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Opt::igListenerInterface::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Opt::igMessageInterface::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Opt::igLockInterface::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Opt::igLogInterface::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
