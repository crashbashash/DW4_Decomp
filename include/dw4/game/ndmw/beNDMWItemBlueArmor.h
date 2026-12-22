#ifndef DW4_BENDMWITEMBLUEARMOR_H
#define DW4_BENDMWITEMBLUEARMOR_H

struct beNDMWItemBlueArmor;
struct beNDMWStatus;
struct igMetaObject;

extern "C" {
void beNDMWItemBlueArmor_Set(beNDMWItemBlueArmor *self, int recNo, int pocket, int revision);
void beNDMWItemBlueArmor_SetRandom(beNDMWItemBlueArmor *self, int recNo, beNDMWStatus *status, int level);
}

#endif
