namespace Gap {
namespace Sg {

void igGroup::transform(const igMatrix44f &matrix)
{
    unsigned int count = getChildCount();
    for (unsigned int i = 0; i < count; i++) {
        _childList->get(i)->transform(matrix);
    }
}
}
}

/* Calls the function a field's `_invarianceFunction` holds, with the object the field was set on. */
void igMetaField_CallInvarianceFunction(Gap::Core::igMetaField *field, Gap::Core::igObject *object) {
    typedef void (*InvarianceFunction)(Gap::Core::igObject *object);
    static Gap::Core::igMetaField *invarianceFunctionField = (Gap::Core::igMetaField *)igMetaObject_FindFieldByName(Gap::Core::igMetaField::getClassMeta(), "_invarianceFunction");
    InvarianceFunction invarianceFunction = *(InvarianceFunction *)((char *)field + invarianceFunctionField->_offset);
    if (invarianceFunction != 0) {
        invarianceFunction(object);
    }
}

igSmartPointer<igObject> *igSmartPointer_igStringRefList_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

