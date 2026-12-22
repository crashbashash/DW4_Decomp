#ifndef DW4_VIEWER_DISABLEINFO_H
#define DW4_VIEWER_DISABLEINFO_H

namespace Gap {
namespace Viewer {

/* A feature of the renderer the viewer can switch off: whether it may, the feature and the text of its menu entry. */
struct DisableInfo {
    bool available;
    Gfx::igDisableExt::IG_GFX_DISABLE_STATE id;
    const char *text;

    DisableInfo(bool _available, Gfx::igDisableExt::IG_GFX_DISABLE_STATE _id, const char *_text) {
        available = _available;
        id = _id;
        text = _text;
    }
};

/* igViewerSceneInfoManager's; igViewerParameters::_disables has a bit for each. */
extern DisableInfo disableInfoList[12];
}
}

#endif
