#ifndef DW4_NDMW_LIBRARY_H
#define DW4_NDMW_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWItemImportant.h"
#include "dw4/game/ndmw/beNDMWItemInstant.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/game/ndmw/beNDMWLogoCtrlData.h"
#include "dw4/game/ndmw/beNDMWPanelWazaInfoWork.h"
#include "dw4/game/ndmw/beNDMWStageCtlInfo.h"
#include "dw4/game/ndmw/beNDMWTitle2.h"
#include "dw4/game/ndmw/beNDMWTitle2CtrlData.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/beDataBase.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igInfo.h"
#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igTDataList.h"
/* kept local: the metafield types' Create functions have no include/dw4 home; typed as FieldFactory. */
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"

static inline int isValid(igMetaObject *m) { return (m->_validity & 4) != 0; }

extern "C" void NdmwLibrary_MarkRegistered(void);
extern "C" igSmartPointer<igObject> *beNDMWStatusSubSlot_igSmartPointer_igObject_Destruct(igSmartPointer<igObject> *self,int delete_storage);
/* kept local: no include/dw4 home declares it. */
extern "C" int *beNDMWPanelWazaInfoWork_igStringRef_ConstructFromText(int *ref, int text);
/* An igStringMetaField member. */
struct StringRef { int *p; StringRef() throw(); ~StringRef(); };
/* Owning stack reference to a pooled string token (reference count at p[-1], chunk header at
 * p[-2]). The constructor interns the text and the destructor releases the token on scope exit;
 * both are out of line. */
class InternedStringRef {
public:
    char *p;
    InternedStringRef(const char *text);
    ~InternedStringRef();
};

#endif
