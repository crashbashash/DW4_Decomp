namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlSkill::_Meta;
igMetaField *beNDMWStatusCtrlSkill::k_skillMenu;
igMetaField *beNDMWStatusCtrlSkill::k_shinkaCtrl;
igMetaField *beNDMWStatusCtrlSkill::k_skillList;

beNDMWStatusCtrlSkill *beNDMWStatusCtrlSkill::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlSkill *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusCtrlSkill::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlSkill::retrieveVTablePointer()
{
    beNDMWStatusCtrlSkill temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusCtrlSkill::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusCtrlSkill::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWShinkaCtrl::arkRegister, igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWListCtrl::arkRegisterInternal,
        beNDMWListCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusCtrlSkill",
        sizeof(beNDMWStatusCtrlSkill),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlSkill::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_skillMenu", "_shinkaCtrl", "_skillList" };
    static igMetaField **enumStorage[] = { &k_skillMenu, &k_shinkaCtrl, &k_skillList };
    static int offsets[] = { 96, 100, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWShinkaCtrl::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

