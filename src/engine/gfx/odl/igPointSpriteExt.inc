igMetaEnum *IG_GFX_SPRITE_TYPE_GetMetaEnum(void) {
    if (g_igPrimLengthArray_spriteTypeMetaEnum == 0) {
        g_igPrimLengthArray_spriteTypeMetaEnum = igMetaEnum::createMetaEnum("IG_GFX_SPRITE_TYPE", g_igPrimLengthArray_spriteTypeNames, g_igPrimLengthArray_spriteTypeValues, 2);
    }
    return g_igPrimLengthArray_spriteTypeMetaEnum;
}

namespace Gap {
namespace Gfx {

igMetaObject *igPointSpriteExt::_Meta;
igMetaField *igPointSpriteExt::k_context;
igMetaField *igPointSpriteExt::k_vertexArray;
igMetaField *igPointSpriteExt::k_spriteSize;
igMetaField *igPointSpriteExt::k_inSpriteMode;
igMetaField *igPointSpriteExt::k_spriteSizeSpace;
igMetaField *igPointSpriteExt::k_previousModelview;
igMetaField *igPointSpriteExt::k_previousProjection;
igMetaField *igPointSpriteExt::k_orthoMatrix;
igMetaField *igPointSpriteExt::k_modelviewMatrix;
igMetaField *igPointSpriteExt::k_modelviewMatrixFrustum;
igMetaField *igPointSpriteExt::k_currentWindowWidth;
igMetaField *igPointSpriteExt::k_currentWindowHeight;
igMetaField *igPointSpriteExt::k_frustumLeft;
igMetaField *igPointSpriteExt::k_frustumRight;
igMetaField *igPointSpriteExt::k_frustumBottom;
igMetaField *igPointSpriteExt::k_frustumTop;
igMetaField *igPointSpriteExt::k_frustumNear;
igMetaField *igPointSpriteExt::k_frustumFar;
}
}

static const char *g_igPointSpriteExt_spriteSizeSpaceNames[] = {
    "IG_GFX_SPRITE_SIZE_WORLD_COORDINATE", "IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE",
};

static int g_igPointSpriteExt_spriteSizeSpaceValues[] = {
    0, 1,
};

igMetaEnum *g_igPointSpriteExt_spriteSizeSpaceMetaEnum;

igMetaEnum *IG_GFX_SPRITE_SIZE_SPACE_GetMetaEnum(void) {
    if (g_igPointSpriteExt_spriteSizeSpaceMetaEnum == 0) {
        g_igPointSpriteExt_spriteSizeSpaceMetaEnum = igMetaEnum::createMetaEnum("IG_GFX_SPRITE_SIZE_SPACE", g_igPointSpriteExt_spriteSizeSpaceNames, g_igPointSpriteExt_spriteSizeSpaceValues, 2);
    }
    return g_igPointSpriteExt_spriteSizeSpaceMetaEnum;
}

namespace Gap {
namespace Gfx {

igMetaObject *igPointSpriteExt::getClassTypeLazy() {
    if (_Meta == 0) {
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    }
    return _Meta;
}

igMetaObject *igPointSpriteExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPointSpriteExt::retrieveVTablePointer()
{
    igPointSpriteExt temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPointSpriteExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPointSpriteExt::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, igVertexArray::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igPointSpriteExt",
        sizeof(igPointSpriteExt),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPointSpriteExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_vertexArray", "_spriteSize", "_inSpriteMode", "_spriteSizeSpace", "_previousModelview", "_previousProjection", "_orthoMatrix", "_modelviewMatrix", "_modelviewMatrixFrustum", "_currentWindowWidth", "_currentWindowHeight", "_frustumLeft", "_frustumRight", "_frustumBottom", "_frustumTop", "_frustumNear", "_frustumFar" };
    static igMetaField **enumStorage[] = { &k_context, &k_vertexArray, &k_spriteSize, &k_inSpriteMode, &k_spriteSizeSpace, &k_previousModelview, &k_previousProjection, &k_orthoMatrix, &k_modelviewMatrix, &k_modelviewMatrixFrustum, &k_currentWindowWidth, &k_currentWindowHeight, &k_frustumLeft, &k_frustumRight, &k_frustumBottom, &k_frustumTop, &k_frustumNear, &k_frustumFar };
    static int offsets[] = { 20, 24, 28, 32, 36, 40, 104, 168, 232, 296, 360, 364, 368, 372, 376, 380, 384, 388 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 18);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igVertexArray::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1.0f);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        metaField->_getMetaEnumFunction = IG_GFX_SPRITE_SIZE_SPACE_GetMetaEnum;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2PointSpriteExt::getClassMetaSafe;
}
}
}
