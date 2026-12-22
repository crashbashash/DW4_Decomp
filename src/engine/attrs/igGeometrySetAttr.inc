namespace Gap {
namespace Attrs {

bool igGeometrySetAttr::createRenderList(igVisualContext *vc)
{
    bool ok;
    int handle;
    igGeometryAttr *const *geometry;
    igGeometryAttr *const *end;
    handle = APPLY_TO_VC(vc, createRenderList());
    if (handle < 0) {
        _renderListState = IMMEDIATE;
        return false;
    }
    APPLY_TO_VC(vc, beginRenderListDraw(handle));
    ok = true;
    geometry = _geometryAttrList->getArray();
    end = geometry + _geometryAttrList->getCount();
    for (; geometry < end; geometry++) {
        if (!(*geometry)->isOfType(igGeometryAttr::getClassMeta())) {
            ok = false;
            break;
        }
        (*geometry)->apply(vc);
    }
    bool recorded = APPLY_TO_VC(vc, endRenderListDraw());
    if (recorded && ok) {
        setVisualContext(vc);
        _renderListHandle = handle;
        if (_renderListState == USE_RENDER_LIST_DELETE_ORIGINAL) {
            igGeometryAttr *const *recordedGeometry = _geometryAttrList->getArray();
            igGeometryAttr *const *recordedEnd = recordedGeometry + _geometryAttrList->getCount();
            for (; recordedGeometry < recordedEnd; recordedGeometry++) {
                (*recordedGeometry)->_vertexArray->releaseDefaults();
            }
        }
    } else {
        APPLY_TO_VC(vc, deleteRenderList(handle));
        _renderListState = IMMEDIATE;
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
    if (_renderListState != IMMEDIATE) {
        if (_renderListHandle == -1) {
            built = createRenderList(vc);
        }
        if (_renderListHandle >= 0 && _drawState) {
            built = APPLY_TO_VC(vc, executeRenderList(_renderListHandle));
        }
    }
    if (built == 0 && _drawState) {
        igGeometryAttr *const *geometry = _geometryAttrList->getArray();
        igGeometryAttr *const *end = geometry + _geometryAttrList->getCount();
        for (; geometry < end; geometry++) {
            (*geometry)->apply(vc);
        }
    }
}

void igGeometrySetAttr::setup(igVisualContext *vc)
{
    if (_renderListState != IMMEDIATE) {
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
        for (int i = 0; i < _geometryAttrList->getCount(); i++) {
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

void igGeometrySetAttr::synchronizeDefault(igVisualContext *vc)
{
}
}
}
