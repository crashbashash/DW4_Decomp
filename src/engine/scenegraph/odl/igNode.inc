namespace Gap {
namespace Sg {

unsigned int igNode::flagMask = 3;
igMetaObject *igNode::_Meta;
igMetaField *igNode::k_bound;
igMetaField *igNode::k_parentList;
igMetaField *igNode::k_flags;
igMetaField *igNode::k_handle;

igMetaObject *igNode::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNode::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNode::retrieveVTablePointer()
{
    igNode temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igNode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNode::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVolume::arkRegister, igNonRefCountedNodeList::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igNode",
        sizeof(igNode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_bound", "_parentList", "_flags", "_handle" };
    static igMetaField **enumStorage[] = { &k_bound, &k_parentList, &k_flags, &k_handle };
    static int offsets[] = { 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVolume::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNonRefCountedNodeList::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_shallowCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_constructCopyMethod = igMetaField::kCopyByNoCopy;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

igSmartPointer<igObject> *igSmartPointer_igIntListList_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}
