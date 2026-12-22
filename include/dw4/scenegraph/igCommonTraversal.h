#ifndef DW4_IGCOMMONTRAVERSAL_H
#define DW4_IGCOMMONTRAVERSAL_H

#include "dw4/scenegraph/igTraversal.h"

namespace Gap {
namespace Sg {

/* The function a common traversal calls for a node of each class (alchemy-kit_202309 igSg/igCommonTraverseFunctions.h;
 * the classes it no longer has are named after the same pattern). */
IG_TRAVERSAL_RETURN igCommonTraverseSwitch(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMorphInstance(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMorphInstance2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMultiResolutionMeshInstance(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseActor(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseJoint(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsHandle(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsJoint(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsSolver(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseBillboard(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseOverrideAttributeSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseAttributeSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseGeometry(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseLightSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseCompiledGraph(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseLightStateSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseLod(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseBumpMapShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseCartoonShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMultiTextureShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraversePlanarShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseProjectiveShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseSelfShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseDOFShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTransformRecorder(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTimeTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseShader2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseEnvironmentMapShader2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseModelViewMatrixBoneSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseBlendMatrixSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseSegment(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTimeSwitch(igTraversal *traversal, igObject *object);
}
}

#endif
