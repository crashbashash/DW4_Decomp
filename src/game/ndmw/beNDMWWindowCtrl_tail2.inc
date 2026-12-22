namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowCtrl::_Meta;
igMetaField *beNDMWWindowCtrl::k_nowProcKazu;
}
}

namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWWindowCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWWindowCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWWindowCtrl::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beNDMWWindow::arkRegisterInternal,
        beNDMWWindow::getClassMeta,
        getClassMetaSafe,
        "beNDMWWindowCtrl",
        sizeof(beNDMWWindowCtrl),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWWindowCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_nowProcKazu" };
    static igMetaField **enumStorage[] = { &k_nowProcKazu };
    static int offsets[] = { 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWStatus::Message_Meta;

igMetaEnum *beNDMWStatus::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "REMOVE", "UPDATE", "GETSHOPDATA", "ONPREVIEW", "OFPREVIEW", "ISRUN" };
    static int values[] = { GENERATE, REMOVE, UPDATE, GETSHOPDATA, ONPREVIEW, OFPREVIEW, ISRUN };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 7);
    return Message_Meta;
}
}
}

