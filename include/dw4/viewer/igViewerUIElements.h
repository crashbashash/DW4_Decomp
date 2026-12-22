#ifndef DW4_VIEWER_IGVIEWERUIELEMENTS_H
#define DW4_VIEWER_IGVIEWERUIELEMENTS_H

#include "dw4/maths/igVec2f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Viewer {

/* A picture of the viewer's 128x128 font texture. */
struct igTextureRect {
    igVec2f origin;
    igVec2f size;
    igTextureRect() {}
};

/* The pictures, sizes and colours the viewer's menus are drawn with. */
class igViewerUIElements {
public:
    igTextureRect textureExtents;
    igTextureRect WhitePixel;
    igTextureRect LeftEnd;
    igTextureRect RightEnd;
    igTextureRect Check;
    igTextureRect MoreArrow;
    igTextureRect SeparatorBig;
    igTextureRect SeparatorSmall;
    igTextureRect SeparatorLine;
    igTextureRect SliderBar;
    igTextureRect SliderHandle;
    igTextureRect IconHighlight;
    igTextureRect SelectIcon;
    igTextureRect MayaIcon;
    igTextureRect RotateIcon;
    igTextureRect MoveIcon;
    igTextureRect PickCursor;
    igVec3f PickOffset;
    igTextureRect NormalCursor;
    igVec3f NormalCursorOffset;
    igTextureRect StepToBeginningIcon;
    igTextureRect StepBackIcon;
    igTextureRect PlayBackIcon;
    igTextureRect StopIcon;
    igTextureRect PlayForwardIcon;
    igTextureRect StepForwardIcon;
    igTextureRect StepToEndIcon;
    igTextureRect AlchemyLogo;
    igTextureRect UpArrow;
    igTextureRect DownArrow;
    float MenuHeight;
    float Margin;
    float BigIconMargin;
    float SmallIconVMargin;
    float BorderSize;
    float SliderSize;
    float StatHeight;
    float MenuPos;
    float OperationBoxXPos;
    float OperationBoxYPos;
    float TimeBoxXPos;
    float TimeBoxYPos;
    igVec3f StatisticsScale;
    igVec4f InvisibleColor;
    igVec4f NormalForegroundColor;
    igVec4f DisabledForegroundColor;
    igVec4f ActiveForegroundColor;
    igVec4f SelectedForegroundColor;
    igVec4f MenuActiveColor;
    igVec4f MenuInactiveColor;
    igVec4f BackgroundColor;
    igVec4f ActiveBackgroundColor;
    igVec4f SliderBarColor;

    igViewerUIElements() {
        textureExtents.origin.set(0.0f, 0.0f);
        textureExtents.size.set(128.0f, 128.0f);
        WhitePixel.origin.set(35.0f, 103.0f);
        WhitePixel.size.set(1.0f, 1.0f);
        LeftEnd.origin.set(0.0f, 73.0f);
        LeftEnd.size.set(10.0f, 25.0f);
        RightEnd.origin.set(11.0f, 73.0f);
        RightEnd.size.set(10.0f, 25.0f);
        SeparatorBig.origin.set(123.0f, 93.0f);
        SeparatorBig.size.set(2.0f, 21.0f);
        SeparatorSmall.origin.set(126.0f, 93.0f);
        SeparatorSmall.size.set(2.0f, 10.0f);
        SeparatorLine.origin.set(0.0f, 110.0f);
        SeparatorLine.size.set(100.0f, 2.0f);
        IconHighlight.origin.set(24.0f, 73.0f);
        IconHighlight.size.set(20.0f, 21.0f);
        SliderBar.origin.set(35.0f, 103.0f);
        SliderBar.size.set(1.0f, 1.0f);
        SliderHandle.origin.set(73.0f, 99.0f);
        SliderHandle.size.set(3.0f, 7.0f);
        SelectIcon.origin.set(65.0f, 74.0f);
        SelectIcon.size.set(13.0f, 15.0f);
        MayaIcon.origin.set(14.0f, 113.0f);
        MayaIcon.size.set(17.0f, 15.0f);
        RotateIcon.origin.set(87.0f, 76.0f);
        RotateIcon.size.set(15.0f, 15.0f);
        MoveIcon.origin.set(109.0f, 75.0f);
        MoveIcon.size.set(17.0f, 17.0f);
        PickCursor.origin.set(65.0f, 75.0f);
        PickCursor.size.set(13.0f, 15.0f);
        PickOffset.set(6.0f, 6.0f, 0.0f);
        NormalCursor.origin.set(2.0f, 113.0f);
        NormalCursor.size.set(8.0f, 14.0f);
        NormalCursorOffset.set(0.0f, 0.0f, 0.0f);
        MoreArrow.origin.set(106.0f, 96.0f);
        MoreArrow.size.set(5.0f, 10.0f);
        Check.origin.set(81.0f, 97.0f);
        Check.size.set(11.0f, 8.0f);
        StepToBeginningIcon.origin.set(3.0f, 100.0f);
        StepToBeginningIcon.size.set(10.0f, 7.0f);
        StepBackIcon.origin.set(16.0f, 100.0f);
        StepBackIcon.size.set(7.0f, 7.0f);
        PlayBackIcon.origin.set(26.0f, 100.0f);
        PlayBackIcon.size.set(6.0f, 7.0f);
        StopIcon.origin.set(34.0f, 100.0f);
        StopIcon.size.set(6.0f, 7.0f);
        PlayForwardIcon.origin.set(42.0f, 100.0f);
        PlayForwardIcon.size.set(6.0f, 7.0f);
        StepForwardIcon.origin.set(50.0f, 100.0f);
        StepForwardIcon.size.set(7.0f, 7.0f);
        StepToEndIcon.origin.set(59.0f, 100.0f);
        StepToEndIcon.size.set(10.0f, 7.0f);
        AlchemyLogo.origin.set(46.0f, 74.0f);
        AlchemyLogo.size.set(17.0f, 19.0f);
        UpArrow.origin.set(114.0f, 98.0f);
        UpArrow.size.set(7.0f, 4.0f);
        DownArrow.origin.set(114.0f, 106.0f);
        DownArrow.size.set(7.0f, 4.0f);
        MenuHeight = 23.0f;
        Margin = 15.0f;
        BigIconMargin = 2.0f;
        SmallIconVMargin = 1.0f;
        BorderSize = 1.0f;
        SliderSize = 100.0f;
        StatHeight = 16.0f;
        MenuPos = 50.0f;
        OperationBoxXPos = 50.0f;
        OperationBoxYPos = -50.0f;
        TimeBoxXPos = -OperationBoxXPos;
        TimeBoxYPos = OperationBoxYPos;
        StatisticsScale.set(1.5f, 1.5f, 1.0f);
        InvisibleColor.set(0.0f, 0.0f, 0.0f, 0.0f);
        NormalForegroundColor.set(1.0f, 1.0f, 1.0f, 1.0f);
        DisabledForegroundColor.set(0.5f, 0.5f, 0.5f, 1.0f);
        ActiveForegroundColor.set(1.0f, 0.85f, 0.1f, 1.0f);
        SelectedForegroundColor.set(0.85f, 0.24f, 0.19f, 1.0f);
        ActiveBackgroundColor.set(0.26f, 0.2f, 0.15f, 1.0f);
        MenuActiveColor.set(0.02f, 0.88f, 1.0f, 1.0f);
        MenuInactiveColor.set(0.16f, 0.44f, 0.53f, 1.0f);
        BackgroundColor.set(0.0f, 0.23f, 0.41f, 0.7f);
        SliderBarColor.set(0.39f, 0.42f, 0.24f, 1.0f);
    }
};
}
}

#endif
