#include "dw4/viewer/igBoundingBoxRenderer.h"

namespace Gap {
namespace Viewer {

/* In the kit (alchemy-kit_202309) this draws the box around what is selected in the viewer. In the game all of it is empty, and
 * igViewerSceneInfoManager::updateBBoxVisibility only takes it out of the list of what is drawn. */
void igBoundingBoxRenderer::traverse()
{
}

void igBoundingBoxRenderer::initializeDrawing()
{
}

void igBoundingBoxRenderer::terminateDrawing()
{
}

/* Empty like the three above. */
void igBoundingBoxRenderer::draw()
{
}
}
}
