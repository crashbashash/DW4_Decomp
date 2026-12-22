static const char *g_igDirEntry_refTypeNames[] = {
    "kObjectRef", "kMemoryRef", "kRawRef",
};
static int g_igDirEntry_refTypeValues[] = {
    0, 1, 2,
};

namespace Gap {
namespace Core {

igMetaEnum *igDirEntry::RefType_Meta;
igMetaEnum *igDirEntry::ResolveMethod_Meta;
igMetaObject *igDirEntry::_Meta;
igMetaField *igDirEntry::k_index;
igMetaField *igDirEntry::k_resolveMethod;
igMetaField *igDirEntry::k_refType;
igMetaField *igDirEntry::k_ref;

igMetaEnum *igDirEntry::getRefTypeMetaEnum() {
    if (RefType_Meta == 0) {
        RefType_Meta = igMetaEnum::createMetaEnum("RefType", g_igDirEntry_refTypeNames, g_igDirEntry_refTypeValues, 3);
    }
    return RefType_Meta;
}
}
}

static const char *g_igDirEntry_resolveMethodNames[] = {
    "kLocal", "kNameSpace", "kGlobal",
};
static int g_igDirEntry_resolveMethodValues[] = {
    0, 1, 2,
};

namespace Gap {
namespace Core {

igMetaEnum *igDirEntry::getResolveMethodMetaEnum() {
    if (ResolveMethod_Meta == 0) {
        ResolveMethod_Meta = igMetaEnum::createMetaEnum("ResolveMethod", g_igDirEntry_resolveMethodNames, g_igDirEntry_resolveMethodValues, 3);
    }
    return ResolveMethod_Meta;
}

igDirEntry *igDirEntry::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDirEntry *)_Meta->createInstance(pool);
}

igMetaObject *igDirEntry::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDirEntry::retrieveVTablePointer()
{
    igDirEntry temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igDirEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDirEntry::arkRegisterInternal()
{
    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igDirEntry",
        sizeof(igDirEntry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDirEntry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_index", "_resolveMethod", "_refType", "_ref" };
    static igMetaField **enumStorage[] = { &k_index, &k_resolveMethod, &k_refType, &k_ref };
    static int offsets[] = { 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        metaField->_getMetaEnumFunction = igDirEntry::getResolveMethodMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        metaField->_getMetaEnumFunction = igDirEntry::getRefTypeMetaEnum;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
