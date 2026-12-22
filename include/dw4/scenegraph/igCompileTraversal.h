#ifndef DW4_IGCOMPILETRAVERSAL_H
#define DW4_IGCOMPILETRAVERSAL_H

#include "dw4/scenegraph/igTraversal.h"

namespace Gap {
namespace Sg {

/* The function a compile traversal calls for a node of each class, after igCompileTraverseTransform
 * (alchemy-kit_202309 igOpt/igCompileTraversal.h). */
IG_TRAVERSAL_RETURN igCompileTraverseTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseJoint(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseGeometry(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseProjectiveShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseDOFShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseMultiTextureShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseCartoonShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseBumpMapShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraversePlanarShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseEnvironmentMapShader2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseModelViewMatrixBoneSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseBlendMatrixSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseCompiledGraph(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseActor(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseSegment(igTraversal *traversal, igObject *object);
}
}

#endif
