namespace Gap {
namespace Attrs {

igMetaObject *igGeometryAttr1_5::_Meta;
igMetaField *igGeometryAttr1_5::k_stripLengths;
}
}

/* igSmartPointer<igVertexArray2>'s destructor, which igGeometryAttr2's three pointers brought here with the two before
 * it; nothing in this library holds that pointer now. */
igSmartPointer<igObject> *igSmartPointer_igVertexArray2_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Attrs {

igMetaObject *igGeometryAttr1_5::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGeometryAttr1_5::retrieveVTablePointer()
{
    igGeometryAttr1_5 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Attrs {

void igGeometryAttr1_5::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igGeometryAttr1_5::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igPrimLengthArray::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Attrs::igGeometryAttr::arkRegisterInternal,
        Gap::Attrs::igGeometryAttr::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igGeometryAttr1_5",
        sizeof(igGeometryAttr1_5),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGeometryAttr1_5::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_stripLengths" };
    static igMetaField **enumStorage[] = { &k_stripLengths };
    static int offsets[] = { 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igPrimLengthArray::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
