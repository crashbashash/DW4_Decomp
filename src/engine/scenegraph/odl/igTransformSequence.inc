namespace Gap {
namespace Sg {

igMetaObject *igTransformSequence::_Meta;
igMetaField *igTransformSequence::k_xlateList;
igMetaField *igTransformSequence::k_quatList;
igMetaField *igTransformSequence::k_scaleList;
igMetaField *igTransformSequence::k_timeList;
igMetaField *igTransformSequence::k_startTime;
igMetaField *igTransformSequence::k_uniformTimeEnabled;
igMetaField *igTransformSequence::k_playMode;
igMetaField *igTransformSequence::k_lastTime;
igMetaField *igTransformSequence::k_centerOfRotation;

igMetaObject *igTransformSequence::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igTransformSequence::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igTransformSequence::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igVec3fList::arkRegister, Gap::Math::igQuaternionfList::arkRegister, Gap::Core::igDoubleList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Sg::igTransformSource::arkRegisterInternal,
        Gap::Sg::igTransformSource::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igTransformSequence",
        sizeof(igTransformSequence),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTransformSequence::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igDoubleMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_xlateList", "_quatList", "_scaleList", "_timeList", "_startTime", "_uniformTimeEnabled", "_playMode", "_lastTime", "_centerOfRotation" };
    static igMetaField **enumStorage[] = { &k_xlateList, &k_quatList, &k_scaleList, &k_timeList, &k_startTime, &k_uniformTimeEnabled, &k_playMode, &k_lastTime, &k_centerOfRotation };
    static int offsets[] = { 8, 12, 16, 20, 24, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Math::igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Math::igQuaternionfList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Math::igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Core::igDoubleList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igDoubleMetaField *metaField = (igDoubleMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(-1.0);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        Gap::Math::igVec3fMetaField *metaField = (Gap::Math::igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    _Meta->_abstractProxy = (int)Gap::Sg::igTransformSequence1_5::getClassMetaSafe;
}
}
}
