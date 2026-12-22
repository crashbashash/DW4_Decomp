namespace Gap {
namespace Gfx {

igMetaObject *igPsx2VisualContext::_Meta;
igMetaField *igPsx2VisualContext::k_current;
igMetaField *igPsx2VisualContext::k_iContextOpen;
igMetaField *igPsx2VisualContext::k_pTexList;
igMetaField *igPsx2VisualContext::k_pClutList;
igMetaField *igPsx2VisualContext::k_pTexLoadedList;
igMetaField *igPsx2VisualContext::k_currentTex;
igMetaField *igPsx2VisualContext::k_iNextFreeTexID;
igMetaField *igPsx2VisualContext::k_currentCLUT;
igMetaField *igPsx2VisualContext::k_currentTextureFilter;
igMetaField *igPsx2VisualContext::k_currentTextureClampU;
igMetaField *igPsx2VisualContext::k_currentTextureClampV;
igMetaField *igPsx2VisualContext::k_currentTextureProjectiveState;
igMetaField *igPsx2VisualContext::k_texPageEnable;
igMetaField *igPsx2VisualContext::k_texStage;
igMetaField *igPsx2VisualContext::k_texEnable;
igMetaField *igPsx2VisualContext::k_texStageFunc;
igMetaField *igPsx2VisualContext::k_texCoordSource;
igMetaField *igPsx2VisualContext::k_texCoordIndex;
igMetaField *igPsx2VisualContext::k_texGenMat;
igMetaField *igPsx2VisualContext::k_iCLUT_I8;
igMetaField *igPsx2VisualContext::k_iCLUT_A8;
igMetaField *igPsx2VisualContext::k_iCLUT_IA16;
igMetaField *igPsx2VisualContext::k_iCLUT_IA8;
igMetaField *igPsx2VisualContext::k_pCLUT_I8;
igMetaField *igPsx2VisualContext::k_pCLUT_A8;
igMetaField *igPsx2VisualContext::k_pCLUT_IA16;
igMetaField *igPsx2VisualContext::k_pCLUT_IA8;
igMetaField *igPsx2VisualContext::k_pBufList;
igMetaField *igPsx2VisualContext::k_currentBuf;
igMetaField *igPsx2VisualContext::k_clearColor;
igMetaField *igPsx2VisualContext::k_clearDepth;
igMetaField *igPsx2VisualContext::k_uiClearColor;
igMetaField *igPsx2VisualContext::k_uiClearDepth;
igMetaField *igPsx2VisualContext::k_clearStencil;
igMetaField *igPsx2VisualContext::k_iDisplayWidth;
igMetaField *igPsx2VisualContext::k_iDisplayHeight;
igMetaField *igPsx2VisualContext::k_iViewportX;
igMetaField *igPsx2VisualContext::k_iViewportY;
igMetaField *igPsx2VisualContext::k_iViewportW;
igMetaField *igPsx2VisualContext::k_iViewportH;
igMetaField *igPsx2VisualContext::k_viewportNear;
igMetaField *igPsx2VisualContext::k_viewportFar;
igMetaField *igPsx2VisualContext::k_pVertexArray;
igMetaField *igPsx2VisualContext::k_pIndexArray;
igMetaField *igPsx2VisualContext::k_pStripLengthArray;
igMetaField *igPsx2VisualContext::k_vMask;
igMetaField *igPsx2VisualContext::k_currentColor;
igMetaField *igPsx2VisualContext::k_pDLists;
igMetaField *igPsx2VisualContext::k_currentDListHandle;
igMetaField *igPsx2VisualContext::k_dlistErrors;
igMetaField *igPsx2VisualContext::k_projMat;
igMetaField *igPsx2VisualContext::k_mvMat;
igMetaField *igPsx2VisualContext::k_texMat;
igMetaField *igPsx2VisualContext::k_texgenMat;
igMetaField *igPsx2VisualContext::k_blendMat0;
igMetaField *igPsx2VisualContext::k_blendMat1;
igMetaField *igPsx2VisualContext::k_blendMat2;
igMetaField *igPsx2VisualContext::k_blendMat3;
igMetaField *igPsx2VisualContext::k_invTransBlendMat0;
igMetaField *igPsx2VisualContext::k_invTransBlendMat1;
igMetaField *igPsx2VisualContext::k_invTransBlendMat2;
igMetaField *igPsx2VisualContext::k_invTransBlendMat3;
igMetaField *igPsx2VisualContext::k_bVertexBlendingEnabled;
igMetaField *igPsx2VisualContext::k_edgeAntiAliasEnable;
igMetaField *igPsx2VisualContext::k_alphaEnable;
igMetaField *igPsx2VisualContext::k_alphaFunc;
igMetaField *igPsx2VisualContext::k_alphaVal;
igMetaField *igPsx2VisualContext::k_bBlendingEnabled;
igMetaField *igPsx2VisualContext::k_blendSrcMode;
igMetaField *igPsx2VisualContext::k_blendDestMode;
igMetaField *igPsx2VisualContext::k_blendConst;
igMetaField *igPsx2VisualContext::k_clippingEnable;
igMetaField *igPsx2VisualContext::k_scissoringExt;
igMetaField *igPsx2VisualContext::k_scissorX;
igMetaField *igPsx2VisualContext::k_scissorY;
igMetaField *igPsx2VisualContext::k_scissorW;
igMetaField *igPsx2VisualContext::k_scissorH;
igMetaField *igPsx2VisualContext::k_colorMaskR;
igMetaField *igPsx2VisualContext::k_colorMaskG;
igMetaField *igPsx2VisualContext::k_colorMaskB;
igMetaField *igPsx2VisualContext::k_colorMaskA;
igMetaField *igPsx2VisualContext::k_shadingMode;
igMetaField *igPsx2VisualContext::k_stencilState;
igMetaField *igPsx2VisualContext::k_stencilRefVal;
igMetaField *igPsx2VisualContext::k_cullFaceEnable;
igMetaField *igPsx2VisualContext::k_cullFaceMode;
igMetaField *igPsx2VisualContext::k_bDepthWrite;
igMetaField *igPsx2VisualContext::k_depthTestEnable;
igMetaField *igPsx2VisualContext::k_depthTestFunc;
igMetaField *igPsx2VisualContext::k_depthWriteEnable;
igMetaField *igPsx2VisualContext::k_stencilFunc;
igMetaField *igPsx2VisualContext::k_renderMode;
igMetaField *igPsx2VisualContext::k_renderSides;
igMetaField *igPsx2VisualContext::k_fogEnable;
igMetaField *igPsx2VisualContext::k_fogDensity;
igMetaField *igPsx2VisualContext::k_fogMode;
igMetaField *igPsx2VisualContext::k_fogColor;
igMetaField *igPsx2VisualContext::k_fogNear;
igMetaField *igPsx2VisualContext::k_fogFar;
igMetaField *igPsx2VisualContext::k_pLightList;
igMetaField *igPsx2VisualContext::k_bLightingEnabled;
igMetaField *igPsx2VisualContext::k_currentMaterial;
igMetaField *igPsx2VisualContext::k_videoMode;
igMetaField *igPsx2VisualContext::k_bNormalizeNormalsState;
igMetaField *igPsx2VisualContext::k_matrixOptimizationEnable;
igMetaField *igPsx2VisualContext::k_statisticState;
igMetaField *igPsx2VisualContext::k_scaleToPower2Warning;
igMetaField *igPsx2VisualContext::k_mipmapMethodL;
igMetaField *igPsx2VisualContext::k_mipmapMethodK;
igMetaField *igPsx2VisualContext::k_mipmapL;
igMetaField *igPsx2VisualContext::k_mipmapK;
igMetaField *igPsx2VisualContext::k_renderlistMode;
igMetaField *igPsx2VisualContext::k_needsValidate;
igMetaField *igPsx2VisualContext::k_destAlphaTestState;
igMetaField *igPsx2VisualContext::k_destAlphaTestFunc;
igMetaField *igPsx2VisualContext::k_vertexProgramState;
igMetaField *igPsx2VisualContext::k_inverseTransposeCount;
igMetaField *igPsx2VisualContext::k_inverseTransposeNeedValidation;
igMetaField *igPsx2VisualContext::k_colorScalerState;
igMetaField *igPsx2VisualContext::k_colorScalerValue;
igMetaField *igPsx2VisualContext::k_textureMatrixState;
igMetaField *igPsx2VisualContext::k_colorClampState;
igMetaField *igPsx2VisualContext::k_materialSpecularState;
igMetaField *igPsx2VisualContext::k_bTextureColorComponent;
igMetaField *igPsx2VisualContext::k_bMultiPassNum;
igMetaField *igPsx2VisualContext::k_multiPassBlendState;
igMetaField *igPsx2VisualContext::k_multiPassBlendSrc;
igMetaField *igPsx2VisualContext::k_multiPassBlendDst;
igMetaField *igPsx2VisualContext::k_clutOptimization;
igMetaField *igPsx2VisualContext::k_maxStageNum;
igMetaField *igPsx2VisualContext::k_globalMinU;
igMetaField *igPsx2VisualContext::k_globalMinV;
igMetaField *igPsx2VisualContext::k_globalMaxU;
igMetaField *igPsx2VisualContext::k_globalMaxV;
igMetaField *igPsx2VisualContext::k_globalWrapState;
igMetaField *igPsx2VisualContext::k_globalWrapMode;
igMetaField *igPsx2VisualContext::k_textureStateFilter;
igMetaField *igPsx2VisualContext::k_textureMinFilter;
igMetaField *igPsx2VisualContext::k_textureMagFilter;
igMetaField *igPsx2VisualContext::k_pixelPipelineMode;
igMetaField *igPsx2VisualContext::k_clippingType;
igMetaField *igPsx2VisualContext::k_clearType;
igMetaField *igPsx2VisualContext::k_frameBufferTexture;
igMetaField *igPsx2VisualContext::k_alphaBlendingControl;
igMetaField *igPsx2VisualContext::k_alphaBlendingCorrection;
igMetaField *igPsx2VisualContext::k_ditherMatrix;
}
}

static const char *g_igPsx2VisualContext_clearrenderdestinationTypePsx2Names[] = {
    "IG_GFX_CLEARRENDERDESTINATION_ONE_PSX2", "IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2",
};

static int g_igPsx2VisualContext_clearrenderdestinationTypePsx2Values[] = {
    0, 1,
};

igMetaEnum *g_igPsx2VisualContext_clearrenderdestinationTypePsx2MetaEnum;

int IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2_GetMetaEnum(void) {
    if (g_igPsx2VisualContext_clearrenderdestinationTypePsx2MetaEnum == 0) {
        g_igPsx2VisualContext_clearrenderdestinationTypePsx2MetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2", g_igPsx2VisualContext_clearrenderdestinationTypePsx2Names, g_igPsx2VisualContext_clearrenderdestinationTypePsx2Values, 2);
    }
    return (int)g_igPsx2VisualContext_clearrenderdestinationTypePsx2MetaEnum;
}

static const char *g_igPsx2VisualContext_clippingTypePsx2Names[] = {
    "IG_GFX_CLIPPING_TYPE_FULL_PSX2", "IG_GFX_CLIPPING_TYPE_GUARDBAND_PSX2",
};

static int g_igPsx2VisualContext_clippingTypePsx2Values[] = {
    0, 1,
};

igMetaEnum *g_igPsx2VisualContext_clippingTypePsx2MetaEnum;

int IG_GFX_CLIPPING_TYPE_PSX2_GetMetaEnum(void) {
    if (g_igPsx2VisualContext_clippingTypePsx2MetaEnum == 0) {
        g_igPsx2VisualContext_clippingTypePsx2MetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("IG_GFX_CLIPPING_TYPE_PSX2", g_igPsx2VisualContext_clippingTypePsx2Names, g_igPsx2VisualContext_clippingTypePsx2Values, 2);
    }
    return (int)g_igPsx2VisualContext_clippingTypePsx2MetaEnum;
}

namespace Gap {
namespace Gfx {

igMetaObject *igPsx2VisualContext::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPsx2VisualContext::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2VisualContext::retrieveVTablePointer()
{
    igPsx2VisualContext temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2VisualContext::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2VisualContext::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, Gap::Gfx::igPsx2VertexArray1_1::arkRegister, Gap::Gfx::igIndexArray::arkRegister, Gap::Gfx::igPrimLengthArray::arkRegister, Gap::Utils::igMatrixStack::arkRegister, Gap::Gfx::igPsx2ScissorExt::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igVisualContext::arkRegisterInternal,
        Gap::Gfx::igVisualContext::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2VisualContext",
        sizeof(igPsx2VisualContext),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

static int g_igPsx2VisualContext_alphaFuncDefault = 6;
static int g_igPsx2VisualContext_stencilFuncDefault = 2;
static int g_igPsx2VisualContext_mipmapMethodLDefault = 1;
static int g_igPsx2VisualContext_mipmapMethodKDefault = 1;
static int g_igPsx2VisualContext_destAlphaTestFuncDefault = 1;
static int g_igPsx2VisualContext_colorScalerStateDefault = 1;
static int g_igPsx2VisualContext_clearTypeDefault = 1;

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec4fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec4fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec4fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_current", "_iContextOpen", "_pTexList", "_pClutList", "_pTexLoadedList", "_currentTex", "_iNextFreeTexID", "_currentCLUT", "_currentTextureFilter", "_currentTextureClampU", "_currentTextureClampV", "_currentTextureProjectiveState", "_texPageEnable", "_texStage", "_texEnable", "_texStageFunc", "_texCoordSource", "_texCoordIndex", "_texGenMat", "_iCLUT_I8", "_iCLUT_A8", "_iCLUT_IA16", "_iCLUT_IA8", "_pCLUT_I8", "_pCLUT_A8", "_pCLUT_IA16", "_pCLUT_IA8", "_pBufList", "_currentBuf", "_clearColor", "_clearDepth", "_uiClearColor", "_uiClearDepth", "_clearStencil", "_iDisplayWidth", "_iDisplayHeight", "_iViewportX", "_iViewportY", "_iViewportW", "_iViewportH", "_viewportNear", "_viewportFar", "_pVertexArray", "_pIndexArray", "_pStripLengthArray", "_vMask", "_currentColor", "_pDLists", "_currentDListHandle", "_dlistErrors", "_projMat", "_mvMat", "_texMat", "_texgenMat", "_blendMat0", "_blendMat1", "_blendMat2", "_blendMat3", "_invTransBlendMat0", "_invTransBlendMat1", "_invTransBlendMat2", "_invTransBlendMat3", "_bVertexBlendingEnabled", "_edgeAntiAliasEnable", "_alphaEnable", "_alphaFunc", "_alphaVal", "_bBlendingEnabled", "_blendSrcMode", "_blendDestMode", "_blendConst", "_clippingEnable", "_scissoringExt", "_scissorX", "_scissorY", "_scissorW", "_scissorH", "_colorMaskR", "_colorMaskG", "_colorMaskB", "_colorMaskA", "_shadingMode", "_stencilState", "_stencilRefVal", "_cullFaceEnable", "_cullFaceMode", "_bDepthWrite", "_depthTestEnable", "_depthTestFunc", "_depthWriteEnable", "_stencilFunc", "_renderMode", "_renderSides", "_fogEnable", "_fogDensity", "_fogMode", "_fogColor", "_fogNear", "_fogFar", "_pLightList", "_bLightingEnabled", "_currentMaterial", "_videoMode", "_bNormalizeNormalsState", "_matrixOptimizationEnable", "_statisticState", "_scaleToPower2Warning", "_mipmapMethodL", "_mipmapMethodK", "_mipmapL", "_mipmapK", "_renderlistMode", "_needsValidate", "_destAlphaTestState", "_destAlphaTestFunc", "_vertexProgramState", "_inverseTransposeCount", "_inverseTransposeNeedValidation", "_colorScalerState", "_colorScalerValue", "_textureMatrixState", "_colorClampState", "_materialSpecularState", "_bTextureColorComponent", "_bMultiPassNum", "_multiPassBlendState", "_multiPassBlendSrc", "_multiPassBlendDst", "_clutOptimization", "_maxStageNum", "_globalMinU", "_globalMinV", "_globalMaxU", "_globalMaxV", "_globalWrapState", "_globalWrapMode", "_textureStateFilter", "_textureMinFilter", "_textureMagFilter", "_pixelPipelineMode", "_clippingType", "_clearType", "_frameBufferTexture", "_alphaBlendingControl", "_alphaBlendingCorrection", "_ditherMatrix" };
    static igMetaField **enumStorage[] = { &k_current, &k_iContextOpen, &k_pTexList, &k_pClutList, &k_pTexLoadedList, &k_currentTex, &k_iNextFreeTexID, &k_currentCLUT, &k_currentTextureFilter, &k_currentTextureClampU, &k_currentTextureClampV, &k_currentTextureProjectiveState, &k_texPageEnable, &k_texStage, &k_texEnable, &k_texStageFunc, &k_texCoordSource, &k_texCoordIndex, &k_texGenMat, &k_iCLUT_I8, &k_iCLUT_A8, &k_iCLUT_IA16, &k_iCLUT_IA8, &k_pCLUT_I8, &k_pCLUT_A8, &k_pCLUT_IA16, &k_pCLUT_IA8, &k_pBufList, &k_currentBuf, &k_clearColor, &k_clearDepth, &k_uiClearColor, &k_uiClearDepth, &k_clearStencil, &k_iDisplayWidth, &k_iDisplayHeight, &k_iViewportX, &k_iViewportY, &k_iViewportW, &k_iViewportH, &k_viewportNear, &k_viewportFar, &k_pVertexArray, &k_pIndexArray, &k_pStripLengthArray, &k_vMask, &k_currentColor, &k_pDLists, &k_currentDListHandle, &k_dlistErrors, &k_projMat, &k_mvMat, &k_texMat, &k_texgenMat, &k_blendMat0, &k_blendMat1, &k_blendMat2, &k_blendMat3, &k_invTransBlendMat0, &k_invTransBlendMat1, &k_invTransBlendMat2, &k_invTransBlendMat3, &k_bVertexBlendingEnabled, &k_edgeAntiAliasEnable, &k_alphaEnable, &k_alphaFunc, &k_alphaVal, &k_bBlendingEnabled, &k_blendSrcMode, &k_blendDestMode, &k_blendConst, &k_clippingEnable, &k_scissoringExt, &k_scissorX, &k_scissorY, &k_scissorW, &k_scissorH, &k_colorMaskR, &k_colorMaskG, &k_colorMaskB, &k_colorMaskA, &k_shadingMode, &k_stencilState, &k_stencilRefVal, &k_cullFaceEnable, &k_cullFaceMode, &k_bDepthWrite, &k_depthTestEnable, &k_depthTestFunc, &k_depthWriteEnable, &k_stencilFunc, &k_renderMode, &k_renderSides, &k_fogEnable, &k_fogDensity, &k_fogMode, &k_fogColor, &k_fogNear, &k_fogFar, &k_pLightList, &k_bLightingEnabled, &k_currentMaterial, &k_videoMode, &k_bNormalizeNormalsState, &k_matrixOptimizationEnable, &k_statisticState, &k_scaleToPower2Warning, &k_mipmapMethodL, &k_mipmapMethodK, &k_mipmapL, &k_mipmapK, &k_renderlistMode, &k_needsValidate, &k_destAlphaTestState, &k_destAlphaTestFunc, &k_vertexProgramState, &k_inverseTransposeCount, &k_inverseTransposeNeedValidation, &k_colorScalerState, &k_colorScalerValue, &k_textureMatrixState, &k_colorClampState, &k_materialSpecularState, &k_bTextureColorComponent, &k_bMultiPassNum, &k_multiPassBlendState, &k_multiPassBlendSrc, &k_multiPassBlendDst, &k_clutOptimization, &k_maxStageNum, &k_globalMinU, &k_globalMinV, &k_globalMaxU, &k_globalMaxV, &k_globalWrapState, &k_globalWrapMode, &k_textureStateFilter, &k_textureMinFilter, &k_textureMagFilter, &k_pixelPipelineMode, &k_clippingType, &k_clearType, &k_frameBufferTexture, &k_alphaBlendingControl, &k_alphaBlendingCorrection, &k_ditherMatrix };
    static int offsets[] = { 321, 322, 324, 328, 332, 336, 340, 344, 348, 412, 476, 540, 556, 560, 564, 580, 644, 708, 772, 836, 840, 844, 848, 852, 856, 860, 864, 868, 872, 876, 892, 896, 900, 904, 908, 912, 916, 920, 924, 928, 932, 936, 940, 944, 948, 952, 956, 960, 964, 968, 972, 976, 980, 984, 988, 992, 996, 1000, 1004, 1008, 1012, 1016, 1020, 1021, 1022, 1024, 1028, 1032, 1036, 1100, 1164, 1228, 1232, 1236, 1240, 1244, 1248, 1252, 1253, 1254, 1255, 1256, 1260, 1264, 1268, 1272, 1276, 1277, 1280, 1284, 1288, 1292, 1296, 1300, 1304, 1308, 1312, 1328, 1332, 1336, 1340, 1344, 1348, 1372, 1373, 1376, 1380, 1384, 1388, 1392, 1396, 1400, 1404, 1408, 1412, 1416, 1420, 1424, 1428, 1432, 1448, 1449, 1450, 320, 1452, 1456, 1460, 1464, 1468, 1472, 1476, 1480, 1484, 1488, 1492, 1496, 1500, 1504, 1508, 1512, 1516, 1520, 1524, 1536, 1537, 1544 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 146);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->setDefault(-1);
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_num = 16;
        metaField->setDefault(-1);
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_num = 16;
        metaField->setDefault(-1);
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_num = 16;
        metaField->setDefault(-1);
    }
    {
        igBoolArrayMetaField *metaField = (igBoolArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_num = 16;
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(1);
    }
    {
        igBoolArrayMetaField *metaField = (igBoolArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->_num = 16;
    }
    {
        igEnumArrayMetaField *metaField = (igEnumArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_num = 16;
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumArrayMetaField *metaField = (igEnumArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->_num = 16;
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_num = 16;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 20);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 22);
        metaField->setDefault(-1);
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 23);
        metaField->_memType = (int)Gap::Core::igIntMetaField::getMetaField();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 24);
        metaField->_memType = (int)Gap::Core::igIntMetaField::getMetaField();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 25);
        metaField->_memType = (int)Gap::Core::igIntMetaField::getMetaField();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 26);
        metaField->_memType = (int)Gap::Core::igIntMetaField::getMetaField();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 28);
        metaField->setDefault(-1);
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 29);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 0.0f));
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 30);
        metaField->setDefault(1.0f);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 38);
        metaField->setDefault(640);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 39);
        metaField->setDefault(448);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 40);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 41);
        metaField->setDefault(1.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 42);
        metaField->_metaObject = (int)Gap::Gfx::igPsx2VertexArray1_1::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 43);
        metaField->_metaObject = (int)Gap::Gfx::igIndexArray::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 44);
        metaField->_metaObject = (int)Gap::Gfx::igPrimLengthArray::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 48);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 50);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 51);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 52);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 53);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 54);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 55);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 56);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 57);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 58);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 59);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 60);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 61);
        metaField->_metaObject = (int)Gap::Utils::igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 65);
        metaField->setDefault(6);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumArrayMetaField *metaField = (igEnumArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 68);
        metaField->_num = 16;
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumArrayMetaField *metaField = (igEnumArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 69);
        metaField->_num = 16;
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 70);
        metaField->_num = 16;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 72);
        metaField->_metaObject = (int)Gap::Gfx::igPsx2ScissorExt::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 75);
        metaField->setDefault(640);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 76);
        metaField->setDefault(448);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 77);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 78);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 79);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 80);
        metaField->setDefault(1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 81);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 82);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 85);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 86);
        metaField->setDefault(1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 88);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 90);
        metaField->setDefault(2);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_STENCIL_FUNCTION_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 91);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 92);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 95);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 96);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 0.0f));
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 97);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 98);
        metaField->setDefault(10000.0f);
    }
    {
        igStructMetaField *metaField = (igStructMetaField *)igMetaObject_GetFieldAt(metaObject, start + 102);
        metaField->_size = 24;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 105);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 106);
        metaField->setDefault(1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 107);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 108);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 111);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 114);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 118);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 119);
        metaField->setDefault(igVec4f(0.5019607543945312f, 0.5019607543945312f, 0.5019607543945312f, 1.0f));
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 121);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 122);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 123);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 124);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 125);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 126);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 127);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 128);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 129);
        metaField->setDefault(16);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 130);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 131);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 132);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 133);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 134);
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 135);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_TEXTURE_WRAP_GetMetaEnum;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 136);
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 137);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_TEXTURE_FILTER_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 138);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_TEXTURE_FILTER_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 139);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PIXEL_PIPELINE_MODE_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 140);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_CLIPPING_TYPE_PSX2_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 141);
        metaField->setDefault(1);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2_GetMetaEnum;
    }
    {
        igUnsignedIntArrayMetaField *metaField = (igUnsignedIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 142);
        metaField->_num = 3;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 143);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 144);
        metaField->_persistent = 0;
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 145);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Gfx::igVisualContext::getClassMetaSafe;
}
}
}
