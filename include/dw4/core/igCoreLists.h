#ifndef DW4_CORE_IGCORELISTS_H
#define DW4_CORE_IGCORELISTS_H

/* The lists of plain values and the lists of those lists, in the kit's order (alchemy-kit_202309 igCore/igCoreLists.h).
 * The order counts: the compiler writes the functions that lists of one kind share, such as getElementSize, in the
 * reverse of the order in which it reads them. */
#include "dw4/core/igStringRefList.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igCharListNoClean.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igIntListNoClean.h"
#include "dw4/core/igLongList.h"
#include "dw4/core/igUnsignedIntList.h"
#include "dw4/core/igUnsignedIntListNoClean.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/core/igShortList.h"
#include "dw4/core/igShortListList.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igFloatListList.h"
#include "dw4/core/igDoubleList.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igPointerListList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igMetaObjectListList.h"
#include "dw4/core/igMetaFieldList.h"
#include "dw4/core/igIntListList.h"
#include "dw4/core/igObjectListList.h"
#include "dw4/core/igStringRefListList.h"

#endif
