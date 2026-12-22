#ifndef DW4_GFX_IGPSX2VISUALCONTEXT_H
#define DW4_GFX_IGPSX2VISUALCONTEXT_H

#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igMatrixStack.h"
#include "dw4/gfx/igIndexArray.h"
#include "dw4/gfx/igPrimLengthArray.h"
#include "dw4/gfx/igPsx2VertexArray1_1.h"
#include "dw4/gfx/igVertexComponentFilter.h"
#include "dw4/gfx/igVisualContextTypes.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/maths/igMatrix44f.h"

/* The stack setMatrixPsx2 and getMatrixPsx2 know beside those of IG_GFX_MATRIX_STACK: what turns a normal or position into a
 * texture coordinate. */
enum {
    MATRIX_STACK_TEXGEN = 14
};

/* How a draw blends its vertices, and whether the display list it was compiled into can still be used. */
enum {
    BLEND_STATE_NONE = 0,
    BLEND_STATE_SOFTWARE = 1,       /* the CPU blends them, into arrays of their own */
    BLEND_STATE_VU1 = 2,
    BLEND_STATE_RECOMPILE = 3       /* the list was compiled for another state */
};

/* What the VU1 programs blend with at most. */
#define VU1_BLEND_WEIGHTS 4
#define VU1_BLEND_MATRICES 120

/* The primitive the PS2 context draws sprites as, beside the IG_GFX_DRAW kinds. */
#define DRAW_SPRITES 0x1000

/* The user ID of the vertex data the software blend writes, and the component index its source moves to. */
#define SOFTWARE_BLEND_DATA 0x7734

class igVec3f;
struct P2Texture;
struct StatisticsCapture;
struct igPsx2ClutRecord;
struct igPsx2RenderDestination;
struct igPsx2RenderList;
struct igPsx2TextureRecord;
struct igRenderDestinationFormat;
struct p2Light;
struct p2Material;
template <class T> struct igPsx2HandlePool;
namespace Gap {
namespace Gfx {
/* Draws on the PlayStation 2, through the p2 renderer. 1560 bytes. */
class igPsx2VisualContext : public igVisualContext {
public:
    bool _bTextureColorComponent;                  /* +320 */
    bool _current;                                 /* +321 */
    bool _iContextOpen;                            /* +322 */
    char _pad323[1];
    igPsx2HandlePool<igPsx2TextureRecord> *_pTexList; /* +324 */
    igPsx2HandlePool<igPsx2ClutRecord> *_pClutList; /* +328 */
    igSmartPointer<igIntList> _pTexLoadedList;     /* +332 */
    int _currentTex;                               /* +336 */
    int _iNextFreeTexID;                           /* +340 */
    int _currentCLUT;                              /* +344 */
    int _currentTextureFilter[16];                 /* +348 */
    int _currentTextureClampU[16];                 /* +412 */
    int _currentTextureClampV[16];                 /* +476 */
    bool _currentTextureProjectiveState[16];       /* +540 */
    bool _texPageEnable;                           /* +556 */
    char _pad557[3];
    int _texStage;                                 /* +560 */
    bool _texEnable[16];                           /* +564 */
    IG_GFX_TEXTURE_FUNCTION _texStageFunc[16];     /* +580 */
    IG_GFX_TEXTURE_COORD_SOURCE _texCoordSource[16]; /* +644 */
    int _texCoordIndex[16];                        /* +708 */
    igMatrix44f _texGenMat;                        /* +772 */
    int _iCLUT_I8;                                 /* +836 */
    int _iCLUT_A8;                                 /* +840 */
    int _iCLUT_IA16;                               /* +844 */
    int _iCLUT_IA8;                                /* +848 */
    int *_pCLUT_I8;                                /* +852 */
    int *_pCLUT_A8;                                /* +856 */
    int *_pCLUT_IA16;                              /* +860 */
    int *_pCLUT_IA8;                               /* +864 */
    igPsx2HandlePool<igPsx2RenderDestination> *_pBufList; /* +868 */
    int _currentBuf;                               /* +872 */
    igVec4f _clearColor;                           /* +876 */
    float _clearDepth;                             /* +892 */
    unsigned int _uiClearColor;                    /* +896 */
    unsigned int _uiClearDepth;                    /* +900 */
    unsigned int _clearStencil;                    /* +904 */
    int _iDisplayWidth;                            /* +908 */
    int _iDisplayHeight;                           /* +912 */
    int _iViewportX;                               /* +916 */
    int _iViewportY;                               /* +920 */
    int _iViewportW;                               /* +924 */
    int _iViewportH;                               /* +928 */
    float _viewportNear;                           /* +932 */
    float _viewportFar;                            /* +936 */
    igSmartPointer<igPsx2VertexArray1_1> _pVertexArray; /* +940 */
    igSmartPointer<igIndexArray> _pIndexArray;     /* +944 */
    igSmartPointer<igPrimLengthArray> _pStripLengthArray; /* +948 */
    unsigned int _vMask;                           /* +952 */
    unsigned int _currentColor;                    /* +956 */
    igPsx2HandlePool<igPsx2RenderList *> *_pDLists; /* +960 */
    int _currentDListHandle;                       /* +964 */
    bool _dlistErrors;                             /* +968 */
    char _pad969[3];
    igSmartPointer<igMatrixStack> _projMat;        /* +972 */
    igSmartPointer<igMatrixStack> _mvMat;          /* +976 */
    igSmartPointer<igMatrixStack> _texMat;         /* +980 */
    igSmartPointer<igMatrixStack> _texgenMat;      /* +984 */
    igSmartPointer<igMatrixStack> _blendMat0;      /* +988 */
    igSmartPointer<igMatrixStack> _blendMat1;      /* +992 */
    igSmartPointer<igMatrixStack> _blendMat2;      /* +996 */
    igSmartPointer<igMatrixStack> _blendMat3;      /* +1000 */
    igSmartPointer<igMatrixStack> _invTransBlendMat0; /* +1004 */
    igSmartPointer<igMatrixStack> _invTransBlendMat1; /* +1008 */
    igSmartPointer<igMatrixStack> _invTransBlendMat2; /* +1012 */
    igSmartPointer<igMatrixStack> _invTransBlendMat3; /* +1016 */
    bool _bVertexBlendingEnabled;                  /* +1020 */
    bool _edgeAntiAliasEnable;                     /* +1021 */
    bool _alphaEnable;                             /* +1022 */
    char _pad1023[1];
    IG_GFX_ALPHA_FUNCTION _alphaFunc;              /* +1024 */
    float _alphaVal;                               /* +1028 */
    bool _bBlendingEnabled;                        /* +1032 */
    char _pad1033[3];
    IG_GFX_BLENDING_FUNCTION _blendSrcMode[16];    /* +1036 */
    IG_GFX_BLENDING_FUNCTION _blendDestMode[16];   /* +1100 */
    int _blendConst[16];                           /* +1164 */
    bool _clippingEnable;                          /* +1228 */
    char _pad1229[3];
    igPsx2ScissorExt *_scissoringExt;              /* +1232 */
    int _scissorX;                                 /* +1236 */
    int _scissorY;                                 /* +1240 */
    int _scissorW;                                 /* +1244 */
    int _scissorH;                                 /* +1248 */
    bool _colorMaskR;                              /* +1252 */
    bool _colorMaskG;                              /* +1253 */
    bool _colorMaskB;                              /* +1254 */
    bool _colorMaskA;                              /* +1255 */
    IG_GFX_SHADING_MODE _shadingMode;              /* +1256 */
    int _stencilState;                             /* +1260 */
    int _stencilRefVal;                            /* +1264 */
    bool _cullFaceEnable;                          /* +1268 */
    char _pad1269[3];
    IG_GFX_CULL_FACE_MODE _cullFaceMode;           /* +1272 */
    bool _bDepthWrite;                             /* +1276 */
    bool _depthTestEnable;                         /* +1277 */
    char _pad1278[2];
    IG_GFX_DEPTH_TEST_FUNCTION _depthTestFunc;     /* +1280 */
    bool _depthWriteEnable;                        /* +1284 */
    char _pad1285[3];
    IG_GFX_STENCIL_FUNCTION _stencilFunc;          /* +1288 */
    IG_GFX_RENDER_MODE _renderMode;                /* +1292 */
    int _renderSides;                              /* +1296, an IG_GFX_RENDER_SIDE */
    bool _fogEnable;                               /* +1300 */
    char _pad1301[3];
    float _fogDensity;                             /* +1304 */
    IG_GFX_FOG_MODE _fogMode;                      /* +1308 */
    igVec4f _fogColor;                             /* +1312 */
    float _fogNear;                                /* +1328 */
    float _fogFar;                                 /* +1332 */
    igPsx2HandlePool<p2Light> *_pLightList;        /* +1336 */
    bool _bLightingEnabled;                        /* +1340 */
    char _pad1341[3];
    p2Material *_currentMaterial;                  /* +1344 */
    igVideoFormat _videoMode;                      /* +1348 */
    bool _bNormalizeNormalsState;                  /* +1372 */
    bool _matrixOptimizationEnable;                /* +1373 */
    char _pad1374[2];
    int _statisticState;                           /* +1376 */
    bool _scaleToPower2Warning;                    /* +1380 */
    char _pad1381[3];
    int _mipmapMethodL;                            /* +1384 */
    int _mipmapMethodK;                            /* +1388 */
    int _mipmapL;                                  /* +1392 */
    float _mipmapK;                                /* +1396 */
    int _renderlistMode;                           /* +1400 */
    int _needsValidate;                            /* +1404 */
    bool _destAlphaTestState;                      /* +1408 */
    char _pad1409[3];
    int _destAlphaTestFunc;                        /* +1412 */
    bool _vertexProgramState;                      /* +1416 */
    char _pad1417[3];
    int _inverseTransposeCount_;                   /* +1420 */
    bool _inverseTransposeNeedValidation;          /* +1424 */
    char _pad1425[3];
    int _colorScalerState;                         /* +1428 */
    igVec4f _colorScalerValue;                     /* +1432 */
    bool _textureMatrixState;                      /* +1448 */
    bool _colorClampState;                         /* +1449 */
    bool _materialSpecularState;                   /* +1450 */
    char _pad1451[1];
    int _bMultiPassNum;                            /* +1452 */
    bool _multiPassBlendState;                     /* +1456 */
    char _pad1457[3];
    int _multiPassBlendSrc;                        /* +1460 */
    int _multiPassBlendDst;                        /* +1464 */
    bool _clutOptimization;                        /* +1468 */
    char _pad1469[3];
    int _maxStageNum;                              /* +1472 */
    int _globalMinU;                               /* +1476 */
    int _globalMinV;                               /* +1480 */
    int _globalMaxU;                               /* +1484 */
    int _globalMaxV;                               /* +1488 */
    bool _globalWrapState;                         /* +1492 */
    char _pad1493[3];
    IG_GFX_TEXTURE_WRAP _globalWrapMode;           /* +1496 */
    bool _textureStateFilter;                      /* +1500 */
    char _pad1501[3];
    IG_GFX_TEXTURE_FILTER _textureMinFilter;       /* +1504 */
    IG_GFX_TEXTURE_FILTER _textureMagFilter;       /* +1508 */
    IG_GFX_PIXEL_PIPELINE_MODE _pixelPipelineMode; /* +1512 */
    IG_GFX_CLIPPING_TYPE_PSX2 _clippingType;       /* +1516 */
    IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2 _clearType; /* +1520 */
    P2Texture *_frameBufferTexture[3];             /* +1524 */
    bool _alphaBlendingControl;                    /* +1536 */
    bool _alphaBlendingCorrection;                 /* +1537 */
    char _pad1538[6];
    unsigned long long _ditherMatrix;              /* +1544 */
    StatisticsCapture *_statisticCaptures;         /* +1552 */
    char _pad1556[4];
    IG_OBJECT_DEFINE(igPsx2VisualContext)
    static igMetaField *k_current;
    static igMetaField *k_iContextOpen;
    static igMetaField *k_pTexList;
    static igMetaField *k_pClutList;
    static igMetaField *k_pTexLoadedList;
    static igMetaField *k_currentTex;
    static igMetaField *k_iNextFreeTexID;
    static igMetaField *k_currentCLUT;
    static igMetaField *k_currentTextureFilter;
    static igMetaField *k_currentTextureClampU;
    static igMetaField *k_currentTextureClampV;
    static igMetaField *k_currentTextureProjectiveState;
    static igMetaField *k_texPageEnable;
    static igMetaField *k_texStage;
    static igMetaField *k_texEnable;
    static igMetaField *k_texStageFunc;
    static igMetaField *k_texCoordSource;
    static igMetaField *k_texCoordIndex;
    static igMetaField *k_texGenMat;
    static igMetaField *k_iCLUT_I8;
    static igMetaField *k_iCLUT_A8;
    static igMetaField *k_iCLUT_IA16;
    static igMetaField *k_iCLUT_IA8;
    static igMetaField *k_pCLUT_I8;
    static igMetaField *k_pCLUT_A8;
    static igMetaField *k_pCLUT_IA16;
    static igMetaField *k_pCLUT_IA8;
    static igMetaField *k_pBufList;
    static igMetaField *k_currentBuf;
    static igMetaField *k_clearColor;
    static igMetaField *k_clearDepth;
    static igMetaField *k_uiClearColor;
    static igMetaField *k_uiClearDepth;
    static igMetaField *k_clearStencil;
    static igMetaField *k_iDisplayWidth;
    static igMetaField *k_iDisplayHeight;
    static igMetaField *k_iViewportX;
    static igMetaField *k_iViewportY;
    static igMetaField *k_iViewportW;
    static igMetaField *k_iViewportH;
    static igMetaField *k_viewportNear;
    static igMetaField *k_viewportFar;
    static igMetaField *k_pVertexArray;
    static igMetaField *k_pIndexArray;
    static igMetaField *k_pStripLengthArray;
    static igMetaField *k_vMask;
    static igMetaField *k_currentColor;
    static igMetaField *k_pDLists;
    static igMetaField *k_currentDListHandle;
    static igMetaField *k_dlistErrors;
    static igMetaField *k_projMat;
    static igMetaField *k_mvMat;
    static igMetaField *k_texMat;
    static igMetaField *k_texgenMat;
    static igMetaField *k_blendMat0;
    static igMetaField *k_blendMat1;
    static igMetaField *k_blendMat2;
    static igMetaField *k_blendMat3;
    static igMetaField *k_invTransBlendMat0;
    static igMetaField *k_invTransBlendMat1;
    static igMetaField *k_invTransBlendMat2;
    static igMetaField *k_invTransBlendMat3;
    static igMetaField *k_bVertexBlendingEnabled;
    static igMetaField *k_edgeAntiAliasEnable;
    static igMetaField *k_alphaEnable;
    static igMetaField *k_alphaFunc;
    static igMetaField *k_alphaVal;
    static igMetaField *k_bBlendingEnabled;
    static igMetaField *k_blendSrcMode;
    static igMetaField *k_blendDestMode;
    static igMetaField *k_blendConst;
    static igMetaField *k_clippingEnable;
    static igMetaField *k_scissoringExt;
    static igMetaField *k_scissorX;
    static igMetaField *k_scissorY;
    static igMetaField *k_scissorW;
    static igMetaField *k_scissorH;
    static igMetaField *k_colorMaskR;
    static igMetaField *k_colorMaskG;
    static igMetaField *k_colorMaskB;
    static igMetaField *k_colorMaskA;
    static igMetaField *k_shadingMode;
    static igMetaField *k_stencilState;
    static igMetaField *k_stencilRefVal;
    static igMetaField *k_cullFaceEnable;
    static igMetaField *k_cullFaceMode;
    static igMetaField *k_bDepthWrite;
    static igMetaField *k_depthTestEnable;
    static igMetaField *k_depthTestFunc;
    static igMetaField *k_depthWriteEnable;
    static igMetaField *k_stencilFunc;
    static igMetaField *k_renderMode;
    static igMetaField *k_renderSides;
    static igMetaField *k_fogEnable;
    static igMetaField *k_fogDensity;
    static igMetaField *k_fogMode;
    static igMetaField *k_fogColor;
    static igMetaField *k_fogNear;
    static igMetaField *k_fogFar;
    static igMetaField *k_pLightList;
    static igMetaField *k_bLightingEnabled;
    static igMetaField *k_currentMaterial;
    static igMetaField *k_videoMode;
    static igMetaField *k_bNormalizeNormalsState;
    static igMetaField *k_matrixOptimizationEnable;
    static igMetaField *k_statisticState;
    static igMetaField *k_scaleToPower2Warning;
    static igMetaField *k_mipmapMethodL;
    static igMetaField *k_mipmapMethodK;
    static igMetaField *k_mipmapL;
    static igMetaField *k_mipmapK;
    static igMetaField *k_renderlistMode;
    static igMetaField *k_needsValidate;
    static igMetaField *k_destAlphaTestState;
    static igMetaField *k_destAlphaTestFunc;
    static igMetaField *k_vertexProgramState;
    static igMetaField *k_inverseTransposeCount;
    static igMetaField *k_inverseTransposeNeedValidation;
    static igMetaField *k_colorScalerState;
    static igMetaField *k_colorScalerValue;
    static igMetaField *k_textureMatrixState;
    static igMetaField *k_colorClampState;
    static igMetaField *k_materialSpecularState;
    static igMetaField *k_bTextureColorComponent;
    static igMetaField *k_bMultiPassNum;
    static igMetaField *k_multiPassBlendState;
    static igMetaField *k_multiPassBlendSrc;
    static igMetaField *k_multiPassBlendDst;
    static igMetaField *k_clutOptimization;
    static igMetaField *k_maxStageNum;
    static igMetaField *k_globalMinU;
    static igMetaField *k_globalMinV;
    static igMetaField *k_globalMaxU;
    static igMetaField *k_globalMaxV;
    static igMetaField *k_globalWrapState;
    static igMetaField *k_globalWrapMode;
    static igMetaField *k_textureStateFilter;
    static igMetaField *k_textureMinFilter;
    static igMetaField *k_textureMagFilter;
    static igMetaField *k_pixelPipelineMode;
    static igMetaField *k_clippingType;
    static igMetaField *k_clearType;
    static igMetaField *k_frameBufferTexture;
    static igMetaField *k_alphaBlendingControl;
    static igMetaField *k_alphaBlendingCorrection;
    static igMetaField *k_ditherMatrix;
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void detectDriverDatabaseProperties(igDriverDatabase *driverDB);
    virtual igResult open();
    virtual void reset();
    virtual int getCapability(IG_GFX_CAPABILITY which) const;
    inline virtual void setNativeWindowHandle(void *pHandle) {}
    inline virtual void *getNativeWindowHandle() const { return 0; }
    inline virtual void setNativeDeviceHandle(void *pHandle) {}
    inline virtual void *getNativeDeviceHandle() const { return 0; }
    inline virtual void setNativeRenderContextHandle(void *pHandle) {}
    inline virtual void *getNativeRenderContextHandle() const { return 0; }
    inline virtual void setNativeVisualInfo(void *pInfo) {}
    inline virtual void *getNativeVisualInfo() const { return 0; }
    virtual int createRenderDestination(igRenderDestinationFormat *pFormat);
    virtual void deleteRenderDestination(int handle);
    virtual void setRenderDestination(int iHandle, int unused);
    virtual void setRenderDestination(int iHandle, int *piTex, int unused);
    virtual int getCurrentRenderDestination() const;
    virtual IG_GFX_RENDERDESTINATION_TYPE getRenderDestinationType(int iHandle) const;
    virtual bool setRenderDestinationSize(int iHandle, int iWidth, int iHeight);
    virtual void getRenderDestinationSize(int iHandle, int &piWidth, int &piHeight) const;
    virtual int getColorBitsPerPixel(int iHandle) const;
    virtual int getAlphaBitsPerPixel(int iHandle) const;
    virtual int getDepthBitsPerPixel(int iHandle) const;
    virtual int getStencilBitsPerPixel(int iHandle) const;
    virtual float getPixelAspectRatio(int iHandle) const;
    virtual void setVertexArray(igVertexArray *vertexArray);
    virtual void setIndexArray(igIndexArray *indexArray);
    virtual igVertexArray *getVertexArray() const;
    virtual igIndexArray *getIndexArray() const;
    virtual void setPrimLengthArray(igPrimLengthArray *lengthArray);
    virtual igPrimLengthArray *getPrimLengthArray() const;
    virtual void setColor(const igVec4f &rgba);
    virtual void setColor(unsigned int abgr);
    virtual void getColor(igVec4f &rgba) const;
    virtual unsigned int getColor() const;
    virtual void setVertexMask(igVertexComponentFilter attr);
    virtual igVertexComponentFilter getVertexMask() const;
    virtual void draw(IG_GFX_DRAW primType, int numPrimitives, int offset);
    virtual void drawMultiple(IG_GFX_DRAW_MULTIPLE stripType, int numStrips, int vertexOffset, int primitiveOffset);
    virtual void setLightingState(bool enb);
    virtual bool getLightingState() const;
    virtual int createLight(IG_GFX_LIGHT_TYPE type);
    virtual void deleteLight(int lighthandle);
    virtual bool setLightState(int lightHandle, bool enable);
    virtual bool getLightState(int lightHandle) const;
    virtual IG_GFX_LIGHT_TYPE getLightType(int handle) const;
    virtual void setLightDiffuse(int handle, const igVec4f &diffuse);
    virtual void getLightDiffuse(int handle, igVec4f &diffuse) const;
    virtual void setLightAmbient(int handle, const igVec4f &ambient);
    virtual void getLightAmbient(int handle, igVec4f &ambient) const;
    virtual void setLightSpecular(int handle, const igVec4f &specular);
    virtual void getLightSpecular(int handle, igVec4f &specular) const;
    virtual void setLightPosition(int handle, const igVec3f &position);
    virtual void getLightPosition(int handle, igVec3f &position) const;
    virtual void setLightDirection(int handle, const igVec3f &direction);
    virtual void getLightDirection(int handle, igVec3f &direction) const;
    virtual void setLightCutoffAngle(int handle, float degrees);
    virtual float getLightCutoffAngle(int handle) const;
    virtual void setLightFalloffRate(int handle, float rate);
    virtual float getLightFalloffRate(int handle) const;
    virtual void setLightAttenuation(int handle, const igVec3f &attenuation);
    virtual void getLightAttenuation(int handle, igVec3f &attenuation) const;
    virtual void setMaterialShininess(float sh);
    virtual float getMaterialShininess() const;
    virtual void setMaterialColorMode(IG_GFX_MATERIAL_COMPONENT mode);
    virtual IG_GFX_MATERIAL_COMPONENT getMaterialColorMode() const;
    virtual void setMaterialDiffuse(const igVec4f &diffuse);
    virtual void getMaterialDiffuse(igVec4f &diffuse) const;
    virtual void setMaterialEmissive(const igVec4f &emissive);
    virtual void getMaterialEmissive(igVec4f &emissive) const;
    virtual void setMaterialAmbient(const igVec4f &ambient);
    virtual void getMaterialAmbient(igVec4f &ambient) const;
    virtual void setMaterialSpecular(const igVec4f &specular);
    virtual void getMaterialSpecular(igVec4f &specular) const;
    virtual void setMaterialSpecularState(bool enable);
    inline virtual bool getMaterialSpecularState() const { return _materialSpecularState; }
    virtual void setMaterial(const igVec4f &ambient, const igVec4f &diffuse, const igVec4f &specular, const igVec4f &emission, const float shininess);
    virtual void setNormalizeNormalsState(bool bEnable);
    virtual bool getNormalizeNormalsState() const;
    virtual void setSceneAmbient(const igVec4f &sceneAmbient);
    virtual void getSceneAmbient(igVec4f &sceneAmbient) const;
    virtual void setTextureStageState(int stage, bool enable);
    virtual bool getTextureStageState(int stage) const;
    virtual int createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode, unsigned int imageCount);
    virtual int createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode);
    inline virtual void getTextureInfo(int handle, int &width, int &height, int &format, int &source, unsigned int &textureMode) const {}
    virtual void setTextureRegion(int handle, int iLevel, int offsetX, int offsetY, int width, int height, igImage *image);
    virtual bool setTextureComponentSize(int handle, unsigned int redBits, unsigned int greenBits, unsigned int blueBits, unsigned int alphaBits, bool palletized, bool bestFit);
    virtual bool setTextureComponentSize(int handle, unsigned int intensityBits, unsigned int alphaBits, bool palletized, bool bestFit);
    virtual void getTextureComponentSize(int handle, int &redBits, int &greenBits, int &blueBits, int &alphaBits, bool &palletized) const;
    virtual void getTextureComponentSize(int handle, int &intensityBits, int &alphaBits, bool &palletized) const;
    virtual bool setTexture(int texHandle, int stage);
    virtual bool loadTexture(int texHandle);
    virtual int getCurrentTexture(int stage) const;
    virtual void unloadTexture(int texHandle);
    virtual void deleteTexture(int texHandle);
    virtual bool setTextureSource(int handle, igImage *image);
    virtual bool setTextureSource(int handle, igImage *image, unsigned int level);
    virtual bool setTextureSource(int handle, int srcHandle);
    virtual igImage *getTextureImage(int handle) const;
    virtual void setTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP wrapU, IG_GFX_TEXTURE_WRAP wrapV);
    virtual void getTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP &wrapU, IG_GFX_TEXTURE_WRAP &wrapV) const;
    virtual void setTextureMinificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter);
    virtual IG_GFX_TEXTURE_FILTER getTextureMinificationFilter(int handle) const;
    virtual void setTextureMagnificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter);
    virtual IG_GFX_TEXTURE_FILTER getTextureMagnificationFilter(int handle) const;
    virtual int getAvailableTextureMemory(IG_GFX_TEXTURE_MEMORY which) const;
    virtual void setDitherState(bool enable);
    virtual void setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode);
    virtual IG_GFX_PIXEL_PIPELINE_MODE getPixelPipelineMode() const;
    virtual void setTextureStageFunc(int stage, IG_GFX_TEXTURE_FUNCTION func);
    virtual IG_GFX_TEXTURE_FUNCTION getTextureStageFunc(int stage) const;
    virtual void setTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE source, int coordIndex);
    virtual void getTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE &source, int &coordIndex) const;
    virtual void setBlendingState(bool enable);
    virtual bool getBlendingState() const;
    virtual void setBlendingSource(IG_GFX_BLENDING_FUNCTION srcMode);
    virtual IG_GFX_BLENDING_FUNCTION getBlendingSource() const;
    virtual void setBlendingDestination(IG_GFX_BLENDING_FUNCTION destMode);
    virtual IG_GFX_BLENDING_FUNCTION getBlendingDestination() const;
    virtual void setBlendingSourceDestination(IG_GFX_BLENDING_FUNCTION srcMode, IG_GFX_BLENDING_FUNCTION destMode);
    virtual void setStencilState(bool enable);
    virtual bool getStencilState() const;
    virtual void setStencilRefVal(unsigned int stenRef);
    virtual unsigned int getStencilRefVal() const;
    virtual void setStencilFunc(IG_GFX_STENCIL_FUNCTION stenFunc);
    virtual IG_GFX_STENCIL_FUNCTION getStencilFunc() const;
    virtual void setStencilOps(IG_GFX_STENCIL_OPERATION sfail, IG_GFX_STENCIL_OPERATION zpass, IG_GFX_STENCIL_OPERATION zfail);
    virtual void getStencilOps(IG_GFX_STENCIL_OPERATION &sfail, IG_GFX_STENCIL_OPERATION &zpass, IG_GFX_STENCIL_OPERATION &zfail) const;
    virtual void setStencilReadMask(unsigned int stenRef);
    virtual unsigned int getStencilReadMask() const;
    virtual void setStencilWriteMask(unsigned int stenRef);
    virtual unsigned int getStencilWriteMask() const;
    virtual bool copyRenderDestinationToTexture(int srcHandle, int hTexture, int srcX, int srcY, int width, int height, int destX, int destY);
    virtual bool copyRenderDestinationToMemory(int srcHandle, igImage *destImage, int srcX, int srcY, int width, int height);
    virtual bool beginDraw();
    virtual void endDraw();
    virtual void flushDraw();
    virtual void clearRenderDestination(unsigned int which);
    virtual void setClearColor(const igVec4f &rgba);
    virtual void setClearColor(unsigned int color);
    virtual void getClearColor(igVec4f &abgr) const;
    virtual unsigned int getClearColor() const;
    virtual void setClearDepth(float val);
    virtual float getClearDepth() const;
    virtual void setClearStencil(unsigned int val);
    virtual unsigned int getClearStencil() const;
    virtual void setViewport(int x, int y, int w, int h, float nearZ, float farZ);
    virtual void getViewport(int &x, int &y, int &w, int &h) const;
    virtual void getViewport(int &x, int &y, int &w, int &h, float &nearZ, float &farZ) const;
    virtual void setScissor(int x, int y, int w, int h);
    virtual void getScissor(int &x, int &y, int &w, int &h) const;
    virtual void setScissorType(IG_GFX_SCISSOR_TYPE type);
    virtual int createRenderList();
    virtual void deleteRenderList(int dlistHandle);
    virtual void beginRenderListDraw(int dlistHandle);
    virtual bool endRenderListDraw();
    virtual bool executeRenderList(int dlistHandle);
    virtual void setBlendingMatrices(const unsigned int matrixCount, const igMatrix44f *matrixArray);
    virtual void setStackSize(IG_GFX_MATRIX_STACK which, int depth);
    virtual int getStackSize(IG_GFX_MATRIX_STACK which) const;
    virtual void pushMatrix(IG_GFX_MATRIX_STACK which);
    virtual void popMatrix(IG_GFX_MATRIX_STACK which);
    virtual void setMatrix(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat);
    virtual void pushPreMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat);
    virtual void pushPostMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat);
    virtual void preMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat);
    virtual void postMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat);
    virtual void getMatrix(IG_GFX_MATRIX_STACK which, igMatrix44f &mat) const;
    virtual void setTextureMatrixState(int stage, bool enable);
    inline virtual bool getTextureMatrixState(int stage) const { return _textureMatrixState != 0; }
    virtual void setVertexBlendingState(bool enable);
    virtual bool getVertexBlendingState() const;
    virtual void resetToDefault(IG_GFX_DEFAULT_STATE which);
    virtual void setAlphaTestState(bool enb);
    virtual bool getAlphaTestState() const;
    virtual void setAlphaFunc(IG_GFX_ALPHA_FUNCTION afunc);
    virtual IG_GFX_ALPHA_FUNCTION getAlphaFunc() const;
    virtual void setAlphaRefValue(float val);
    virtual float getAlphaRefValue() const;
    virtual void setViewportClippingState(bool enable);
    virtual bool getViewportClippingState() const;
    virtual void setColorMask(bool r, bool g, bool b, bool a);
    virtual void getColorMask(bool &r, bool &g, bool &b, bool &a) const;
    virtual void setShadingMode(IG_GFX_SHADING_MODE mode);
    virtual IG_GFX_SHADING_MODE getShadingMode() const;
    virtual void setCullFaceState(bool enable);
    virtual bool getCullFaceState() const;
    virtual void setCullFaceMode(IG_GFX_CULL_FACE_MODE m);
    virtual IG_GFX_CULL_FACE_MODE getCullFaceMode() const;
    virtual void setDepthTestState(bool enable);
    virtual bool getDepthTestState() const;
    virtual void setDepthTestFunction(IG_GFX_DEPTH_TEST_FUNCTION func);
    virtual IG_GFX_DEPTH_TEST_FUNCTION getDepthTestFunction() const;
    virtual void setDepthWriteState(bool enable);
    virtual bool getDepthWriteState() const;
    virtual void setRenderMode(IG_GFX_RENDER_MODE mode);
    virtual IG_GFX_RENDER_MODE getRenderMode() const;
    virtual void setFogState(bool enable);
    virtual bool getFogState() const;
    virtual void setFogDensity(float density);
    virtual float getFogDensity() const;
    virtual void setFogMode(IG_GFX_FOG_MODE mode);
    virtual IG_GFX_FOG_MODE getFogMode() const;
    virtual void setFogColor(const igVec4f &color);
    virtual void getFogColor(igVec4f &color) const;
    virtual void setFogNear(float fogNear);
    virtual float getFogNear() const;
    virtual void setFogFar(float fogFar);
    virtual float getFogFar() const;
    virtual igResult setVideoMode(igVideoFormat &pFormat);
    virtual void getVideoMode(igVideoFormat &pMode);
    virtual bool setStatistic(IG_GFX_STATISTIC stat, bool enb);
    virtual bool getStatistic(IG_GFX_STATISTIC stat);
    virtual bool getStatisticCapability(IG_GFX_STATISTIC stat);
    virtual void getStatistic();
    virtual float getStatisticValue(IG_GFX_STATISTIC stat);
    virtual bool setTextureSource(int handle, void *buffer);
    virtual void setVertexArray(igVertexArray2 *va, unsigned int stream);
    virtual igVertexArray *softwareBlendVertex(const igVertexArray *vertexArray);
    void callDmaChain(void *packet, int size, int flush);
    int isDisplayingFirstBuffer();
    void setMatrixPsx2(int stack, const float *matrix);
    void getMatrixPsx2(int stack, float *matrix);
    void setMatrixOptimizationState(bool enable);
    bool getMatrixOptimizationState();
    void setTextureMatrixProjectiveState(int stage, bool enable);
    bool getTextureMatrixProjectiveState(int stage);
    int allocateTexture(int width, int height, int format, int source, unsigned int textureMode, unsigned int imageCount);
    void initializeLighting();
    void uninitializeLighting(int keepStorage);
    void commitLight(p2Light *light);
    void setMaterialSlot(int slot);
    void commitMaterial(p2Material *material);
    void applyBlendEquation(int stage);
    void setRenderSides(int renderSides);
    int setColorScalerState(int state);
    void setColorScalerValue(const float *value);
    void setColorClampState(bool state);
    void setAlphaBlendingControl(bool state);
    void setAlphaBlendingCorrection(bool state);
    void setDitherMatrix(long long matrix);
    void initializeTextures();
    void uninitializeTextures(int keepLists);
    void createFrameBufferTextures();
    void freeFrameBufferTextures(int keepTextures);
    bool applyTextureState(void *texture, int stage, void *palette, int clutHandle);
    void loadTextureBuffers(igPsx2TextureRecord *record);
    void resetTextureStages();
    void setTextureFuncAndColorComponent(IG_GFX_TEXTURE_FUNCTION function, bool colorComponent);
    void setTextureStageFuncAndColorComponent(int stage, IG_GFX_TEXTURE_FUNCTION function, bool colorComponent);
    int getSharedClut(int format, int *p2Format);
    int createSharedClut(int alphaBits, const int intensityBits, int **palette);
    bool readRenderDestination(int handle, igImage *image, int x, int y, int width, int height, int *finish);
    void initializeCluts();
    void uninitializeCluts(int keepPool);
    void deleteClut(int handle);
    int createClut(int entryCount, int layout);
    void copyClutPalette(int layout, int *palette, int *colors);
    void setClut(int handle, igClut *clut);
    bool uploadClut(int handle);
    void freeClutImage(int handle);
    void resetStatisticCaptures();
    void releaseStatisticCaptures(int keepStorage);
    void printStatisticCapture(StatisticsCapture *capture);
    void loadStatisticCaptures();
    void initializeRenderDestinations();
    void uninitializeRenderDestinations(int keepPool);
    void setClearType(IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2 type);
    void updateScissor();
    void uninitializeRenderLists(int keepPool);
    void setRenderListMode(int mode);
    void beginDisplayList();
    void endDisplayList();
    typedef int (*DrawFunction)(...); /* a p2Draw function: the vertex count, and the indices for the p2DrawIndexed ones */
    void drawVertices(unsigned int count, int first, const float *positions, const float *normals, DrawFunction draw, DrawFunction drawIndexed);
    void setMultiPassTexCoordArrays(int first);
    void initializeState();
    void setBlendingStageFunc(IG_GFX_BLENDING_FUNCTION source, IG_GFX_BLENDING_FUNCTION destination, unsigned char blendConstant, int stage);
    void updateAlphaTest();
    void setClippingType(IG_GFX_CLIPPING_TYPE_PSX2 type);
    void updateDepthFunction();
    void setMultiPassCount(int passCount);
    int prepareVertexArray(void **positions, void **normals, int displayList, int renderList);
    int prepareVertexStream(igPsx2VertexStream *stream, bool *fixedPointWeights);
    bool bindVertexData(igVertexDataList *vertexData, int firstVertex, void **positions, void **normals, void **colors, void **texCoords);
    bool bindSpriteData(igVertexDataList *vertexData, int firstVertex, void **spriteSizes, void **texCoords);
    void bindMultiPassTexCoords(igVertexDataList *vertexData, int firstVertex);
    void drawVertexData(igVertexDataList *vertexData, int primitive, int count, int firstVertex, int stripOffset, bool fixedPointWeights);
    void drawVertexArray2(int primitive, unsigned int count, int vertexOffset, int primitiveOffset);
    void computeBlendingInverseTranspose();
    void blendVertexStream(igPsx2VertexStream *stream, int count);
    void blendVertexData(igVertexData *srcPositions, igVertexData *outPositions, igVertexData *srcNormals, igVertexData *outNormals, igVertexData *weights, igVertexData *indices, unsigned int weightCount);
};
}
}

#endif
