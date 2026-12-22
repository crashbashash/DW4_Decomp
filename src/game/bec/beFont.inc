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

beFont *beFont::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beFont *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beFont::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beFont::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beFont::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igAttrSet::arkRegister, Gap::Bec::beFontImageList::arkRegister, Gap::Bec::beFontGeomAttrPairList::arkRegister, Gap::Core::igIntList::arkRegister, Gap::Core::igFloatList::arkRegister, Gap::Core::igStringObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beFont",
        sizeof(beFont),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFont::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_root", "_fonts", "_fontIdx", "_gaPairList", "_lineFeedList", "_alignList", "_convertData", "_condition00", "_condition01", "_history" };
    static igMetaField **enumStorage[] = { &k_root, &k_fonts, &k_fontIdx, &k_gaPairList, &k_lineFeedList, &k_alignList, &k_convertData, &k_condition00, &k_condition01, &k_history };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56, 60, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igAttrSet::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beFontImageList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beFontGeomAttrPairList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Core::igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Core::igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

