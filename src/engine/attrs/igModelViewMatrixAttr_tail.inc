namespace Gap {
namespace Attrs {

void igModelViewMatrixAttr::apply(igVisualContext *vc)
{
    ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, _m);
}

void igModelViewMatrixAttr::userRegister()
{

}

igModelViewMatrixAttr *igModelViewMatrixAttr::getIdentityAttr()
{
    if (g_igModelViewMatrixAttr_instance == 0) {
        igMemoryPoolView *pool;
        if (g_useOwnerAllocator) {
            igMemoryPoolView *current = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
            pool = current;
        } else {
            igMemoryPoolView *attribute = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleAttribute);
            pool = attribute;
        }
        g_igModelViewMatrixAttr_instance = igModelViewMatrixAttr::_instantiateRefFromPool(pool);
    }
    return g_igModelViewMatrixAttr_instance;
}

void igModelViewMatrixAttr::userUnregister()
{
    g_igModelViewMatrixAttr_instance.clear();
}

void igModelViewMatrixAttr::synchronizeDefault(igVisualContext *vc)
{
    igMatrix44f m;

    vc->getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, m);
    setMatrix(m);
}

void igModelViewMatrixAttr::setMatrix(const igMatrix44f &matrix)
{
    igMatrix44f_Copy(_m.m, matrix.m);
}
}
}

void FUN_0013f800(void *arg0, int arg1) {
    *(int *)((char *)(arg0) + 20) = arg1;
}

