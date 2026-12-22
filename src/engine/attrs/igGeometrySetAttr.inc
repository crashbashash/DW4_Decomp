namespace Gap {
namespace Attrs {

bool igGeometrySetAttr::createRenderList(igVisualContext *vc)
{
    bool ok;
    int handle;
    igGeometryAttr *const *p;
    igGeometryAttr *const *end;
    handle = APPLY_TO_VC(vc, createRenderList());
    if (handle < 0) {
        _renderListState = 0;
        return false;
    }
    APPLY_TO_VC(vc, beginRenderListDraw(handle));
    ok = true;
    p = _geometryAttrList->getArray();
    end = p + _geometryAttrList->getCount();
    for (; p < end; p++) {
        if ((*p)->isOfType(igGeometryAttr::getClassMeta()) == 0) {
            ok = false;
            break;
        }
        (*p)->apply(vc);
    }
    bool recorded = APPLY_TO_VC(vc, endRenderListDraw());
    if (recorded && ok) {
        setVisualContext(vc);
        _renderListHandle = handle;
        if (_renderListState == 2) {
            igGeometryAttr *const *q = _geometryAttrList->getArray();
            igGeometryAttr *const *qe = q + _geometryAttrList->getCount();
            for (; q < qe; q++) {
                (*q)->_vertexArray->releaseDefaults();
            }
        }
    } else {
        APPLY_TO_VC(vc, deleteRenderList(handle));
        _renderListState = 0;
    }
    return ok;
}

void igGeometrySetAttr::setVisualContext(igVisualContext *vc)
{
    _vc = vc;
}

void igGeometrySetAttr::apply(igVisualContext *vc)
{
    int built = 0;
    if (_renderListState != 0) {
        if (_renderListHandle == -1) {
            built = createRenderList(vc);
        }
        if (_renderListHandle >= 0 && _drawState != 0) {
            built = APPLY_TO_VC(vc, executeRenderList(_renderListHandle));
        }
    }
    if (built == 0 && _drawState != 0) {
        igGeometryAttr *const *p = _geometryAttrList->getArray();
        igGeometryAttr *const *e = p + _geometryAttrList->getCount();
        for (; p < e; p++) {
            (*p)->apply(vc);
        }
    }
}

void igGeometrySetAttr::setup(igVisualContext *vc)
{
    if (_renderListState != 0) {
        if (_renderListHandle == -1) {
            createRenderList(vc);
        }
    }
}

void igGeometrySetAttr::releaseDefaults()
{
    reset();
    igVisualAttribute::releaseDefaults();
}

void igGeometrySetAttr::reset()
{
    if (_geometryAttrList != 0) {
        int i;
        for (i = 0; i < _geometryAttrList->getCount(); i++) {
            _geometryAttrList->get(i)->reset();
        }
    }
    int handle = _renderListHandle;
    if (handle != -1) {
        _vc->deleteRenderList(handle);
    }
    _renderListHandle = -1;
    _vc = 0;
}

/* Empty leaf in igGeometrySetAttr vtable slot 26: a do-nothing base-class hook. The receiver and
 * arguments are not used. */
void igGeometrySetAttr::synchronizeDefault(igVisualContext *vc)
{

}
}
}
