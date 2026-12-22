namespace Gap {
namespace Bec {

igMetaObject *beWeaponAttachData::_Meta;
igMetaField *beWeaponAttachData::k_boneSelectList;
igMetaField *beWeaponAttachData::k_appearanceListList;

beWeaponAttachData *beWeaponAttachData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beWeaponAttachData *)_Meta->createInstance(pool);
}

igMetaObject *beWeaponAttachData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeaponAttachData::retrieveVTablePointer()
{
    beWeaponAttachData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWeaponAttachData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWeaponAttachData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { Gap::Bec::igModelViewMatrixBoneSelectList::arkRegister, igAppearanceListList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beWeaponAttachData",
        sizeof(beWeaponAttachData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beWeaponAttachData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_boneSelectList", "_appearanceListList" };
    static igMetaField **enumStorage[] = { &k_boneSelectList, &k_appearanceListList };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = Gap::Bec::igModelViewMatrixBoneSelectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAppearanceListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

