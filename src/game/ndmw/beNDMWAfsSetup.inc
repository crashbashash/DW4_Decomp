namespace Gap {
namespace Bec {

igMetaObject *beNDMWAfsSetup::_Meta;
igMetaField *beNDMWAfsSetup::k_infoList;
igMetaField *beNDMWAfsSetup::k_customMenu;
igMetaField *beNDMWAfsSetup::k_subMenu;
igMetaField *beNDMWAfsSetup::k_subMenuHolder;

beNDMWAfsSetup *beNDMWAfsSetup::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWAfsSetup *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWAfsSetup::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWAfsSetup::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWAfsSetup::retrieveVTablePointer()
{
    beNDMWAfsSetup temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWAfsSetup::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWAfsSetup::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInfoList::arkRegister, igBoxComponent::arkRegister, igGuiComponent::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWAfsSetup",
        sizeof(beNDMWAfsSetup),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWAfsSetup::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoList", "_customMenu", "_subMenu", "_subMenuHolder" };
    static igMetaField **enumStorage[] = { &k_infoList, &k_customMenu, &k_subMenu, &k_subMenuHolder };
    static int offsets[] = { 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

