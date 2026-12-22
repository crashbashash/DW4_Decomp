namespace Gap {
namespace Bec {

igMetaObject *beMatCtrlInfoRam::_Meta;
igMetaField *beMatCtrlInfoRam::k_work;

igMetaObject *beMatCtrlInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrlInfoRam::retrieveVTablePointer()
{
    beMatCtrlInfoRam temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

igSmartPointer<igObject> *igSmartPointer_beMatCtrlInfoWork_Destruct(igSmartPointer<igObject> *self, short delete_storage) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (delete_storage > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Bec {

void beMatCtrlInfoRam::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMatCtrlInfoRam::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMatCtrlInfoWork::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoRam::arkRegisterInternal,
        Gap::Bec::beBaseInfoRam::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMatCtrlInfoRam",
        sizeof(beMatCtrlInfoRam),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMatCtrlInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_work" };
    static igMetaField **enumStorage[] = { &k_work };
    static int offsets[] = { 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMatCtrlInfoWork::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

