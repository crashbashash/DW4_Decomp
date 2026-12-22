namespace Gap {
namespace Bec {

igMetaObject *beLightCtrlInfo::_Meta;
igMetaField *beLightCtrlInfo::k_lightSetList;

igMetaObject *beLightCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLightCtrlInfo::retrieveVTablePointer()
{
    beLightCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beLightCtrlInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLightCtrlInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightSetList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beLightCtrlInfo",
        sizeof(beLightCtrlInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beLightCtrlInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_lightSetList" };
    static igMetaField **enumStorage[] = { &k_lightSetList };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igLightSetList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beLightCtrl::MsgAction_Meta;

igMetaEnum *beLightCtrl::getMsgActionMetaEnum()
{
    static const char *names[] = { "SETCOLOR" };
    static int values[] = { SETCOLOR };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 1);
    return MsgAction_Meta;
}
}
}

