namespace Gap {
namespace Attrs {

void igModelViewMatrixAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, _m));
}

void igModelViewMatrixAttr::userRegister()
{

}

igModelViewMatrixAttr *igModelViewMatrixAttr::getIdentityAttr()
{
    if (g_igModelViewMatrixAttr_instance == 0) {
        igMemoryPool *pool;
        if (g_useOwnerAllocator) {
            igMemoryPool *current = igGetMemoryPool(kIGMemoryPoolHandleCurrent);
            pool = current;
        } else {
            igMemoryPool *attribute = igGetMemoryPool(kIGMemoryPoolHandleAttribute);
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
    igMatrix44f matrix;

    vc->getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, matrix);
    setMatrix(matrix);
}

void igModelViewMatrixAttr::setMatrix(const igMatrix44f &matrix)
{
    _m = matrix;
}
}
}

