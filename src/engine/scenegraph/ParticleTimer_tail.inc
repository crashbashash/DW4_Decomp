/* The qsort comparisons of the package indices: farthest first, by sorting key (the texture bind), and by sorting key
 * with the nearest first within one key. */
int igSorter_ComparePackageDistance(const void *a, const void *b) {
    float diff = ((RenderPackagePointerList *)DAT_005629f8[0])->_data[*(const int *)b]->_distance - ((RenderPackagePointerList *)DAT_005629f8[0])->_data[*(const int *)a]->_distance;
    if (diff > 0.0f) { return 1; }
    return -1;
}

int igSorter_ComparePackageTexture(const void *a, const void *b) {
    igRenderPackage **packages = ((RenderPackagePointerList *)DAT_005629f8[0])->_data;
    return (packages[*(const int *)a]->_sortingCache - packages[*(const int *)b]->_sortingCache) / 12;
}

int igSorter_ComparePackageTextureDistance(const void *a, const void *b) {
    int y = *(const int *)b;
    int x = *(const int *)a;
    igRenderPackage **packages = ((RenderPackagePointerList *)DAT_005629f8[0])->_data;
    int n = (packages[y]->_sortingCache - packages[x]->_sortingCache) / 12;
    float diff;
    if (n == 0) { return n; }
    diff = packages[x]->_distance - packages[y]->_distance;
    return (diff > 0.0f) ? 1 : -1;
}

void FUN_001d9ac0(struct A_1d9ac0 *arg0, int arg1, int arg2) {
    R_1d9ac0 *p;
    L_1d9ac0 *l;
    int n1;
    int i;
    int n2;
    int j;

    ((Gap::Core::igObjectList *)arg0->b->list)->append((Gap::Core::igObject *)arg1);
    ((Gap::Sg::igSorter *)arg0)->addGeometry((Gap::Sg::igGeometry *)arg0->b, (Gap::Sg::igAttrStackManager *)arg2);
    l = arg0->b->list;
    n1 = l->cnt;
    for (i = 0; i < n1; i++) {
        p = l->arr[i];
        if (p) {
            p->refs -= 1;
            if (0 == ((unsigned long long)((long long)p->refs << 0x29) >> 0x29)) {
                igObject_Destroy((igObject *)p);
            }
        }
    }
    n2 = l->cnt;
    for (j = 0; j < n2; j++) {
        l->arr[j] = 0;
    }
    l->cnt = 0;
}

void igSorter_CloseDisplayList(void *arg0, int arg1) {
    ((Gap::Sg::igAttrStackManager *)arg1)->flushUpdateAttrsNoReset((Gap::Attrs::igNonRefCountedAttrList *)(*(int *)((char *)(*(int *)((char *)(arg0) + 8)) + 12)));
}

