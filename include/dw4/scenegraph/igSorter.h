#ifndef DW4_SCENEGRAPH_IGSORTER_H
#define DW4_SCENEGRAPH_IGSORTER_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igCullFaceAttr.h"
#include "dw4/attrs/igDepthWriteStateAttr.h"
#include "dw4/attrs/igDisplayListAttr.h"
#include "dw4/attrs/igNonRefCountedAttrList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igGeometry.h"
#include "dw4/scenegraph/igRenderPackage.h"
#include "dw4/scenegraph/igRenderPackageList.h"
#include "dw4/scenegraph/igRenderPackagePool.h"

namespace Gap {
namespace Sg {
/* Puts what is drawn in order: lights first, then the opaque by texture or distance, then the transparent from far to
 * near. 132 bytes. */
class igSorter : public igObject {
public:
    enum SORTER_MODE { PACKAGE_TRANSPARENT = 1, PACKAGE_OPAQUE = 2, SORT_TRANSPARENT = PACKAGE_TRANSPARENT, SORT_TRANSPARENT_DISTANCE = 4, SORT_TRANSPARENT_TEXTURE = 8, SORT_OPAQUE_DISTANCE_FTB = 16, SORT_OPAQUE_TEXTURE = 32, SORT_OPAQUE_TEXTURE_DISTANCE_FTB = 64, SORT_OPAQUE = SORT_OPAQUE_TEXTURE | SORT_OPAQUE_TEXTURE_DISTANCE_FTB | SORT_OPAQUE_DISTANCE_FTB };
    enum TRANSPARENCY_DRAW_MODE { TRANSPARENCY_DRAW_DEFAULT = 0, TRANSPARENCY_DRAW_NO_DEPTH_WRITE = 1, TRANSPARENCY_DRAW_SEPARATE_FRONT_AND_BACK = 2, TRANSPARENCY_DRAW_SEPARATE_FRONT_AND_BACK_NO_DEPTH_WRITE = 3 };
    igSmartPointer<igDisplayListAttr> _dlist;      /* +8 */
    int _mode;                                     /* +12 */
    igSmartPointer<igRenderPackagePool> _renderPackagePool; /* +16 */
    igSmartPointer<igNonRefCountedAttrList> _tmpAttrs; /* +20 */
    igSmartPointer<igRenderPackageList> _transpPackages; /* +24 */
    igSmartPointer<igRenderPackageList> _opaquePackages; /* +28 */
    igSmartPointer<igRenderPackageList> _firstPackages; /* +32 */
    igSmartPointer<igDisplayListAttr> _lightAttrs; /* +36 */
    igSmartPointer<igDisplayListAttr> _firstAttrs; /* +40 */
    igSmartPointer<igDisplayListAttr> _transpAttrs; /* +44 */
    igSmartPointer<igDisplayListAttr> _opaqueAttrs; /* +48 */
    igSmartPointer<igIntList> _firstPackageIndices; /* +52 */
    igSmartPointer<igIntList> _transpPackageIndices; /* +56 */
    igSmartPointer<igIntList> _opaquePackageIndices; /* +60 */
    igSmartPointer<igDepthWriteStateAttr> _depthWriteDisable; /* +64 */
    igSmartPointer<igCullFaceAttr> _cullFaceFront; /* +68 */
    igSmartPointer<igCullFaceAttr> _cullFaceBack;  /* +72 */
    TRANSPARENCY_DRAW_MODE _transparencyDrawMode;  /* +76 */
    igSmartPointer<igRenderPackage> _emptyRenderPackage; /* +80 */
    igSmartPointer<igRenderPackageList> _emptyRenderPackageList; /* +84 */
    igSmartPointer<igIntList> _emptyRenderPackageIndices; /* +88 */
    igSmartPointer<igDisplayListAttr> _lastEmptyRenderPackageAttrs; /* +92 */
    igSmartPointer<igDisplayListAttr> _firstEmptyRenderPackageAttrs; /* +96 */
    igSmartPointer<igGeometry> _emptyGeometry;     /* +100 */
    igSmartPointer<igIntList> _curList;            /* +104 */
    igSmartPointer<igIntList> _prevList;           /* +108 */
    bool _isCompoundPackageOpen;                   /* +112 */
    bool _isCompoundPackageTransparent;            /* +113 */
    bool _isCompoundPackageFirst;                  /* +114 */
    char _pad115[1];
    igSmartPointer<igRenderPackage> _compoundPackage; /* +116 */
    int _compoundPackageNestCount;                 /* +120 */
    igRenderPackage *_cachedPackage;               /* +124 */
    bool _outputCreated;                           /* +128 */
    bool _useZSort;                                /* +129 */
    bool _forceNoSeparate;                         /* +130 */
    bool _printOutputState;                        /* +131 */
    IG_OBJECT_DEFINE(igSorter)
    inline void setMode(int mask, bool b) { if (b) _mode |= mask; else _mode &= ~mask; }
    inline void setMode(int mask) { setMode(mask, true); }
    inline void clearMode(int mask) { setMode(mask, false); }
    inline void setTransparencyDrawMode(TRANSPARENCY_DRAW_MODE m) { _transparencyDrawMode = m; }
    static igMetaField *k_dlist;
    static igMetaField *k_mode;
    static igMetaField *k_renderPackagePool;
    static igMetaField *k_tmpAttrs;
    static igMetaField *k_transpPackages;
    static igMetaField *k_opaquePackages;
    static igMetaField *k_firstPackages;
    static igMetaField *k_lightAttrs;
    static igMetaField *k_firstAttrs;
    static igMetaField *k_transpAttrs;
    static igMetaField *k_opaqueAttrs;
    static igMetaField *k_firstPackageIndices;
    static igMetaField *k_transpPackageIndices;
    static igMetaField *k_opaquePackageIndices;
    static igMetaField *k_depthWriteDisable;
    static igMetaField *k_cullFaceFront;
    static igMetaField *k_cullFaceBack;
    static igMetaField *k_transparencyDrawMode;
    static igMetaField *k_emptyRenderPackage;
    static igMetaField *k_emptyRenderPackageList;
    static igMetaField *k_emptyRenderPackageIndices;
    static igMetaField *k_lastEmptyRenderPackageAttrs;
    static igMetaField *k_firstEmptyRenderPackageAttrs;
    static igMetaField *k_emptyGeometry;
    static igMetaField *k_curList;
    static igMetaField *k_prevList;
    static igMetaField *k_isCompoundPackageOpen;
    static igMetaField *k_isCompoundPackageTransparent;
    static igMetaField *k_isCompoundPackageFirst;
    static igMetaField *k_compoundPackage;
    static igMetaField *k_compoundPackageNestCount;
    static igMetaField *k_cachedPackage;
    static igMetaField *k_outputCreated;
    static igMetaField *k_useZSort;
    static igMetaField *k_forceNoSeparate;
    static igMetaField *k_printOutputState;
private:
    void quickSortCompareCachedValue();
    void internalQuickSortCompareCachedValue(int left, int right);
    void bubbleSortCompareCachedValue();
public:
    virtual void userInstantiate(bool fromPersistentObject);
    virtual igDisplayListAttr *getOutput(igAttrStackManager *amgr);
    virtual void reset();
    void addGeometry(igGeometry *geom, igAttrStackManager *amgr);
    void addLightSet(igLightSet *lightSet, igAttrStackManager *amgr);
    void sequentialStateReduce(igRenderPackageList *plist, igIntList *plistIndices, igDisplayListAttr *result, igAttrStackManager *amgr);
    void beginCompoundRenderPackage(bool isTransparent, bool isFirst = false);
    void endCompoundRenderPackage();
    void closeDisplayList(igAttrStackManager *amgr);
    void flushAttr(igAttr *attribute, igAttrStackManager *asmgr);
private:
    inline igRenderPackage *allocateRenderPackage() {
        igRenderPackage *rp = _renderPackagePool->allocate();
        rp->_cachedStateAttrs = rp->_stateAttrs;
        return rp;
    }
    void initDisplayList();
};
}
}

#endif
