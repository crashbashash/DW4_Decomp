#ifndef DW4_GUI_IGGUISYSTEMRENDERER_H
#define DW4_GUI_IGGUISYSTEMRENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/attrs/igDisplayListAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igGuiSystemModel.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/scenegraph/igNode.h"

namespace Gap {
namespace Gui {
/* Draws the user interface. 28 bytes. */
class igGuiSystemRenderer : public igRenderer {
public:
    igSmartPointer<igNode> _root;                  /* +12 */
    igSmartPointer<igGuiSystemModel> _model;       /* +16 */
    igSmartPointer<igCommonTraversal> _commonTraversal; /* +20 */
    igSmartPointer<igDisplayListAttr> _displayListAttr; /* +24 */
    IG_OBJECT_DEFINE(igGuiSystemRenderer)
private:
    static igMetaField *k_root;
public:
    static igMetaField *k_model;
    static igMetaField *k_commonTraversal;
    static igMetaField *k_displayListAttr;
    inline void setRoot(igNode *rootParam) { _root = rootParam; }
    inline igNode *getRoot() const { return _root; }
    inline void setModel(igGuiSystemModel *modelParam) { _model = modelParam; }
    inline igGuiSystemModel *getModel() const { return _model; }
    virtual void initializeDrawing();
    virtual void terminateDrawing();
    virtual void traverse();
    virtual void draw();
};
}
}

#endif
