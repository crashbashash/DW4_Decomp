namespace Gap {
namespace Bec {

igMetaObject *beShadow01Info::_Meta;
igMetaField *beShadow01Info::k_receiverNode;
igMetaField *beShadow01Info::k_casterNode;
igMetaField *beShadow01Info::k_projShadowShader;

igMetaObject *beShadow01Info::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beShadow01Info::retrieveVTablePointer()
{
    beShadow01Info temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beShadow01Info::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beShadow01Info::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNode::arkRegister, igProjectiveShadowShader::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beShadow01Info",
        sizeof(beShadow01Info),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beShadow01Info::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_receiverNode", "_casterNode", "_projShadowShader" };
    static igMetaField **enumStorage[] = { &k_receiverNode, &k_casterNode, &k_projShadowShader };
    static int offsets[] = { 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNode::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNode::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igProjectiveShadowShader::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

