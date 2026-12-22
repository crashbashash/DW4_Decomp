static const char *g_igRotateMode_CONSTRAINT_AXISNames[] = {
    "NONE", "CONSTRAINT_X", "CONSTRAINT_Y",
};
static int g_igRotateMode_CONSTRAINT_AXISValues[] = {
    0, 1, 2,
};
igMetaEnum *g_igRotateMode_CONSTRAINT_AXISMetaEnum;
namespace Gap {
namespace Viewer {

igMetaObject *igRotateMode::_Meta;
igMetaField *igRotateMode::k_distance;
igMetaField *igRotateMode::k_lastMousePos;
igMetaField *igRotateMode::k_leftMouseActive;
igMetaField *igRotateMode::k_middleMouseActive;
igMetaField *igRotateMode::k_rightMouseActive;
igMetaField *igRotateMode::k_joystickT;
igMetaField *igRotateMode::k_joystickR;
igMetaField *igRotateMode::k_constraint;
igMetaField *igRotateMode::k_constraintAxis;
igMetaField *igRotateMode::k_active;
igMetaField *igRotateMode::k_maya;
igMetaField *igRotateMode::k_head;
igMetaField *igRotateMode::k_roll;
igMetaField *igRotateMode::k_pitch;
igMetaField *igRotateMode::k_zoom;
igMetaField *igRotateMode::k_translation;

igMetaEnum *igRotateMode::getCONSTRAINT_AXISMetaEnum()
{
    if (g_igRotateMode_CONSTRAINT_AXISMetaEnum == 0) {
        g_igRotateMode_CONSTRAINT_AXISMetaEnum = igMetaEnum::createMetaEnum("CONSTRAINT_AXIS", g_igRotateMode_CONSTRAINT_AXISNames, g_igRotateMode_CONSTRAINT_AXISValues, 3);
    }
    return g_igRotateMode_CONSTRAINT_AXISMetaEnum;
}

igRotateMode *igRotateMode::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igRotateMode *)_Meta->createInstance(pool);
}

igMetaObject *igRotateMode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRotateMode::retrieveVTablePointer()
{
    igRotateMode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRotateMode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRotateMode::arkRegisterInternal()
{
    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igViewMode::arkRegisterInternal,
        igViewMode::getClassMeta,
        getClassMetaSafe,
        "igRotateMode",
        sizeof(igRotateMode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igRotateMode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_distance", "_lastMousePos", "_leftMouseActive", "_middleMouseActive", "_rightMouseActive", "_joystickT", "_joystickR", "_constraint", "_constraintAxis", "_active", "_maya", "_head", "_roll", "_pitch", "_zoom", "_translation" };
    static igMetaField **enumStorage[] = { &k_distance, &k_lastMousePos, &k_leftMouseActive, &k_middleMouseActive, &k_rightMouseActive, &k_joystickT, &k_joystickR, &k_constraint, &k_constraintAxis, &k_active, &k_maya, &k_head, &k_roll, &k_pitch, &k_zoom, &k_translation };
    static int offsets[] = { 76, 80, 88, 89, 90, 92, 100, 108, 112, 116, 117, 120, 124, 128, 132, 136 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1.0f);
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = getCONSTRAINT_AXISMetaEnum;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(1);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(1.0f);
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

