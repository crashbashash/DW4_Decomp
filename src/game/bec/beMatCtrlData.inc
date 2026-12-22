namespace Gap {
namespace Bec {

igMetaObject *beMatCtrlData::_Meta;
igMetaField *beMatCtrlData::k_chkBox;

igMetaObject *beMatCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrlData::retrieveVTablePointer()
{
    beMatCtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMatCtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMatCtrlData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAABox::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beMatCtrlData",
        sizeof(beMatCtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMatCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_chkBox" };
    static igMetaField **enumStorage[] = { &k_chkBox };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAABox::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beMatCtrl::Message_Meta;

igMetaEnum *beMatCtrl::getMessageMetaEnum()
{
    static const char *names[] = { "SHOWMAT", "HIDEMAT", "SHOW_LUACALL", "HIDE_LUACALL", "PAUSE", "RESTART" };
    static int values[] = { SHOWMAT, HIDEMAT, SHOW_LUACALL, HIDE_LUACALL, PAUSE, RESTART };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 6);
    return Message_Meta;
}
}
}

