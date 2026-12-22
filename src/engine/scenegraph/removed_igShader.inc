/* What the original's linker removed of classes whose other functions the game still has: their registration. See removed.inc.
 * The trace is the destructors of its pointers to an igMatrix44fList and an igModelViewMatrixAttrList behind igShaderData.
 * The names of its fields and of igShader2's are in the game in this place too. */
namespace Gap {
namespace Sg {

igMetaObject *igShader::_Meta;

void *igShader::retrieveVTablePointer()
{
    igShader temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igShader::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGroup::arkRegisterInternal, igGroup::getClassMeta, getClassMetaSafe,
                         "igShader", sizeof(igShader), retrieveVTablePointer, &arkRegisterInitialize, 0, 0);
}

void igShader::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_attrLists", "_defaultPass", "_passInherit", "_transformList", "_mvmList", "_passMask", "_childMode" };
    static igMetaField **enumStorage[] = { &k_attrLists, &k_defaultPass, &k_passInherit, &k_transformList, &k_mvmList, &k_passMask, &k_childMode };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAttrListList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igMatrix44fList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igModelViewMatrixAttrList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igBitMask::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
