namespace Gap {
namespace Core {

igMetaObject *igMemoryPoolContextInfo::_Meta;
igMetaField *igMemoryPoolContextInfo::k_memoryPoolInfos;
}
}
igMetaObject *Gap::Core::igMemoryPoolContext::_Meta;

namespace Gap {
namespace Core {

igMemoryPoolContextInfo *igMemoryPoolContextInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMemoryPoolContextInfo *)_Meta->createInstance(pool);
}

igMetaObject *igMemoryPoolContextInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryPoolContextInfo::retrieveVTablePointer()
{
    igMemoryPoolContextInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryPoolContextInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryPoolContextInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMemoryPoolInfoList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igMemoryPoolContextInfo",
        sizeof(igMemoryPoolContextInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMemoryPoolContextInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_memoryPoolInfos" };
    static igMetaField **enumStorage[] = { &k_memoryPoolInfos };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMemoryPoolInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

