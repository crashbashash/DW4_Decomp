namespace Gap {
namespace Bec {

igMetaObject *beFont::_Meta;
igMetaField *beFont::k_root;
igMetaField *beFont::k_fonts;
igMetaField *beFont::k_fontIdx;
igMetaField *beFont::k_gaPairList;
igMetaField *beFont::k_lineFeedList;
igMetaField *beFont::k_alignList;
igMetaField *beFont::k_convertData;
igMetaField *beFont::k_condition00;
igMetaField *beFont::k_condition01;
igMetaField *beFont::k_history;

beFont *beFont::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beFont *)_Meta->createInstance(pool);
}

igMetaObject *beFont::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beFont::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFont::retrieveVTablePointer()
{
    beFont temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beFont::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFont::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrSet::arkRegister, beFontImageList::arkRegister, beFontGeomAttrPairList::arkRegister, igIntList::arkRegister, igFloatList::arkRegister, igStringObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beFont",
        sizeof(beFont),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFont::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_root", "_fonts", "_fontIdx", "_gaPairList", "_lineFeedList", "_alignList", "_convertData", "_condition00", "_condition01", "_history" };
    static igMetaField **enumStorage[] = { &k_root, &k_fonts, &k_fontIdx, &k_gaPairList, &k_lineFeedList, &k_alignList, &k_convertData, &k_condition00, &k_condition01, &k_history };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56, 60, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAttrSet::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beFontImageList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beFontGeomAttrPairList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

