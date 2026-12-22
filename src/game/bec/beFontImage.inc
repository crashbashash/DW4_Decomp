namespace Gap {
namespace Bec {

igMetaObject *beFontImage::_Meta;

igMetaObject *beFontImage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFontImage::retrieveVTablePointer()
{
    beFontImage temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

igSmartPointer<igObject> *igSmartPointer_igCharMetricsList_Destruct(igSmartPointer<igObject> *self, short delete_storage) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (delete_storage > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Bec {

void beFontImage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFontImage::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igBitmapFont::arkRegisterInternal,
        igBitmapFont::getClassMeta,
        getClassMetaSafe,
        "beFontImage",
        sizeof(beFontImage),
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

igMetaEnum *beFont::Align_Meta;

igMetaEnum *beFont::getAlignMetaEnum()
{
    static const char *names[] = { "LEFT", "RIGHT", "CENTER" };
    static int values[] = { LEFT, RIGHT, CENTER };

    if (Align_Meta == 0)
        Align_Meta = igMetaEnum::createMetaEnum("Align", names, values, 3);
    return Align_Meta;
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beFont::SwtCtl_Meta;

igMetaEnum *beFont::getSwtCtlMetaEnum()
{
    static const char *names[] = { "CLR", "SET", "DISPOFF", "DISPON" };
    static int values[] = { CLR, SET, DISPOFF, DISPON };

    if (SwtCtl_Meta == 0)
        SwtCtl_Meta = igMetaEnum::createMetaEnum("SwtCtl", names, values, 4);
    return SwtCtl_Meta;
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beFont::Message_Meta;

igMetaEnum *beFont::getMessageMetaEnum()
{
    static const char *names[] = { "INITIALIZE", "TEXTSET", "ALIGN", "SWITCH", "SETPOSITION", "COLOR", "DEFAULTCOLOR", "CANCELCOLOR", "REPLACEUNKNOWN" };
    static int values[] = { INITIALIZE, TEXTSET, ALIGN, SWITCH, SETPOSITION, COLOR, DEFAULTCOLOR, CANCELCOLOR, REPLACEUNKNOWN };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 9);
    return Message_Meta;
}
}
}

