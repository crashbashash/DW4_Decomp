#include "src/engine/base/BaseLibrary.h"
#include "dw4/support/unregisteredClasses.h"

#pragma push
#pragma readonly_strings on
#include "src/engine/base/odl/BaseLibrary.inc"
#include "src/engine/base/odl/igCompoundList.inc"
#include "src/engine/base/odl/igOptInterface.inc"
#include "src/engine/base/odl/igOptConfiguration.inc"
#include "src/engine/base/odl/igOptBase.inc"
#include "src/engine/base/odl/igMessageInterface.inc"
#include "src/engine/base/odl/igMessageList.inc"
#include "src/engine/base/odl/igMessageBase.inc"
#include "src/engine/base/odl/igLogInterface.inc"
#include "src/engine/base/odl/igLockInterface.inc"
#include "src/engine/base/odl/igLockBase.inc"
#include "src/engine/base/odl/igListenerInterface.inc"
#include "src/engine/base/odl/igListenerListList.inc"
#include "src/engine/base/odl/igListenerList.inc"
#include "src/engine/base/odl/igListenerBase.inc"
#include "src/engine/base/odl/igIterator.inc"
#include "src/engine/base/odl/igIterateGraph.inc"
#include "src/engine/base/odl/igIterateField.inc"
#include "src/engine/base/odl/igIterateDerived.inc"
#include "src/engine/base/odl/igItemInterface.inc"
#include "src/engine/base/odl/igItemDataBaseList.inc"
#include "src/engine/base/odl/igItemDataBaseField.inc"
#include "src/engine/base/odl/igItemBase.inc"
#include "src/engine/base/odl/igInterfaced.inc"
#include "src/engine/base/odl/igInterface.inc"
#include "src/engine/base/odl/igFileInfoList.inc"
#include "src/engine/base/odl/igFileInfo.inc"
#include "src/engine/base/odl/igBase.inc"

/* Constructed by __sinit_BaseLibrary.cpp in this order. */
igSmartPointer<igIntList> g_baseIntList;
igSmartPointer<igNodeUsageObjectDefinitionList> g_igStatisticsNodeUsage_definitions;
igSmartPointer<igIntList> g_igStatisticsNodeUsage_intList;

#include "src/engine/base/HeaderInlines.inc"
#pragma pop
