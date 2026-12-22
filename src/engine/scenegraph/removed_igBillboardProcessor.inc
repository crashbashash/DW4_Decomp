/* See removed.inc. The original has the names of two fields, "_axis" and "_origin", between igBitMask and igBillboard, which shares
 * them. In the GameCube and the Xbox version this class stands there, with both. */
namespace Gap {
namespace Sg {

class igBillboardProcessor : public igShaderProcessor {
public:
    IG_OBJECT_DEFINE(igBillboardProcessor)
    char _unknown8[4];
    igVec3f _axis;                                                             /* +12 */
    igVec3f _origin;                                                           /* +24 */
    static igMetaField *k_axis;
    static igMetaField *k_origin;
};

void *igBillboardProcessor::retrieveVTablePointer()
{
    igBillboardProcessor temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igBillboardProcessor::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igShaderProcessor::arkRegisterInternal, igShaderProcessor::getClassMeta, getClassMetaSafe,
                         "igBillboardProcessor", sizeof(igBillboardProcessor), retrieveVTablePointer, &arkRegisterInitialize, 0, 0);
}

void igBillboardProcessor::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_axis", "_origin" };
    static igMetaField **enumStorage[] = { &k_axis, &k_origin };
    static int offsets[] = { 12, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
