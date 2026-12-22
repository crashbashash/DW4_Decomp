namespace Gap {
namespace Collision {

igMetaObject *igBoundingSphereMaker::_Meta;
igMetaField *igBoundingSphereMaker::k_sphere;

igBoundingSphereMaker *igBoundingSphereMaker::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igBoundingSphereMaker *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igBoundingSphereMaker::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igBoundingSphereMaker::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igSphere::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igBoundingSphereMaker",
        sizeof(igBoundingSphereMaker),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBoundingSphereMaker::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_sphere" };
    static igMetaField **enumStorage[] = { &k_sphere };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Math::igSphere::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
