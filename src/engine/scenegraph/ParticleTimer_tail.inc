/* The qsort comparisons of the package indices: farthest first, by sorting key (the texture bind), and by sorting key
 * with the nearest first within one key. */
int igSorter_ComparePackageDistance(const void *a, const void *b) {
    float diff = g_sortedPackages->get(*(const int *)b)->_distance - g_sortedPackages->get(*(const int *)a)->_distance;
    if (diff > 0.0f) { return 1; }
    return -1;
}

int igSorter_ComparePackageTexture(const void *a, const void *b) {
    Gap::Sg::igRenderPackage *const *packages = g_sortedPackages->getArray();
    return (packages[*(const int *)a]->_sortingCache - packages[*(const int *)b]->_sortingCache) / 12;
}

int igSorter_ComparePackageTextureDistance(const void *a, const void *b) {
    int y = *(const int *)b;
    int x = *(const int *)a;
    Gap::Sg::igRenderPackage *const *packages = g_sortedPackages->getArray();
    int n = (packages[y]->_sortingCache - packages[x]->_sortingCache) / 12;
    float diff;
    if (n == 0) { return n; }
    diff = packages[x]->_distance - packages[y]->_distance;
    return (diff > 0.0f) ? 1 : -1;
}

namespace Gap {
namespace Sg {

/* Writes one attribute out by adding the empty geometry with it. */
void igSorter::flushAttr(igAttr *attribute, igAttrStackManager *asmgr)
{
    _emptyGeometry->_attributes->append(attribute);
    addGeometry(_emptyGeometry, asmgr);
    _emptyGeometry->_attributes->removeAll();
}

void igSorter::closeDisplayList(igAttrStackManager *amgr)
{
    amgr->flushUpdateAttrsNoReset(_dlist->_contents);
}
}
}
