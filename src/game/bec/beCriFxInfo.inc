namespace Gap {
namespace Bec {

igMetaObject *beCriFxInfo::_Meta;
igMetaField *beCriFxInfo::k_target;
igMetaField *beCriFxInfo::k_reverb;
igMetaField *beCriFxInfo::k_delay;
igMetaField *beCriFxInfo::k_xbFxParam;

igMetaObject *beCriFxInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriFxInfo::retrieveVTablePointer()
{
    beCriFxInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beCriFxInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCriFxInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beCriFxXbData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igInfo::arkRegisterInternal,
        Gap::Core::igInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCriFxInfo",
        sizeof(beCriFxInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCriFxInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_target", "_reverb", "_delay", "_xbFxParam" };
    static igMetaField **enumStorage[] = { &k_target, &k_reverb, &k_delay, &k_xbFxParam };
    static int offsets[] = { 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(0);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beCriFxXbData::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

