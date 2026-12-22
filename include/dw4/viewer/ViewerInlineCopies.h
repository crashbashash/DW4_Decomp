/* ViewerInlineCopies.h - the Viewer library's out-of-line copies of shared inlines
 * (src/engine/viewer/ViewerInlineCopies.cpp). */
#ifndef DW4_VIEWER_VIEWERINLINECOPIES_H
#define DW4_VIEWER_VIEWERINLINECOPIES_H

#include "dw4/support/gap_classes.h"
#include "dw4/core/igSmartPointer.h"

extern "C" {
igSmartPointer<igObject> *igSmartPointer_igViewerGuiFactory_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igRadioGroup_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igViewerSceneInfoManager_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igSmartPointer<igObject> *igSmartPointer_igStatisticsItem_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
igInfoManager *igInfoManager_Construct(igInfoManager *self);
}

#endif
