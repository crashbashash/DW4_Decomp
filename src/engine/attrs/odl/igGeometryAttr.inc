namespace Gap {
namespace Attrs {

igMetaObject *igGeometryAttr::_Meta;
igMetaField *igGeometryAttr::k_vertexArray;
igMetaField *igGeometryAttr::k_indexArray;
igMetaField *igGeometryAttr::k_primType;
igMetaField *igGeometryAttr::k_numPrims;
igMetaField *igGeometryAttr::k_offset;
igMetaField *igGeometryAttr::k_primLengths;
igMetaField *igGeometryAttr::k_handle;
igMetaField *igGeometryAttr::k_dPds;
igMetaField *igGeometryAttr::k_dPdt;

/* The class is abstract; what comes of it is the platform's. */
igGeometryAttr *igGeometryAttr::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igGeometryAttr *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igGeometryAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGeometryAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igGeometryAttr::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igGeometryAttr::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igVertexArray::arkRegister, Gap::Gfx::igIndexArray::arkRegister, Gap::Core::igUnsignedIntList::arkRegister, Gap::Math::igVec3fList::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Attrs::igVisualAttribute::arkRegisterInternal,
        Gap::Attrs::igVisualAttribute::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igGeometryAttr",
        sizeof(igGeometryAttr),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGeometryAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_vertexArray", "_indexArray", "_primType", "_numPrims", "_offset", "_primLengths", "_handle", "_dPds", "_dPdt" };
    static igMetaField **enumStorage[] = { &k_vertexArray, &k_indexArray, &k_primType, &k_numPrims, &k_offset, &k_primLengths, &k_handle, &k_dPds, &k_dPdt };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igVertexArray::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Gfx::igIndexArray::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_DRAW_GetMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Core::igUnsignedIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Math::igVec3fList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Math::igVec3fList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Attrs::igGeometryAttr1_5::getClassMetaSafe;
}
}
}
