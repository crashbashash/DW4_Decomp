#ifndef DW4_IGCOMMONTRAVERSAL_H
#define DW4_IGCOMMONTRAVERSAL_H

namespace Gap {
namespace Sg {
class igCommonTraversal;
class igGeometry;
}
}

extern "C" int igCommonTraversal_TraverseGeometry(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *geometry);

#endif
