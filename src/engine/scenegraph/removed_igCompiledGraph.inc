/* What the original's linker removed of classes whose other functions the game still has: their registration. See removed.inc.
 * The trace is the constructors and destructors of the pointers this class has, behind igCompressedAnimationSequenceQS.
 * The names of an error ("kNone") and of two fields that later classes share stand there too; only these two fields are written
 * here. */
namespace Gap {
namespace Sg {

igMetaEnum *igCompiledGraph::getigCompileErrorMetaEnum()
{
    static const char *names[] = { "kNone", "kNothingToCompile", "kVertexBlendMatrixListUnknownMatrixObject", "kShaderEncountered", "kNoOutputGenerated", "kSkinGraphEncountered" };
    static int values[] = { kNone, kNothingToCompile, kVertexBlendMatrixListUnknownMatrixObject, kShaderEncountered, kNoOutputGenerated, kSkinGraphEncountered };
    if (igCompileError_Meta == 0) {
        igCompileError_Meta = igMetaEnum::createMetaEnum("igCompileError", names, values, 6);
    }
    return igCompileError_Meta;
}

igMetaObject *igCompiledGraph::_Meta;

void *igCompiledGraph::retrieveVTablePointer()
{
    igCompiledGraph temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igCompiledGraph::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGroup::arkRegisterInternal, igGroup::getClassMeta, getClassMetaSafe,
                         "igCompiledGraph", sizeof(igCompiledGraph), retrieveVTablePointer, &arkRegisterInitialize, 0, 0);
}

void igCompiledGraph::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_xformInfoList", "_environmentShader2List" };
    static igMetaField **enumStorage[] = { &k_xformInfoList, &k_environmentShader2List };
    static int offsets[] = { 72, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igCompiledTransformList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igEnvironmentMapShader2List::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
