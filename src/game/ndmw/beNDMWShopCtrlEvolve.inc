namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlEvolve::_Meta;
igMetaField *beNDMWShopCtrlEvolve::k_shinkaCtrl;

beNDMWShopCtrlEvolve *beNDMWShopCtrlEvolve::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlEvolve *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrlEvolve::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlEvolve::retrieveVTablePointer()
{
    beNDMWShopCtrlEvolve temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWShopCtrlEvolve::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlEvolve::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWShinkaCtrl::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWListCtrl::arkRegisterInternal,
        beNDMWListCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlEvolve",
        sizeof(beNDMWShopCtrlEvolve),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlEvolve::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_shinkaCtrl" };
    static igMetaField **enumStorage[] = { &k_shinkaCtrl };
    static int offsets[] = { 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWShinkaCtrl::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

