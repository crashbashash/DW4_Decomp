namespace Gap {
namespace Insight {

igMetaObject *igMessageFilter::_Meta;
igMetaField *igMessageFilter::k_msgType;
igMetaField *igMessageFilter::k_receivers;

igMessageFilter *igMessageFilter::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMessageFilter *)_Meta->createInstance(pool);
}

/* The kit defines this in the class body; igMessage is declared after igMessageFilter in reflected.h, whose
 * inline bodies need it complete, so it is defined here (retail's copy is this unit's). */
int igMessageFilter::acceptMessage(igMessage *msg)
{
    return msg->isOfType(_msgType);
}

igMetaObject *igMessageFilter::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageFilter::retrieveVTablePointer()
{
    igMessageFilter temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessageFilter::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageFilter::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, igMessageReceiverList::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMessageFilter",
        sizeof(igMessageFilter),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMessageFilter::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_msgType", "_receivers" };
    static igMetaField **enumStorage[] = { &k_msgType, &k_receivers };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMessageReceiverList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
