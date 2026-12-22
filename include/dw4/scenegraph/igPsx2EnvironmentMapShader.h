#ifndef DW4_SCENEGRAPH_IGPSX2ENVIRONMENTMAPSHADER_H
#define DW4_SCENEGRAPH_IGPSX2ENVIRONMENTMAPSHADER_H

#include "dw4/scenegraph/igEnvironmentMapShader2.h"
#include "dw4/attrs/igBlendFunctionAttr.h"
#include "dw4/attrs/igMultiPassStateAttr.h"
#include "dw4/attrs/igTexGenMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* The environment map for the PlayStation 2, in several passes or texture stages. 124 bytes. */
class igPsx2EnvironmentMapShader : public igEnvironmentMapShader2 {
public:
    igSmartPointer<igBlendFunctionAttr> _envMapBlendFunc; /* +112 */
    igSmartPointer<igTexGenMatrixAttr> _envMapTexGenMatrix; /* +116 */
    igSmartPointer<igMultiPassStateAttr> _multiPassEnable; /* +120 */
    IG_OBJECT_DEFINE(igPsx2EnvironmentMapShader)
private:
    static igMetaField *k_envMapBlendFunc;
    static igMetaField *k_envMapTexGenMatrix;
    static igMetaField *k_multiPassEnable;
public:
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void update(igCommonTraversal *ct);
    virtual void setRenderPackageState(bool enable);
    virtual void configure(igCapabilityManager *capabilityManager);
    virtual void initStaticAttrs(igCapabilityManager *capabilityManager);
    virtual void destroyStaticAttrs();
    virtual void initAttrs(igCapabilityManager *capabilityManager);
    virtual void destroyAttrs();
protected:
    void configureMultiStage(igCapabilityManager *capabilityManager);
public:
    void configureMultiPass(igCapabilityManager *capabilityManager);
    void configureGlossMultiPass(igCapabilityManager *capabilityManager);
    void configureGlossMultiStage(igCapabilityManager *capabilityManager);
};
}
}

#endif
