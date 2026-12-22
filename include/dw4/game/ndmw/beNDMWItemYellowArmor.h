#ifndef DW4_BENDMWITEMYELLOWARMOR_H
#define DW4_BENDMWITEMYELLOWARMOR_H

struct beNDMWItemYellowArmor;
struct beNDMWStatus;
struct igMetaObject;

extern "C" {
void beNDMWItemYellowArmor_Set(beNDMWItemYellowArmor *self, int recNo, int revision);
void beNDMWItemYellowArmor_SetRandom(beNDMWItemYellowArmor *self, int recNo, beNDMWStatus *status, int level);
}

#endif
