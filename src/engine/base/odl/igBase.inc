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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igInterfaced::arkRegisterInternal,
        igInterfaced::getClassMeta,
        getClassMetaSafe,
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
