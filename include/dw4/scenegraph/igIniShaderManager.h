#ifndef DW4_SCENEGRAPH_IGINISHADERMANAGER_H
#define DW4_SCENEGRAPH_IGINISHADERMANAGER_H
#include "dw4/core/igFolder.h"

#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* igIniShaderManager, which finds the ini shader files of the shader folder. Only the parts the factory uses are in
 * DW4's image: the folder reference, which nothing sets, and the file lookup. */
class igIniShaderManager {
public:
    static igSmartPointer<igFolder> _shaderFolder;
    static igSmartPointer<igStringObj> getShaderFilePath(const char *shaderFileName);
};
}
}

#endif
