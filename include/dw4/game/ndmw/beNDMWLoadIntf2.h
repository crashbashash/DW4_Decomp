#ifndef DW4_BENDMWLOADINTF2_H
#define DW4_BENDMWLOADINTF2_H

#include "dw4/support/gap_classes.h"

struct ObjectRefTarget;

extern "C" {
int beNDMWLoadIntf2_igIntList_GetData(igDataList *list);
int beNDMWLoadIntf2_igObjectList_Get(igDataList *list, int index);
void beNDMWLoadIntf2_igObject_Release(igObject *object);
void beNDMWLoadIntf2_igObject_Retain(ObjectRefTarget *object);
}

#endif
