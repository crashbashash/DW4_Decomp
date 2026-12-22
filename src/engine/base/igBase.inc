namespace Gap {
namespace Opt {

igMetaObject *igBase::_Meta;

igMetaObject *igBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igBase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Opt::igInterfaced::arkRegisterInternal,
        Gap::Opt::igInterfaced::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igBase",
        sizeof(igBase),
        0,
        0,
        0,
        0
    );
}
}
}

igSmartPointer<igObject> *igSmartPointer_igGroup_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igIterateGraph_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

