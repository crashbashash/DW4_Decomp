#ifndef DW4_BASE_IGOPTBASE_H
#define DW4_BASE_IGOPTBASE_H

#include "dw4/base/igBase.h"
#include "dw4/base/igOptConfiguration.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Opt {
/* A step that changes a scene, such as an optimisation; it can be configured from a registry file. 40 bytes. */
class igOptBase : public igBase {
public:
    igSmartPointer<igRegistry> _registry;          /* +32 */
    igSmartPointer<igOptConfiguration> _configuration; /* +36 */
    IG_ABSTRACT_OBJECT_DEFINE(igOptBase)
private:
    static igMetaField *k_registry;
public:
    static igMetaField *k_configuration;
    ~igOptBase();
    virtual bool applyInfo(igInfo *info);
    virtual bool apply(igSmartPointer<igNode> &node) = 0;
    virtual int canOptimize(igInfo *info);
    virtual bool applyToInfos();
    virtual bool configure(int sectionHandle) = 0;
    virtual bool autoConfigure(int sectionHandle);
    virtual int canOptimize(igNode *root);
private:
    int checkGraph(igNode *root); /* our name */
};
}
}

#endif
