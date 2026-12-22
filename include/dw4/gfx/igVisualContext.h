#ifndef DW4_GFX_IGVISUALCONTEXT_H
#define DW4_GFX_IGVISUALCONTEXT_H

#include "dw4/core/igContext.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTimer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igVertexArray2.h"
/* Behind igVertexArray2.h, as igGfxShader.h in the kit: the list templates' shared functions stand in the reverse order. */
#include "dw4/gfx/igCustomStateCollectionList.h"
#include "dw4/gfx/igCustomStateFieldList.h"
#include "dw4/gfx/igVertexComponentFilter.h"
#include "dw4/maths/igMatrix44f.h"

class igVec3f;
class igVec4f;
struct igRenderDestinationFormat;
struct igVideoFormat;

namespace Gap {
namespace Gfx {
/* Draws. Everything the engine asks of the graphics hardware is a function of this class; a platform's subclass does
 * it. 320 bytes. */
class igVisualContext : public igContext {
public:
    int _contextIndex;                             /* +20 */
    igSmartPointer<igMemoryPool> _driverDataMemoryPool; /* +24 */
    igSmartPointer<igMemoryPool> _vertexMemoryPool; /* +28 */
    igSmartPointer<igMemoryPool> _internalMemoryPool; /* +32 */
    igSmartPointer<igMemoryPool> _temporaryMemoryPool; /* +36 */
    igSmartPointer<igMemoryPool> _imageMemoryPool; /* +40 */
    igSmartPointer<igMemoryPool> _textureMemoryPool; /* +44 */
    igSmartPointer<igMemoryPool> _statisticsMemoryPool; /* +48 */
    igSmartPointer<igMemoryPool> _listMemoryPool;  /* +52 */
    igSmartPointer<igTimer> _timer;                /* +56 */
    bool _showFrameRate;                           /* +60 */
    bool _commandLineFrameRate;                    /* +61 */
    char _pad62[2];
    int _primitiveCount;                           /* +64 */
    float _frameStartTime;                         /* +68 */
    int _blendMatricesCount;                       /* +72 */
    unsigned int _blendIndex;                      /* +76 */
    igMatrix44f *_inverseTranspose;                /* +80 */
    const igMatrix44f *_blendMatrices;             /* +84 */
    unsigned int _inverseTransposeCount;           /* +88 */
    char _pad92[4];
    long long _renderingTime;                      /* +96 */
    IG_GFX_SCISSOR_TYPE _scissorType;              /* +104 */
    igMatrix44f _viewMatrixHint;                   /* +108 */
    igMatrix44f _viewMatrixInverse;                /* +172 */
    bool _viewMatrixDirty;                         /* +236 */
    char _pad237[3];
    igSmartPointer<igVertexArray2> _vertexArray2[16]; /* +240 */
    igSmartPointer<igCustomStateCollectionList> _customStates; /* +304 */
    igSmartPointer<igCustomStateFieldList> _customFields; /* +308 */
    bool _ditherState;                             /* +312 */
    char _pad313[7];
    IG_ABSTRACT_OBJECT_DEFINE(igVisualContext)
    static igMetaField *k_contextIndex;
protected:
    static igMetaField *k_timer;
public:
    static igMetaField *k_showFrameRate;
    static igMetaField *k_commandLineFrameRate;
    static igMetaField *k_primitiveCount;
    static igMetaField *k_frameStartTime;
    static igMetaField *k_blendMatricesCount;
    static igMetaField *k_blendIndex;
    static igMetaField *k_inverseTranspose;
    static igMetaField *k_blendMatrices;
    static igMetaField *k_inverseTransposeCount;
    static igMetaField *k_renderingTime;
    static igMetaField *k_scissorType;
    static igMetaField *k_viewMatrixHint;
    static igMetaField *k_viewMatrixInverse;
    static igMetaField *k_viewMatrixDirty;
    static igMetaField *k_vertexArray2;
    static igMetaField *k_customStates;
    static igMetaField *k_customFields;
    static igMetaField *k_ditherState;
private:
    static igMetaField *k_driverDataMemoryPool;
public:
    static igMetaField *k_vertexMemoryPool;
    static igMetaField *k_internalMemoryPool;
    static igMetaField *k_temporaryMemoryPool;
    static igMetaField *k_imageMemoryPool;
    static igMetaField *k_textureMemoryPool;
    static igMetaField *k_statisticsMemoryPool;
    static igMetaField *k_listMemoryPool;
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    igMemoryPool *getDriverDataMemoryPool() const;
    igMemoryPool *getVertexMemoryPool() const;
    igMemoryPool *getInternalMemoryPool() const;
    igMemoryPool *getImageMemoryPool() const;
    igMemoryPool *getStatisticsMemoryPool() const;
    igMemoryPool *getListMemoryPool() const;
    static void setImageMemoryPoolDefault(igMemoryPool *pool);
protected:
    static igMemoryPool *_driverDataMemoryPoolDefault; /* our name */
public:
    static igMemoryPool *_vertexMemoryPoolDefault; /* our name */
    static igMemoryPool *_internalMemoryPoolDefault; /* our name */
    static igMemoryPool *_temporaryMemoryPoolDefault; /* our name */
    static igMemoryPool *_imageMemoryPoolDefault; /* our name */
    static igMemoryPool *_textureMemoryPoolDefault; /* our name */
    static igMemoryPool *_statisticsMemoryPoolDefault; /* our name */
    static igMemoryPool *_listMemoryPoolDefault; /* our name */
    inline virtual void makeCurrent() { igContext::makeCurrent(); }
    inline virtual bool isCurrent() const { return igContext::isCurrent(); }
    virtual void updateFrameRateDisplay(float frameTime, float drawTime);
    virtual void updatePrimitiveCountDisplay(float frameTime);
    virtual void outputText(int x, int y, const char *str);
    virtual void loadDefaultDriverDatabase();
    virtual igResult open() = 0;
    inline virtual void activate() {}
    inline virtual void deactivate() {}
    virtual void reset();
    virtual IG_GFX_CONTEXT_ERROR getLastError();
    virtual int getCapability(IG_GFX_CAPABILITY which) const = 0;
    virtual void setNativeWindowHandle(void *pHandle) = 0;
    virtual void *getNativeWindowHandle() const = 0;
    virtual void setNativeDeviceHandle(void *pHandle) = 0;
    virtual void *getNativeDeviceHandle() const = 0;
    virtual void setNativeRenderContextHandle(void *pHandle) = 0;
    virtual void *getNativeRenderContextHandle() const = 0;
    virtual void setNativeVisualInfo(void *pInfo) = 0;
    virtual void *getNativeVisualInfo() const = 0;
    virtual int createRenderDestination(igRenderDestinationFormat *pFormat) = 0;
    inline virtual void deleteRenderDestination(int handle) {}
    virtual void setRenderDestination(int iHandle, int unused) = 0;
    virtual void setRenderDestination(int iHandle, int *piTex, int unused) = 0;
    virtual int getCurrentRenderDestination() const = 0;
    virtual IG_GFX_RENDERDESTINATION_TYPE getRenderDestinationType(int iHandle) const = 0;
    virtual bool setRenderDestinationSize(int iHandle, int iWidth, int iHeight) = 0;
    virtual void getRenderDestinationSize(int iHandle, int &piWidth, int &piHeight) const = 0;
    virtual int getColorBitsPerPixel(int iHandle) const = 0;
    virtual int getAlphaBitsPerPixel(int iHandle) const = 0;
    virtual int getDepthBitsPerPixel(int iHandle) const = 0;
    virtual int getStencilBitsPerPixel(int iHandle) const = 0;
    virtual float getPixelAspectRatio(int iHandle) const = 0;
    virtual void setVertexArray(igVertexArray *vertexArray) = 0;
    virtual void setIndexArray(igIndexArray *indexArray) = 0;
    virtual igVertexArray *getVertexArray() const = 0;
    virtual igIndexArray *getIndexArray() const = 0;
    virtual void setPrimLengthArray(igPrimLengthArray *lengthArray) = 0;
    virtual igPrimLengthArray *getPrimLengthArray() const = 0;
    virtual void setColor(const igVec4f &rgba) = 0;
    virtual void setColor(unsigned int abgr) = 0;
    virtual void getColor(igVec4f &rgba) const = 0;
    virtual unsigned int getColor() const = 0;
    virtual void setVertexMask(igVertexComponentFilter attr) = 0;
    virtual igVertexComponentFilter getVertexMask() const = 0;
    virtual void draw(IG_GFX_DRAW primType, int numPrimitives, int offset) = 0;
    inline virtual void drawIndexed(IG_GFX_DRAW primType, int numPrimitives, int indexOffset, int minVertexIndex, int maxVertexIndex) { draw(primType, numPrimitives, indexOffset); }
    virtual void drawNonIndexed(IG_GFX_DRAW primType, int numPrimitives, int vertexOffset);
    virtual void drawMultiple(IG_GFX_DRAW_MULTIPLE stripType, int numStrips, int vertexOffset, int primitiveOffset) = 0;
    virtual void setLightingState(bool enb) = 0;
    virtual bool getLightingState() const = 0;
    virtual int createLight(IG_GFX_LIGHT_TYPE type) = 0;
    virtual void deleteLight(int lighthandle) = 0;
    virtual bool setLightState(int lightHandle, bool enable) = 0;
    virtual bool getLightState(int lightHandle) const = 0;
    virtual IG_GFX_LIGHT_TYPE getLightType(int handle) const = 0;
    virtual void setLightDiffuse(int handle, const igVec4f &diffuse) = 0;
    virtual void getLightDiffuse(int handle, igVec4f &diffuse) const = 0;
    virtual void setLightAmbient(int handle, const igVec4f &ambient) = 0;
    virtual void getLightAmbient(int handle, igVec4f &ambient) const = 0;
    virtual void setLightSpecular(int handle, const igVec4f &specular) = 0;
    virtual void getLightSpecular(int handle, igVec4f &specular) const = 0;
    virtual void setLightPosition(int handle, const igVec3f &position) = 0;
    virtual void getLightPosition(int handle, igVec3f &position) const = 0;
    virtual void setLightDirection(int handle, const igVec3f &direction) = 0;
    virtual void getLightDirection(int handle, igVec3f &direction) const = 0;
    virtual void setLightCutoffAngle(int handle, float degrees) = 0;
    virtual float getLightCutoffAngle(int handle) const = 0;
    virtual void setLightFalloffRate(int handle, float rate) = 0;
    virtual float getLightFalloffRate(int handle) const = 0;
    virtual void setLightAttenuation(int handle, const igVec3f &attenuation) = 0;
    virtual void getLightAttenuation(int handle, igVec3f &attenuation) const = 0;
    virtual void setMaterialShininess(float sh) = 0;
    virtual float getMaterialShininess() const = 0;
    virtual void setMaterialColorMode(IG_GFX_MATERIAL_COMPONENT mode) = 0;
    virtual IG_GFX_MATERIAL_COMPONENT getMaterialColorMode() const = 0;
    virtual void setMaterialDiffuse(const igVec4f &diffuse) = 0;
    virtual void getMaterialDiffuse(igVec4f &diffuse) const = 0;
    virtual void setMaterialEmissive(const igVec4f &emissive) = 0;
    virtual void getMaterialEmissive(igVec4f &emissive) const = 0;
    virtual void setMaterialAmbient(const igVec4f &ambient) = 0;
    virtual void getMaterialAmbient(igVec4f &ambient) const = 0;
    virtual void setMaterialSpecular(const igVec4f &specular) = 0;
    virtual void getMaterialSpecular(igVec4f &specular) const = 0;
    virtual void setMaterialSpecularState(bool enable) = 0;
    virtual bool getMaterialSpecularState() const = 0;
    virtual void setMaterial(const igVec4f &ambient, const igVec4f &diffuse, const igVec4f &specular, const igVec4f &emission, const float shininess) = 0;
    virtual void setNormalizeNormalsState(bool bEnable) = 0;
    virtual bool getNormalizeNormalsState() const = 0;
    virtual void setSceneAmbient(const igVec4f &sceneAmbient) = 0;
    virtual void getSceneAmbient(igVec4f &sceneAmbient) const = 0;
    virtual void setTextureStageState(int stage, bool enable) = 0;
    virtual bool getTextureStageState(int stage) const = 0;
    virtual int createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode, unsigned int imageCount) = 0;
    virtual int createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode) = 0;
    virtual void getTextureInfo(int handle, int &width, int &height, int &format, int &source, unsigned int &textureMode) const = 0;
    virtual void setTextureRegion(int handle, int iLevel, int offsetX, int offsetY, int width, int height, igImage *image) = 0;
    virtual bool setTextureComponentSize(int handle, unsigned int redBits, unsigned int greenBits, unsigned int blueBits, unsigned int alphaBits, bool palletized, bool bestFit) = 0;
    virtual bool setTextureComponentSize(int handle, unsigned int intensityBits, unsigned int alphaBits, bool palletized, bool bestFit) = 0;
    virtual void getTextureComponentSize(int handle, int &redBits, int &greenBits, int &blueBits, int &alphaBits, bool &palletized) const = 0;
    virtual void getTextureComponentSize(int handle, int &intensityBits, int &alphaBits, bool &palletized) const = 0;
    virtual bool setTexture(int texHandle, int stage) = 0;
    virtual bool loadTexture(int texHandle) = 0;
    virtual int getCurrentTexture(int stage) const = 0;
    virtual void unloadTexture(int texHandle) = 0;
    virtual void deleteTexture(int texHandle) = 0;
    virtual bool setTextureSource(int handle, igImage *image) = 0;
    virtual bool setTextureSource(int handle, igImage *image, unsigned int level) = 0;
    virtual bool setTextureSource(int handle, int srcHandle) = 0;
    virtual igImage *getTextureImage(int handle) const = 0;
    virtual void setTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP wrapU, IG_GFX_TEXTURE_WRAP wrapV) = 0;
    virtual void getTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP &wrapU, IG_GFX_TEXTURE_WRAP &wrapV) const = 0;
    virtual void setTextureMinificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) = 0;
    virtual IG_GFX_TEXTURE_FILTER getTextureMinificationFilter(int handle) const = 0;
    virtual void setTextureMagnificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) = 0;
    virtual IG_GFX_TEXTURE_FILTER getTextureMagnificationFilter(int handle) const = 0;
    virtual int getAvailableTextureMemory(IG_GFX_TEXTURE_MEMORY which) const = 0;
    virtual void setVertexPipelineMode(IG_GFX_VERTEX_PIPELINE_MODE mode);
    virtual IG_GFX_VERTEX_PIPELINE_MODE getVertexPipelineMode() const;
    virtual void setDitherState(bool enable);
    virtual void setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode);
    virtual IG_GFX_PIXEL_PIPELINE_MODE getPixelPipelineMode() const;
    virtual void setTextureStageFunc(int stage, IG_GFX_TEXTURE_FUNCTION func) = 0;
    virtual IG_GFX_TEXTURE_FUNCTION getTextureStageFunc(int stage) const = 0;
    virtual void setTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE source, int coordIndex) = 0;
    virtual void getTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE &source, int &coordIndex) const = 0;
    virtual void setBlendingState(bool enable) = 0;
    virtual bool getBlendingState() const = 0;
    virtual void setBlendingSource(IG_GFX_BLENDING_FUNCTION srcMode) = 0;
    virtual IG_GFX_BLENDING_FUNCTION getBlendingSource() const = 0;
    virtual void setBlendingDestination(IG_GFX_BLENDING_FUNCTION destMode) = 0;
    virtual IG_GFX_BLENDING_FUNCTION getBlendingDestination() const = 0; /* our name */
    virtual void setBlendingSourceDestination(IG_GFX_BLENDING_FUNCTION srcMode, IG_GFX_BLENDING_FUNCTION destMode) = 0;
    virtual void setStencilState(bool enable) = 0;
    virtual bool getStencilState() const = 0;
    virtual void setStencilRefVal(unsigned int stenRef) = 0;
    virtual unsigned int getStencilRefVal() const = 0;
    virtual void setStencilFunc(IG_GFX_STENCIL_FUNCTION stenFunc) = 0;
    virtual IG_GFX_STENCIL_FUNCTION getStencilFunc() const = 0;
    virtual void setStencilOps(IG_GFX_STENCIL_OPERATION sfail, IG_GFX_STENCIL_OPERATION zpass, IG_GFX_STENCIL_OPERATION zfail) = 0;
    virtual void getStencilOps(IG_GFX_STENCIL_OPERATION &sfail, IG_GFX_STENCIL_OPERATION &zpass, IG_GFX_STENCIL_OPERATION &zfail) const = 0;
    virtual void setStencilReadMask(unsigned int stenRef) = 0;
    virtual unsigned int getStencilReadMask() const = 0;
    virtual void setStencilWriteMask(unsigned int stenRef) = 0;
    virtual unsigned int getStencilWriteMask() const = 0;
    virtual bool copyRenderDestinationToTexture(int srcHandle, int hTexture, int srcX, int srcY, int width, int height, int destX, int destY) = 0;
    virtual bool copyRenderDestinationToMemory(int srcHandle, igImage *destImage, int srcX, int srcY, int width, int height) = 0;
    virtual bool beginDraw() = 0;
    virtual void endDraw() = 0;
    virtual void flushDraw() = 0;
    virtual void clearRenderDestination(unsigned int which) = 0;
    virtual void setClearColor(const igVec4f &rgba) = 0;
    virtual void setClearColor(unsigned int color) = 0;
    virtual void getClearColor(igVec4f &abgr) const = 0;
    virtual unsigned int getClearColor() const = 0;
    virtual void setClearDepth(float val) = 0;
    virtual float getClearDepth() const = 0;
    virtual void setClearStencil(unsigned int val) = 0;
    virtual unsigned int getClearStencil() const = 0;
    virtual void setViewport(int x, int y, int w, int h, float nearZ, float farZ) = 0;
    virtual void getViewport(int &x, int &y, int &w, int &h) const = 0;
    virtual void getViewport(int &x, int &y, int &w, int &h, float &nearZ, float &farZ) const = 0;
    virtual void setScissor(int x, int y, int w, int h) = 0;
    virtual void getScissor(int &x, int &y, int &w, int &h) const = 0;
    virtual void setScissorType(IG_GFX_SCISSOR_TYPE type) = 0;
    inline virtual IG_GFX_SCISSOR_TYPE getScissorType() const { return _scissorType; }
    virtual int createRenderList() = 0;
    virtual void deleteRenderList(int dlistHandle) = 0;
    virtual void beginRenderListDraw(int dlistHandle) = 0;
    virtual bool endRenderListDraw() = 0;
    virtual bool executeRenderList(int dlistHandle) = 0;
    virtual void setBlendingMatrices(const unsigned int matrixCount, const igMatrix44f *matrixArray);
    virtual int getBlendingMatricesCount();
    virtual void setStackSize(IG_GFX_MATRIX_STACK which, int depth) = 0;
    virtual int getStackSize(IG_GFX_MATRIX_STACK which) const = 0;
    virtual void pushMatrix(IG_GFX_MATRIX_STACK which) = 0;
    virtual void popMatrix(IG_GFX_MATRIX_STACK which) = 0;
    virtual void setMatrix(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) = 0;
    virtual void pushPreMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) = 0;
    virtual void pushPostMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) = 0;
    virtual void preMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) = 0;
    virtual void postMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) = 0;
    virtual void getMatrix(IG_GFX_MATRIX_STACK which, igMatrix44f &mat) const = 0;
    virtual void setTextureMatrixState(int stage, bool enable) = 0;
    virtual bool getTextureMatrixState(int stage) const = 0;
    virtual void setVertexBlendingState(bool enable) = 0;
    virtual bool getVertexBlendingState() const = 0;
    virtual void setViewMatrixHint(const igMatrix44f &mat);
    virtual void getViewMatrixHint(igMatrix44f &mat) const;
    virtual void getViewMatrixInverse(igMatrix44f &mat);
    virtual void resetToDefault(IG_GFX_DEFAULT_STATE which);
    virtual void setAlphaTestState(bool enb) = 0;
    virtual bool getAlphaTestState() const = 0;
    virtual void setAlphaFunc(IG_GFX_ALPHA_FUNCTION afunc) = 0;
    virtual IG_GFX_ALPHA_FUNCTION getAlphaFunc() const = 0;
    virtual void setAlphaRefValue(float val) = 0;
    virtual float getAlphaRefValue() const = 0;
    virtual void setViewportClippingState(bool enable) = 0;
    virtual bool getViewportClippingState() const = 0;
    virtual void setColorMask(bool r, bool g, bool b, bool a) = 0;
    virtual void getColorMask(bool &r, bool &g, bool &b, bool &a) const = 0;
    virtual void setShadingMode(IG_GFX_SHADING_MODE mode) = 0;
    virtual IG_GFX_SHADING_MODE getShadingMode() const = 0;
    virtual void setCullFaceState(bool enable) = 0;
    virtual bool getCullFaceState() const = 0;
    virtual void setCullFaceMode(IG_GFX_CULL_FACE_MODE m) = 0;
    virtual IG_GFX_CULL_FACE_MODE getCullFaceMode() const = 0;
    virtual void setDepthTestState(bool enable) = 0;
    virtual bool getDepthTestState() const = 0;
    virtual void setDepthTestFunction(IG_GFX_DEPTH_TEST_FUNCTION func) = 0;
    virtual IG_GFX_DEPTH_TEST_FUNCTION getDepthTestFunction() const = 0;
    virtual void setDepthWriteState(bool enable) = 0;
    virtual bool getDepthWriteState() const = 0;
    virtual void setRenderMode(IG_GFX_RENDER_MODE mode) = 0;
    virtual IG_GFX_RENDER_MODE getRenderMode() const = 0;
    virtual void setFogState(bool enable) = 0;
    virtual bool getFogState() const = 0;
    virtual void setFogDensity(float density) = 0;
    virtual float getFogDensity() const = 0;
    virtual void setFogMode(IG_GFX_FOG_MODE mode) = 0;
    virtual IG_GFX_FOG_MODE getFogMode() const = 0;
    virtual void setFogColor(const igVec4f &color) = 0;
    virtual void getFogColor(igVec4f &color) const = 0;
    virtual void setFogNear(float fogNear) = 0;
    virtual float getFogNear() const = 0;
    virtual void setFogFar(float fogFar) = 0;
    virtual float getFogFar() const = 0;
    virtual igResult setVideoMode(igVideoFormat &pFormat) = 0;
    virtual void getVideoMode(igVideoFormat &pMode) = 0;
    virtual bool setStatistic(IG_GFX_STATISTIC stat, bool enb) = 0;
    virtual bool getStatistic(IG_GFX_STATISTIC stat) = 0;
    virtual bool getStatisticCapability(IG_GFX_STATISTIC stat) = 0;
    virtual void getStatistic() = 0;
    virtual float getStatisticValue(IG_GFX_STATISTIC stat) = 0;
    inline virtual bool setTextureSource(int handle, void *buffer) { return false; }
    virtual void setVertexArray(igVertexArray2 *va, unsigned int stream);
    virtual igVertexArray2 *getVertexArray(unsigned int stream);
    virtual igMetaObject *getShaderConstantMeta(unsigned int constant); /* our name */
    virtual int createVertexShader(const void *function, unsigned int length, igSmartPointer<igVertexDataList> inputs, void *constants);
    virtual int createPixelShader(const void *function, unsigned int length, igSmartPointer<igObject> samplers, void *constants);
    virtual int createCustomStateCollection(igObject **states, unsigned int count, const char *name); /* our name */
    virtual igCustomState *getCustomState(int collection, unsigned int index); /* our name */
    virtual igResult deleteCustomStateCollection(int collection); /* our name */
    virtual void clearCustomStates(); /* our name */
    virtual int findCustomStateCollection(const char *name); /* our name */
    virtual int getShaderConstantIndex(const char *name);
    virtual int getShaderConstantCollection(int constant); /* our name */
    virtual igVertexArray *softwareBlendVertex(const igVertexArray *vertexArray);
    static igVisualContext *findFirst(); /* our name */
};
}
}

#endif
