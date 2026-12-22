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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beFontImage::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igBitmapFont::arkRegisterInternal,
        Gap::Gui::igBitmapFont::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beFontImage",
        sizeof(beFontImage),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

igMetaEnum *g_beFontImage_alignMetaEnum;
static const char *g_beFontImage_alignNames[] = {
    "LEFT", "RIGHT", "CENTER",
};
static int g_beFontImage_alignValues[] = {
    0, 1, 2,
};

igMetaEnum *beFont_GetAlignEnum(void) {
    if (g_beFontImage_alignMetaEnum == 0) {
        g_beFontImage_alignMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Align", g_beFontImage_alignNames, g_beFontImage_alignValues, 3);
    }
    return g_beFontImage_alignMetaEnum;
}

igMetaEnum *g_beFontImage_swtCtlMetaEnum;
static const char *g_beFontImage_swtCtlNames[] = {
    "CLR", "SET", "DISPOFF", "DISPON",
};
static int g_beFontImage_swtCtlValues[] = {
    0, 1, 0, 1,
};

igMetaEnum *beFont_GetSwitchEnum(void) {
    if (g_beFontImage_swtCtlMetaEnum == 0) {
        g_beFontImage_swtCtlMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("SwtCtl", g_beFontImage_swtCtlNames, g_beFontImage_swtCtlValues, 4);
    }
    return g_beFontImage_swtCtlMetaEnum;
}

igMetaEnum *g_beFontImage_messageMetaEnum;
static const char *g_beFontImage_messageNames[] = {
    "INITIALIZE", "TEXTSET", "ALIGN", "SWITCH",
    "SETPOSITION", "COLOR", "DEFAULTCOLOR", "CANCELCOLOR",
    "REPLACEUNKNOWN",
};
static int g_beFontImage_messageValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8,
};

igMetaEnum *beFont_GetMessageEnum(void) {
    if (g_beFontImage_messageMetaEnum == 0) {
        g_beFontImage_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beFontImage_messageNames, g_beFontImage_messageValues, 9);
    }
    return g_beFontImage_messageMetaEnum;
}

