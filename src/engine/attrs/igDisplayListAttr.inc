namespace Gap {
namespace Attrs {

void igDisplayListAttr::apply(igVisualContext *rc)
{
    igAttr *const *attr = _contents->getArray();
    igAttr *const *end = attr + _contents->getCount();

    while (attr < end) {
        (*attr)->apply(rc);
        attr++;
    }
}

void igDisplayListAttr::setup(igVisualContext *vc)
{
    igNonRefCountedAttrList *contents = getAttrs();
    igAttr *const *attr = contents->getArray();
    igAttr *const *end = attr + contents->getCount();

    while (attr < end) {
        (*attr)->setup(vc);
        attr++;
    }
}

void igVisualAttribute::setup(igVisualContext *vc)
{
    apply(vc);
}
}
}
