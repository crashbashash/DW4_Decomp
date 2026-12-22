namespace Gap {
namespace Attrs {

void igDisplayListAttr::synchronizeDefault(igVisualContext *vc)
{

}
}
}

/* Setter for the `_texture` field (the texture to unload). */

/* Accessor: returns the reflected `_type` enum field (igEnumMetaField, +28) of the texture-
 * function attribute. */

/* Setter for the `_functionType` enum field. Getter counterpart: vfunc_35. */

/* Accessor: returns the reflected `_functionType` enum field (igEnumMetaField, +36) of the
 * texture-function attribute. */

/* Setter for the `_mode` enum field. Companion of vfunc_33, which sets `_texCoordIndex`. */

/* Setter for the `_texCoordIndex` field. Companion of vfunc_32, which sets `_mode`. */

/* slot 33 of igTextureBindAttr: set the _texture reference (+12). Reference-counted assignment:
 * retain the new object, release the old one (destroying it when its 23-bit count reaches zero),
 * then store the new one. */

/* Accessor: returns the stencil reference value (`_refVal`, igUnsignedIntMetaField, +12). */

/* Setter for the three stencil operations (the `_stenFailOp`, `_stenPassZPassOp` and
 * `_stenPassZFailOp` enum fields). Getter counterpart: vfunc_36. */

/* Getter for the three stencil operations (the `_stenFailOp`, `_stenPassZPassOp` and
 * `_stenPassZFailOp` enum fields), written through the output pointers. Setter counterpart:
 * vfunc_35. */

/* Setter for the reflected _readMask field (the stencil compare mask). */

/* Setter for the `_writeMask` field. vfunc_37 sets `_readMask`, vfunc_32 `_refVal`. */

/* slot 32 of igRenderListAttr: set the _vc reference (+16). Reference-counted assignment: retain
 * the new object, release the old one (destroying it when its 23-bit count reaches zero), then
 * store the new one. */

namespace Gap {
namespace Attrs {

void igParticleAttr::reset() {
    if (_particleArray != 0) {
        _particleArray->releaseContext();
    }
}
}
}

/* slot 40 of igLightAttr: set the _vc reference (+140). Reference-counted assignment: retain the
 * new object, release the old one (destroying it when its 23-bit count reaches zero), then store
 * the new one. */

namespace Gap {
namespace Attrs {

void igDisplayListAttr::reset()
{
    _contents->_count = 0;
}
}
}

igMetaObject *igVec3fList_GetMeta(void) {
    return Gap::Math::igVec3fList::getClassMeta();
}

int igNamedObject_GetMeta(void) {
    return (int)Gap::Core::igNamedObject::getClassMeta();
}

int igVec3fList_GetElementSize(void) {
    return 0xC;
}

/* igTDataList::binaryInsert for a list sorted by its objects' addresses. */
int igObjectList_BinaryInsert(igObjectList *list, igObject *const *key) {
    int middle;
    int left;
    int right;
    unsigned int wanted;
    unsigned int current;
    int count;
    left = 0;
    count = list->_count;
    right = count - 1;
    while (left < right) {
        wanted = (unsigned int)*key;
        middle = (left + right) >> 1;
        current = ((unsigned int *)list->_data)[middle];
        if (current < wanted) {
            left = middle + 1;
        } else if (wanted < current) {
            right = middle - 1;
        } else {
            return middle;
        }
    }
    if (!count) {
        return 0;
    }
    return ((unsigned int *)list->_data)[left] < (unsigned int)*key ? 1 + left : left;
}

void igVec3fList_TrimCapacity(Gap::Math::igVec3fList *list) {
    list->setCapacityToCount();
}
