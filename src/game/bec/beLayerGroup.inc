namespace Gap {
namespace Bec {

igMetaObject *beLayerGroup::_Meta;

igMetaObject *beLayerGroup::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLayerGroup::retrieveVTablePointer()
{
    beLayerGroup temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLayerGroup::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLayerGroup::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beLayerGroup",
        sizeof(beLayerGroup),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beLayerCtl::SwtCtl_Meta;

igMetaEnum *beLayerCtl::getSwtCtlMetaEnum()
{
    static const char *names[] = { "CLR", "SET", "DISPOFF", "DISPON", "FLIP" };
    static int values[] = { CLR, SET, DISPOFF, DISPON, FLIP };

    if (SwtCtl_Meta == 0)
        SwtCtl_Meta = igMetaEnum::createMetaEnum("SwtCtl", names, values, 5);
    return SwtCtl_Meta;
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beLayerCtl::Message_Meta;

igMetaEnum *beLayerCtl::getMessageMetaEnum()
{
    static const char *names[] = { "ORDER", "SWITCH", "REMOVE", "GETNAMELIST", "GETLAYERNODE", "INFO" };
    static int values[] = { ORDER, SWITCH, REMOVE, GETNAMELIST, GETLAYERNODE, INFO };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 6);
    return Message_Meta;
}
}
}

