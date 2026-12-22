namespace Gap {
namespace Collision {

igMetaObject *igBoundingSphereMaker::_Meta;
igMetaField *igBoundingSphereMaker::k_sphere;

igBoundingSphereMaker *igBoundingSphereMaker::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBoundingSphereMaker *)_Meta->createInstance(pool);
}

igMetaObject *igBoundingSphereMaker::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoundingSphereMaker::retrieveVTablePointer()
{
    igBoundingSphereMaker temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBoundingSphereMaker::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBoundingSphereMaker::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSphere::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igBoundingSphereMaker",
        sizeof(igBoundingSphereMaker),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBoundingSphereMaker::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_sphere" };
    static igMetaField **enumStorage[] = { &k_sphere };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSphere::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
