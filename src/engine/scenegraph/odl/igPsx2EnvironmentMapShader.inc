namespace Gap {
namespace Sg {

igMetaObject *igPsx2EnvironmentMapShader::_Meta;
igMetaField *igPsx2EnvironmentMapShader::k_envMapBlendFunc;
igMetaField *igPsx2EnvironmentMapShader::k_envMapTexGenMatrix;
igMetaField *igPsx2EnvironmentMapShader::k_multiPassEnable;

igMetaObject *igPsx2EnvironmentMapShader::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2EnvironmentMapShader::retrieveVTablePointer()
{
    igPsx2EnvironmentMapShader temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

igSmartPointer<igObject> *igSmartPointer_igBlendStateAttr_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Sg {

void igPsx2EnvironmentMapShader::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2EnvironmentMapShader::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Attrs::igBlendFunctionAttr::arkRegister, Gap::Attrs::igTexGenMatrixAttr::arkRegister, Gap::Attrs::igMultiPassStateAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igEnvironmentMapShader2::arkRegisterInternal,
        Gap::Sg::igEnvironmentMapShader2::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2EnvironmentMapShader",
        sizeof(igPsx2EnvironmentMapShader),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2EnvironmentMapShader::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igObjectRefMetaField_Create, igObjectRefMetaField_Create, igObjectRefMetaField_Create };
    static const char *names[] = { "_envMapBlendFunc", "_envMapTexGenMatrix", "_multiPassEnable" };
    static igMetaField **enumStorage[] = { &k_envMapBlendFunc, &k_envMapTexGenMatrix, &k_multiPassEnable };
    static int offsets[] = { 112, 116, 120 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Attrs::igBlendFunctionAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Attrs::igTexGenMatrixAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Attrs::igMultiPassStateAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Sg::igEnvironmentMapShader2::getClassMetaSafe;
}
}
}
