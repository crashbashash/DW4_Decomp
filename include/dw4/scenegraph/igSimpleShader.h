#ifndef DW4_IGSIMPLESHADER_H
#define DW4_IGSIMPLESHADER_H
#include "dw4/core/igObjectDispatchView.h"

/* The kit's igSimpleShader (alchemy-kit_202309 igSg/igSimpleShader.h, an igShader2 and so an igGroup) has no
 * registered class in DW4's image, yet the shader factories and processors configure and run their target shaders
 * through it: it is seen as a dispatch view with its fields (_shaderData, _processor, _passMask,
 * _dataPumpManager, after igGroup's) and the virtual slots the factories call: 29, which empties the shader's
 * children, 40, igShader2's setRenderPackageState, and 43, setShaderProcessor. A struct, as reflected.h
 * forward-declares it.
 * ABI view only: never instantiated. */
struct igSimpleShaderDispatchView : public igObjectDispatchView {
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void reset();                                                   /* slot 29 */
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void setRenderPackageState(unsigned char enable);               /* slot 40 */
    virtual void d41(); virtual void d42();
    virtual void setShaderProcessor(Gap::Sg::igShaderProcessor *processor); /* slot 43 */
    char _pad8[28];
    Gap::Sg::igShaderData *_shaderData;                                     /* +36 */
    int _processor;                                                         /* +40 */
    Gap::Core::igBitMask *_passMask;                                          /* +44 */
    int _dataPumpManager;                                                   /* +48 */
};

#endif
