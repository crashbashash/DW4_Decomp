namespace Gap {
namespace Sg {

void igCommonTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject_AddRegistrationCallback((int)registerClass);
}
}
}

void thunk_igCommonTraversal_UserUnregister(void) {
    Gap::Sg::igCommonTraversal::userUnregister();
}

igSmartPointer<igObject> *igSmartPointer_igMetaObjectList_Construct(igSmartPointer<igObject> *self)
{
    self->p = 0;
    return self;
}

