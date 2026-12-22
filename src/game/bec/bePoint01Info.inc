namespace Gap {
namespace Bec {

igMetaObject *bePoint01Info::_Meta;
igMetaField *bePoint01Info::k_switch;
igMetaField *bePoint01Info::k_dataList;

igMetaObject *bePoint01Info::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *bePoint01Info::retrieveVTablePointer()
{
    bePoint01Info temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void bePoint01Info::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *bePoint01Info::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSwitch::arkRegister, beGroupKeepList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "bePoint01Info",
        sizeof(bePoint01Info),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void bePoint01Info::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_switch", "_dataList" };
    static igMetaField **enumStorage[] = { &k_switch, &k_dataList };
    static int offsets[] = { 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSwitch::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beGroupKeepList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *bePoint01::MsgAction_Meta;

igMetaEnum *bePoint01::getMsgActionMetaEnum()
{
    static const char *names[] = { "SHOWPOLYGON", "HIDEPOLYGON", "GETMATRIX", "GETMATRIXDIRECT", "GETPOINTNAME", "SETGENERATEPOS", "GETGENERATEPOS" };
    static int values[] = { SHOWPOLYGON, HIDEPOLYGON, GETMATRIX, GETMATRIXDIRECT, GETPOINTNAME, SETGENERATEPOS, GETGENERATEPOS };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 7);
    return MsgAction_Meta;
}
}
}

