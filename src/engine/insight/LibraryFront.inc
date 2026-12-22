unsigned char g_InsightLibrary_registered;

void InsightLibrary_MarkRegistered(void) {
    if (g_InsightLibrary_registered == 0) {
        g_InsightLibrary_registered = 1;
    }
}

namespace Gap {
namespace Insight {

igInfoManager::~igInfoManager()
{
}
}
}

/* Retail's out-of-line copy of igInfoManager::getClassMeta; no unit that builds it takes its address here. */
igMetaObject *igInfoManager_GetPublishedMetaObject(void) {
    return Gap::Insight::igInfoManager::getClassMeta();
}

