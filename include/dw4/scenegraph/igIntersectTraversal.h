#ifndef DW4_IGINTERSECTTRAVERSAL_H
#define DW4_IGINTERSECTTRAVERSAL_H

#include "dw4/scenegraph/igTraversal.h"

namespace Gap {
namespace Sg {

/* The functions of an intersection traversal (alchemy-kit_202309 igSg/igIntersectTraversal.h). */
IG_TRAVERSAL_RETURN igIntersectNode(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igIntersectGroup(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igIntersectTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igIntersectGeometry(igTraversal *traversal, igObject *object);
}
}

#endif
