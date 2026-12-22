static const char *g_igAnimationModifier_modifierTypeNames[] = {
    "kPre", "kPost", "kOverride", "kOverrideOrientation",
};

static int g_igAnimationModifier_modifierTypeValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Sg {

igMetaEnum *igAnimationModifier::ModifierType_Meta;

igMetaEnum *igAnimationModifier::getModifierTypeMetaEnum() {
    if (ModifierType_Meta == 0) {
        ModifierType_Meta = igMetaEnum::createMetaEnum("ModifierType", g_igAnimationModifier_modifierTypeNames, g_igAnimationModifier_modifierTypeValues, 4);
    }
    return ModifierType_Meta;
}

igMetaObject *igAnimationModifier::_Meta;
igMetaField *igAnimationModifier::k_boneIndex;
igMetaField *igAnimationModifier::k_transform;
igMetaField *igAnimationModifier::k_type;

igMetaObject *igAnimationModifier::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationModifier::retrieveVTablePointer()
{
    igAnimationModifier temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Sg {

void igAnimationModifier::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationModifier::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationModifier",
        sizeof(igAnimationModifier),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationModifier::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_boneIndex", "_transform", "_type" };
    static igMetaField **enumStorage[] = { &k_boneIndex, &k_transform, &k_type };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTransform::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(2);
        metaField->_getMetaEnumFunction = igAnimationModifier::getModifierTypeMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
