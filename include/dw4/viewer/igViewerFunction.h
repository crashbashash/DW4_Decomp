#ifndef DW4_VIEWER_IGVIEWERFUNCTION_H
#define DW4_VIEWER_IGVIEWERFUNCTION_H

/* What an igViewerAction calls on its igViewerSceneInfoManager. */
namespace Gap {
namespace Viewer {
class igViewerSceneInfoManager;
typedef void (igViewerSceneInfoManager::*igViewerFunction)();
}
}

#endif
