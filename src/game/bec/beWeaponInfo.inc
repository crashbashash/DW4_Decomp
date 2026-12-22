namespace Gap {
namespace Bec {

igMetaObject *beWeaponInfo::_Meta;
igMetaField *beWeaponInfo::k_nodeList;
igMetaField *beWeaponInfo::k_boneNameList;
igMetaField *beWeaponInfo::k_seqDataList;

igMetaObject *beWeaponInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeaponInfo::retrieveVTablePointer()
{
    beWeaponInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beWeaponInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWeaponInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNodeList::arkRegister, igNamedObjectList::arkRegister, beWeaponSeqDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beWeaponInfo",
        sizeof(beWeaponInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Bec {

void beWeaponInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_nodeList", "_boneNameList", "_seqDataList" };
    static igMetaField **enumStorage[] = { &k_nodeList, &k_boneNameList, &k_seqDataList };
    static int offsets[] = { 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beWeaponSeqDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

