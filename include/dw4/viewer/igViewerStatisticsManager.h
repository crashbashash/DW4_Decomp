#ifndef DW4_VIEWER_IGVIEWERSTATISTICSMANAGER_H
#define DW4_VIEWER_IGVIEWERSTATISTICSMANAGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaFieldList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/gui/igBoxComponent.h"
#include "dw4/viewer/igStatisticsItemList.h"
#include "dw4/viewer/igViewerGuiFactory.h"

namespace Gap {
namespace Viewer {
/* Counts what the scene holds and what is drawn, for the statistics display. 72 bytes. */
class igViewerStatisticsManager : public igObject {
public:
    igSmartPointer<igStatisticsItemList> _items;   /* +8 */
    igSmartPointer<igVisualContext> _visualContext; /* +12 */
    igSmartPointer<igViewerGuiFactory> _guiFactory; /* +16 */
    igSmartPointer<igBoxComponent> _menu;          /* +20 */
    igSmartPointer<igBoxComponent> _boxComponent;  /* +24 */
    igSmartPointer<igStringObj> _string;           /* +28 */
    bool _recordStatisticMaximum;                  /* +32 */
    char _pad33[3];
    igSmartPointer<igMetaObjectList> _attrMetaObjects; /* +36 */
    igSmartPointer<igMetaFieldList> _extraSgStatistics; /* +40 */
    float _attrCount;                              /* +44 */
    float _displayListAttrCount;                   /* +48 */
    float _textureAttrCount;                       /* +52 */
    float _geometryAttrCount;                      /* +56 */
    float _geometrySetAttrCount;                   /* +60 */
    float _mvmAttrCount;                           /* +64 */
    char _pad68[4];
    IG_OBJECT_DEFINE(igViewerStatisticsManager)
private:
    static igMetaField *k_items;
public:
    static igMetaField *k_visualContext;
    static igMetaField *k_guiFactory;
    static igMetaField *k_menu;
    static igMetaField *k_boxComponent;
    static igMetaField *k_string;
    static igMetaField *k_recordStatisticMaximum;
    static igMetaField *k_attrMetaObjects;
    static igMetaField *k_extraSgStatistics;
    static igMetaField *k_attrCount;
    static igMetaField *k_displayListAttrCount;
    static igMetaField *k_textureAttrCount;
    static igMetaField *k_geometryAttrCount;
    static igMetaField *k_geometrySetAttrCount;
    static igMetaField *k_mvmAttrCount;
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userDeallocateFields();
    virtual float getStatisticValue(int which);
    virtual float getStatisticValue(int group, int which);
    virtual float getStatisticMaximumValue(int which);
    virtual float getStatisticMaximumValue(int group, int which);
    virtual void setStatisticMaximumValue(int which, float maximum);
};
}
}

#endif
