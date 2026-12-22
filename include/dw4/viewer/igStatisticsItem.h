#ifndef DW4_VIEWER_IGSTATISTICSITEM_H
#define DW4_VIEWER_IGSTATISTICSITEM_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gui/igDefaultAspect.h"
#include "dw4/gui/igGuiComponent.h"
#include "dw4/gui/igModel.h"
#include "dw4/gui/igNotifyEvent.h"
#include "dw4/gui/igOnOffModel.h"
#include "dw4/gui/igTextElement.h"

namespace Gap {
namespace Viewer {
/* One line of the statistics display: its text, its value and the highest value so far. 60 bytes. */
class igStatisticsItem : public igView {
public:
    float _value;                                  /* +12 */
    float _maximumValue;                           /* +16 */
    bool _useMultiplier;                           /* +20 */
    char _pad21[3];
    igStringRef _text;                             /* +24 */
    igStringRef _numberFormat;                     /* +28 */
    bool _visible;                                 /* +32 */
    char _pad33[3];
    igSmartPointer<igGuiComponent> _displayComponent; /* +36 */
    igSmartPointer<igDefaultAspect> _aspect;       /* +40 */
    igSmartPointer<igTextElement> _textElement;    /* +44 */
    int _manager;                                  /* +48 */
    IG_GFX_STATISTIC _statId;                      /* +52 */
    int _otherId;                                  /* +56 */
    IG_OBJECT_DEFINE(igStatisticsItem)
private:
    static igMetaField *k_value;
public:
    static igMetaField *k_maximumValue;
    static igMetaField *k_useMultiplier;
    static igMetaField *k_text;
    static igMetaField *k_numberFormat;
    static igMetaField *k_visible;
    static igMetaField *k_displayComponent;
    static igMetaField *k_aspect;
    static igMetaField *k_textElement;
    static igMetaField *k_manager;
    static igMetaField *k_statId;
    static igMetaField *k_otherId;
    virtual int isCompatible(igModel *model) { return model->isOfType(Gap::Gui::igOnOffModel::getClassTypeSafe()); }
    virtual void notify(const igNotifyEvent &event);
};
}
}

#endif
