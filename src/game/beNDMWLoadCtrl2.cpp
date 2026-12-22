#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include <string.h>
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/game/stateSteps.h"

/* kept local: Gap::Core::igObjectList::setCount has no include/dw4 home (only CoreLibrary.h declares it). */
/* One text line of a load-screen message: the text-control line it fills and the font it uses. */
struct LoadMessageLine { const char *line; int player; int fontIndex; };
/* A load-screen message: its id (group in bits 12-15), the text call number the txt_ script plays,
 * and its lines. A message with a follow-up also plays the next entry's call number. The table
 * ends with an id of -1. */
enum { kMessageIdMask = 0xFFFFF, kFollowUp = 0x100000 };
struct LoadMessage { int id; int txtCallNo; LoadMessageLine *lines; };

extern "C" {
LoadMessageLine g_loadMessageLines_404[] = { {"CHRSELFONT06", 0, 0}, {"CHRSELFONT06", 0, 1}, {"CHRSELFONT06", 0, 2}, {"CHRSELFONT06", 0, 3}, {"CHRSELFONT16", 0, 0}, {"CHRSELFONT16", 0, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10500[] = { {"CHRSELFONT06", 1, 0}, {"CHRSELFONT06", 1, 1}, {"CHRSELFONT06", 1, 2}, {"CHRSELFONT06", 1, 3}, {"CHRSELFONT16", 1, 0}, {"CHRSELFONT16", 1, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20500[] = { {"CHRSELFONT06", 2, 0}, {"CHRSELFONT06", 2, 1}, {"CHRSELFONT06", 2, 2}, {"CHRSELFONT06", 2, 3}, {"CHRSELFONT16", 2, 0}, {"CHRSELFONT16", 2, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30500[] = { {"CHRSELFONT06", 3, 0}, {"CHRSELFONT06", 3, 1}, {"CHRSELFONT06", 3, 2}, {"CHRSELFONT06", 3, 3}, {"CHRSELFONT16", 3, 0}, {"CHRSELFONT16", 3, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_504[] = { {"CHRSELFONT16", 0, 0}, {"CHRSELFONT16", 0, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10504[] = { {"CHRSELFONT16", 1, 0}, {"CHRSELFONT16", 1, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20504[] = { {"CHRSELFONT16", 2, 0}, {"CHRSELFONT16", 2, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30504[] = { {"CHRSELFONT16", 3, 0}, {"CHRSELFONT16", 3, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_400[] = { {"CHRSELFONT01", 0, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10400[] = { {"CHRSELFONT01", 1, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20400[] = { {"CHRSELFONT01", 2, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30400[] = { {"CHRSELFONT01", 3, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_401[] = { {"CHRSELFONT02", 0, 0}, {"CHRSELFONT02", 0, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10401[] = { {"CHRSELFONT02", 1, 0}, {"CHRSELFONT02", 1, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20401[] = { {"CHRSELFONT02", 2, 0}, {"CHRSELFONT02", 2, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30401[] = { {"CHRSELFONT02", 3, 0}, {"CHRSELFONT02", 3, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_403[] = { {"CHRSELFONT15", 0, 0}, {"CHRSELFONT15", 0, 1}, {"CHRSELFONT15", 0, 2}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_100C[] = { {"CHRSELFONT07", 0, 0}, {"CHRSELFONT07", 0, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_1100C[] = { {"CHRSELFONT07", 1, 0}, {"CHRSELFONT07", 1, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_2100C[] = { {"CHRSELFONT07", 2, 0}, {"CHRSELFONT07", 2, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_3100C[] = { {"CHRSELFONT07", 3, 0}, {"CHRSELFONT07", 3, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_110[] = { {"CHRSELFONT09", 0, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10110[] = { {"CHRSELFONT09", 1, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20110[] = { {"CHRSELFONT09", 2, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30110[] = { {"CHRSELFONT09", 3, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10[] = { {"CHRSELFONT09", 0, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10010[] = { {"CHRSELFONT09", 1, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20010[] = { {"CHRSELFONT09", 2, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30010[] = { {"CHRSELFONT09", 3, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_300[] = { {"CHRSELFONT08", 0, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10300[] = { {"CHRSELFONT08", 1, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20300[] = { {"CHRSELFONT08", 2, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30300[] = { {"CHRSELFONT08", 3, 0}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_301[] = { {"CHRSELFONT08", 0, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10301[] = { {"CHRSELFONT08", 1, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20301[] = { {"CHRSELFONT08", 2, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30301[] = { {"CHRSELFONT08", 3, 1}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_302[] = { {"CHRSELFONT08", 0, 2}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10302[] = { {"CHRSELFONT08", 1, 2}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20302[] = { {"CHRSELFONT08", 2, 2}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30302[] = { {"CHRSELFONT08", 3, 2}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_303[] = { {"CHRSELFONT08", 0, 3}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_10303[] = { {"CHRSELFONT08", 1, 3}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_20303[] = { {"CHRSELFONT08", 2, 3}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_30303[] = { {"CHRSELFONT08", 3, 3}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_1100[] = { {"CHRSELFONT07", 0, 10}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_11100[] = { {"CHRSELFONT07", 1, 10}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_21100[] = { {"CHRSELFONT07", 2, 10}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_31100[] = { {"CHRSELFONT07", 3, 10}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_102E[] = { {"CHRSELFONT07", 0, 11}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_1102E[] = { {"CHRSELFONT07", 1, 11}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_2102E[] = { {"CHRSELFONT07", 2, 11}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_3102E[] = { {"CHRSELFONT07", 3, 11}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_F0001[] = { {"TITLEFONT01", 1, 0}, {"TITLEFONT01", 1, 1}, {"TITLEFONT01", 1, 6}, {"TITLEFONT01", 1, 7}, {"TITLEFONT01", 1, 8}, {"TITLEFONT01", 1, 9}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_F0002[] = { {"TITLEFONT01", 1, 3}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_F0004[] = { {"TITLEFONT01", 1, 4}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_F0007[] = { {"TITLEFONT01", 1, 5}, {0, 0, 0} };
LoadMessageLine g_loadMessageLines_F0006[] = { {"TITLEFONT01", 1, 2}, {0, 0, 0} };
LoadMessage g_loadMessageTable[] = {
    {0xF0001, 30, g_loadMessageLines_F0001},
    {0xF0002, 40, g_loadMessageLines_F0002},
    {0xF0003, 41, g_loadMessageLines_F0002},
    {0xF0004, 42, g_loadMessageLines_F0004},
    {0xF0005, 43, g_loadMessageLines_F0004},
    {0xF0006, 44, g_loadMessageLines_F0006},
    {0xF0007, 45, g_loadMessageLines_F0007},
    {0xF0008, 46, g_loadMessageLines_F0007},
    {0xF0009, 47, g_loadMessageLines_F0007},
    {0xF000A, 48, g_loadMessageLines_F0007},
    {0xF000B, 49, g_loadMessageLines_F0007},
    {0xF000C, 50, g_loadMessageLines_F0007},
    {0xF000D, 51, g_loadMessageLines_F0007},
    {0x10, 116, g_loadMessageLines_10},
    {0x110, 136, g_loadMessageLines_110},
    {0x300, 150, g_loadMessageLines_300},
    {0x301, 151, g_loadMessageLines_301},
    {0x302, 152, g_loadMessageLines_302},
    {0x303, 153, g_loadMessageLines_303},
    {0x400, 160, g_loadMessageLines_400},
    {0x401, 161, g_loadMessageLines_401},
    {0x402, 163, g_loadMessageLines_401},
    {0x403, 165, g_loadMessageLines_403},
    {0x404, 168, g_loadMessageLines_404},
    {0x500, 200, g_loadMessageLines_404},
    {0x502, 201, g_loadMessageLines_404},
    {kFollowUp | 0x503, 204, g_loadMessageLines_404},
    {0x504, 300, g_loadMessageLines_504},
    {0x505, 205, g_loadMessageLines_404},
    {0x507, 208, g_loadMessageLines_404},
    {0x508, 211, g_loadMessageLines_404},
    {0x50A, 213, g_loadMessageLines_404},
    {0x50B, 216, g_loadMessageLines_404},
    {0x50D, 218, g_loadMessageLines_404},
    {0x50E, 221, g_loadMessageLines_404},
    {0x510, 222, g_loadMessageLines_404},
    {0x511, 225, g_loadMessageLines_404},
    {0x513, 227, g_loadMessageLines_404},
    {0x515, 230, g_loadMessageLines_404},
    {0x517, 232, g_loadMessageLines_404},
    {0x519, 235, g_loadMessageLines_404},
    {0x51B, 236, g_loadMessageLines_404},
    {0x51C, 239, g_loadMessageLines_404},
    {0x51D, 240, g_loadMessageLines_404},
    {0x51F, 243, g_loadMessageLines_404},
    {0x521, 246, g_loadMessageLines_404},
    {0x522, 248, g_loadMessageLines_404},
    {0x523, 250, g_loadMessageLines_404},
    {0x524, 251, g_loadMessageLines_404},
    {0x525, 252, g_loadMessageLines_404},
    {0x527, 255, g_loadMessageLines_404},
    {0x529, 257, g_loadMessageLines_404},
    {0x52A, 260, g_loadMessageLines_404},
    {0x52B, 262, g_loadMessageLines_404},
    {0x52C, 264, g_loadMessageLines_404},
    {0x52D, 265, g_loadMessageLines_404},
    {0x52F, 268, g_loadMessageLines_404},
    {0x530, 270, g_loadMessageLines_404},
    {0x1000, 1000, g_loadMessageLines_404},
    {0x1002, 1002, g_loadMessageLines_404},
    {0x1003, 1005, g_loadMessageLines_404},
    {0x1004, 1007, g_loadMessageLines_404},
    {0x1005, 1009, g_loadMessageLines_404},
    {0x1007, 1012, g_loadMessageLines_404},
    {0x1008, 1015, g_loadMessageLines_404},
    {0x1009, 1017, g_loadMessageLines_404},
    {0x100A, 1019, g_loadMessageLines_404},
    {0x100B, 1021, g_loadMessageLines_404},
    {0x100C, 1050, g_loadMessageLines_100C},
    {0x100D, 1100, g_loadMessageLines_404},
    {0x100E, 1102, g_loadMessageLines_404},
    {0x100F, 1104, g_loadMessageLines_404},
    {0x1010, 1106, g_loadMessageLines_404},
    {0x1011, 1108, g_loadMessageLines_404},
    {0x1012, 1110, g_loadMessageLines_404},
    {0x1013, 1112, g_loadMessageLines_404},
    {0x1014, 1114, g_loadMessageLines_404},
    {0x1015, 1117, g_loadMessageLines_404},
    {0x1016, 1119, g_loadMessageLines_404},
    {0x1017, 1120, g_loadMessageLines_404},
    {0x1018, 1122, g_loadMessageLines_404},
    {0x101A, 1125, g_loadMessageLines_404},
    {0x101B, 1127, g_loadMessageLines_404},
    {0x101D, 1130, g_loadMessageLines_404},
    {0x101E, 1132, g_loadMessageLines_404},
    {0x101F, 1134, g_loadMessageLines_404},
    {0x1024, 1144, g_loadMessageLines_404},
    {0x1026, 1147, g_loadMessageLines_404},
    {0x1027, 1150, g_loadMessageLines_404},
    {0x1028, 1152, g_loadMessageLines_404},
    {0x1029, 1154, g_loadMessageLines_404},
    {0x102A, 1156, g_loadMessageLines_404},
    {0x102B, 1300, g_loadMessageLines_404},
    {0x102C, 1301, g_loadMessageLines_404},
    {0x102D, 1302, g_loadMessageLines_404},
    {0x102E, 1304, g_loadMessageLines_102E},
    {0x1100, 1200, g_loadMessageLines_1100},
    {0x1101, 1201, g_loadMessageLines_1100},
    {0x1102, 1202, g_loadMessageLines_1100},
    {0x1103, 1203, g_loadMessageLines_1100},
    {0x1104, 1204, g_loadMessageLines_1100},
    {0x1105, 1205, g_loadMessageLines_1100},
    {0x10010, 10116, g_loadMessageLines_10010},
    {0x10110, 10136, g_loadMessageLines_10110},
    {0x10300, 10150, g_loadMessageLines_10300},
    {0x10301, 10151, g_loadMessageLines_10301},
    {0x10302, 10152, g_loadMessageLines_10302},
    {0x10303, 10153, g_loadMessageLines_10303},
    {0x10400, 10160, g_loadMessageLines_10400},
    {0x10401, 10161, g_loadMessageLines_10401},
    {0x10500, 10200, g_loadMessageLines_10500},
    {0x10502, 10201, g_loadMessageLines_10500},
    {kFollowUp | 0x10503, 10204, g_loadMessageLines_10500},
    {0x10504, 10300, g_loadMessageLines_10504},
    {0x10505, 10205, g_loadMessageLines_10500},
    {0x10507, 10208, g_loadMessageLines_10500},
    {0x10508, 10211, g_loadMessageLines_10500},
    {0x1050A, 10213, g_loadMessageLines_10500},
    {0x1050B, 10216, g_loadMessageLines_10500},
    {0x1050D, 10218, g_loadMessageLines_10500},
    {0x1050E, 10221, g_loadMessageLines_10500},
    {0x10510, 10222, g_loadMessageLines_10500},
    {0x10511, 10225, g_loadMessageLines_10500},
    {0x10513, 10227, g_loadMessageLines_10500},
    {0x10515, 10230, g_loadMessageLines_10500},
    {0x10517, 10232, g_loadMessageLines_10500},
    {0x10519, 10235, g_loadMessageLines_10500},
    {0x1051B, 10236, g_loadMessageLines_10500},
    {0x1051C, 10239, g_loadMessageLines_10500},
    {0x1051D, 10240, g_loadMessageLines_10500},
    {0x1051F, 10243, g_loadMessageLines_10500},
    {0x10521, 10246, g_loadMessageLines_10500},
    {0x10522, 10248, g_loadMessageLines_10500},
    {0x10523, 10250, g_loadMessageLines_10500},
    {0x10524, 10251, g_loadMessageLines_10500},
    {0x10525, 10252, g_loadMessageLines_10500},
    {0x10527, 10255, g_loadMessageLines_10500},
    {0x10529, 10257, g_loadMessageLines_10500},
    {0x1052A, 10260, g_loadMessageLines_10500},
    {0x1052B, 10262, g_loadMessageLines_10500},
    {0x1052C, 10264, g_loadMessageLines_10500},
    {0x1052D, 10265, g_loadMessageLines_10500},
    {0x1052F, 10268, g_loadMessageLines_10500},
    {0x10530, 10270, g_loadMessageLines_10500},
    {0x11000, 11000, g_loadMessageLines_10500},
    {0x11002, 11002, g_loadMessageLines_10500},
    {0x11003, 11005, g_loadMessageLines_10500},
    {0x11004, 11007, g_loadMessageLines_10500},
    {0x11005, 11009, g_loadMessageLines_10500},
    {0x11007, 11012, g_loadMessageLines_10500},
    {0x11008, 11015, g_loadMessageLines_10500},
    {0x11009, 11017, g_loadMessageLines_10500},
    {0x1100A, 11019, g_loadMessageLines_10500},
    {0x1100B, 11021, g_loadMessageLines_10500},
    {0x1100C, 11050, g_loadMessageLines_1100C},
    {0x1100D, 11100, g_loadMessageLines_10500},
    {0x1100E, 11102, g_loadMessageLines_10500},
    {0x1100F, 11104, g_loadMessageLines_10500},
    {0x11010, 11106, g_loadMessageLines_10500},
    {0x11011, 11108, g_loadMessageLines_10500},
    {0x11012, 11110, g_loadMessageLines_10500},
    {0x11013, 11112, g_loadMessageLines_10500},
    {0x11014, 11114, g_loadMessageLines_10500},
    {0x11015, 11117, g_loadMessageLines_10500},
    {0x11016, 11119, g_loadMessageLines_10500},
    {0x11017, 11120, g_loadMessageLines_10500},
    {0x11018, 11122, g_loadMessageLines_10500},
    {0x1101A, 11125, g_loadMessageLines_10500},
    {0x1101B, 11127, g_loadMessageLines_10500},
    {0x1101D, 11130, g_loadMessageLines_10500},
    {0x1101E, 11132, g_loadMessageLines_10500},
    {0x1101F, 11134, g_loadMessageLines_10500},
    {0x11024, 11144, g_loadMessageLines_10500},
    {0x11026, 11147, g_loadMessageLines_10500},
    {0x11027, 11150, g_loadMessageLines_10500},
    {0x11028, 11152, g_loadMessageLines_10500},
    {0x11029, 11154, g_loadMessageLines_10500},
    {0x1102A, 11156, g_loadMessageLines_10500},
    {0x1102B, 11300, g_loadMessageLines_10500},
    {0x1102C, 11301, g_loadMessageLines_10500},
    {0x1102D, 11302, g_loadMessageLines_10500},
    {0x1102E, 11304, g_loadMessageLines_1102E},
    {0x11100, 11200, g_loadMessageLines_11100},
    {0x11101, 11201, g_loadMessageLines_11100},
    {0x11102, 11202, g_loadMessageLines_11100},
    {0x11103, 11203, g_loadMessageLines_11100},
    {0x11104, 11204, g_loadMessageLines_11100},
    {0x11105, 11205, g_loadMessageLines_11100},
    {0x20010, 20116, g_loadMessageLines_20010},
    {0x20110, 20136, g_loadMessageLines_20110},
    {0x20300, 20150, g_loadMessageLines_20300},
    {0x20301, 20151, g_loadMessageLines_20301},
    {0x20302, 20152, g_loadMessageLines_20302},
    {0x20303, 20153, g_loadMessageLines_20303},
    {0x20400, 20160, g_loadMessageLines_20400},
    {0x20401, 20161, g_loadMessageLines_20401},
    {0x20500, 20200, g_loadMessageLines_20500},
    {0x20502, 20201, g_loadMessageLines_20500},
    {kFollowUp | 0x20503, 20204, g_loadMessageLines_20500},
    {0x20504, 20300, g_loadMessageLines_20504},
    {0x20505, 20205, g_loadMessageLines_20500},
    {0x20507, 20208, g_loadMessageLines_20500},
    {0x20508, 20211, g_loadMessageLines_20500},
    {0x2050A, 20213, g_loadMessageLines_20500},
    {0x2050B, 20216, g_loadMessageLines_20500},
    {0x2050D, 20218, g_loadMessageLines_20500},
    {0x2050E, 20221, g_loadMessageLines_20500},
    {0x20510, 20222, g_loadMessageLines_20500},
    {0x20511, 20225, g_loadMessageLines_20500},
    {0x20513, 20227, g_loadMessageLines_20500},
    {0x20515, 20230, g_loadMessageLines_20500},
    {0x20517, 20232, g_loadMessageLines_20500},
    {0x20519, 20235, g_loadMessageLines_20500},
    {0x2051B, 20236, g_loadMessageLines_20500},
    {0x2051C, 20239, g_loadMessageLines_20500},
    {0x2051D, 20240, g_loadMessageLines_20500},
    {0x2051F, 20243, g_loadMessageLines_20500},
    {0x20521, 20246, g_loadMessageLines_20500},
    {0x20522, 20248, g_loadMessageLines_20500},
    {0x20523, 20250, g_loadMessageLines_20500},
    {0x20524, 20251, g_loadMessageLines_20500},
    {0x20525, 20252, g_loadMessageLines_20500},
    {0x20527, 20255, g_loadMessageLines_20500},
    {0x20529, 20257, g_loadMessageLines_20500},
    {0x2052A, 20260, g_loadMessageLines_20500},
    {0x2052B, 20262, g_loadMessageLines_20500},
    {0x2052C, 20264, g_loadMessageLines_20500},
    {0x2052D, 20265, g_loadMessageLines_20500},
    {0x2052F, 20268, g_loadMessageLines_20500},
    {0x20530, 20270, g_loadMessageLines_20500},
    {0x21000, 21000, g_loadMessageLines_20500},
    {0x21002, 21002, g_loadMessageLines_20500},
    {0x21003, 21005, g_loadMessageLines_20500},
    {0x21004, 21007, g_loadMessageLines_20500},
    {0x21005, 21009, g_loadMessageLines_20500},
    {0x21007, 21012, g_loadMessageLines_20500},
    {0x21008, 21015, g_loadMessageLines_20500},
    {0x21009, 21017, g_loadMessageLines_20500},
    {0x2100A, 21019, g_loadMessageLines_20500},
    {0x2100B, 21021, g_loadMessageLines_20500},
    {0x2100C, 21050, g_loadMessageLines_2100C},
    {0x2100D, 21100, g_loadMessageLines_20500},
    {0x2100E, 21102, g_loadMessageLines_20500},
    {0x2100F, 21104, g_loadMessageLines_20500},
    {0x21010, 21106, g_loadMessageLines_20500},
    {0x21011, 21108, g_loadMessageLines_20500},
    {0x21012, 21110, g_loadMessageLines_20500},
    {0x21013, 21112, g_loadMessageLines_20500},
    {0x21014, 21114, g_loadMessageLines_20500},
    {0x21015, 21117, g_loadMessageLines_20500},
    {0x21016, 21119, g_loadMessageLines_20500},
    {0x21017, 21120, g_loadMessageLines_20500},
    {0x21018, 21122, g_loadMessageLines_20500},
    {0x2101A, 21125, g_loadMessageLines_20500},
    {0x2101B, 21127, g_loadMessageLines_20500},
    {0x2101D, 21130, g_loadMessageLines_20500},
    {0x2101E, 21132, g_loadMessageLines_20500},
    {0x2101F, 21134, g_loadMessageLines_20500},
    {0x21024, 21144, g_loadMessageLines_20500},
    {0x21026, 21147, g_loadMessageLines_20500},
    {0x21027, 21150, g_loadMessageLines_20500},
    {0x21028, 21152, g_loadMessageLines_20500},
    {0x21029, 21154, g_loadMessageLines_20500},
    {0x2102A, 21156, g_loadMessageLines_20500},
    {0x2102B, 21300, g_loadMessageLines_20500},
    {0x2102C, 21301, g_loadMessageLines_20500},
    {0x2102D, 21302, g_loadMessageLines_20500},
    {0x2102E, 21304, g_loadMessageLines_2102E},
    {0x21100, 21200, g_loadMessageLines_21100},
    {0x21101, 21201, g_loadMessageLines_21100},
    {0x21102, 21202, g_loadMessageLines_21100},
    {0x21103, 21203, g_loadMessageLines_21100},
    {0x21104, 21204, g_loadMessageLines_21100},
    {0x21105, 21205, g_loadMessageLines_21100},
    {0x30010, 30116, g_loadMessageLines_30010},
    {0x30110, 30136, g_loadMessageLines_30110},
    {0x30300, 30150, g_loadMessageLines_30300},
    {0x30301, 30151, g_loadMessageLines_30301},
    {0x30302, 30152, g_loadMessageLines_30302},
    {0x30303, 30153, g_loadMessageLines_30303},
    {0x30400, 30160, g_loadMessageLines_30400},
    {0x30401, 30161, g_loadMessageLines_30401},
    {0x30500, 30200, g_loadMessageLines_30500},
    {0x30502, 30201, g_loadMessageLines_30500},
    {kFollowUp | 0x30503, 30204, g_loadMessageLines_30500},
    {0x30504, 30300, g_loadMessageLines_30504},
    {0x30505, 30205, g_loadMessageLines_30500},
    {0x30507, 30208, g_loadMessageLines_30500},
    {0x30508, 30211, g_loadMessageLines_30500},
    {0x3050A, 30213, g_loadMessageLines_30500},
    {0x3050B, 30216, g_loadMessageLines_30500},
    {0x3050D, 30218, g_loadMessageLines_30500},
    {0x3050E, 30221, g_loadMessageLines_30500},
    {0x30510, 30222, g_loadMessageLines_30500},
    {0x30511, 30225, g_loadMessageLines_30500},
    {0x30513, 30227, g_loadMessageLines_30500},
    {0x30515, 30230, g_loadMessageLines_30500},
    {0x30517, 30232, g_loadMessageLines_30500},
    {0x30519, 30235, g_loadMessageLines_30500},
    {0x3051B, 30236, g_loadMessageLines_30500},
    {0x3051C, 30239, g_loadMessageLines_30500},
    {0x3051D, 30240, g_loadMessageLines_30500},
    {0x3051F, 30243, g_loadMessageLines_30500},
    {0x30521, 30246, g_loadMessageLines_30500},
    {0x30522, 30248, g_loadMessageLines_30500},
    {0x30523, 30250, g_loadMessageLines_30500},
    {0x30524, 30251, g_loadMessageLines_30500},
    {0x30525, 30252, g_loadMessageLines_30500},
    {0x30527, 30255, g_loadMessageLines_30500},
    {0x30529, 30257, g_loadMessageLines_30500},
    {0x3052A, 30260, g_loadMessageLines_30500},
    {0x3052B, 30262, g_loadMessageLines_30500},
    {0x3052C, 30264, g_loadMessageLines_30500},
    {0x3052D, 30265, g_loadMessageLines_30500},
    {0x3052F, 30268, g_loadMessageLines_30500},
    {0x30530, 30270, g_loadMessageLines_30500},
    {0x31000, 31000, g_loadMessageLines_30500},
    {0x31002, 31002, g_loadMessageLines_30500},
    {0x31003, 31005, g_loadMessageLines_30500},
    {0x31004, 31007, g_loadMessageLines_30500},
    {0x31005, 31009, g_loadMessageLines_30500},
    {0x31007, 31012, g_loadMessageLines_30500},
    {0x31008, 31015, g_loadMessageLines_30500},
    {0x31009, 31017, g_loadMessageLines_30500},
    {0x3100A, 31019, g_loadMessageLines_30500},
    {0x3100B, 31021, g_loadMessageLines_30500},
    {0x3100C, 31050, g_loadMessageLines_3100C},
    {0x3100D, 31100, g_loadMessageLines_30500},
    {0x3100E, 31102, g_loadMessageLines_30500},
    {0x3100F, 31104, g_loadMessageLines_30500},
    {0x31010, 31106, g_loadMessageLines_30500},
    {0x31011, 31108, g_loadMessageLines_30500},
    {0x31012, 31110, g_loadMessageLines_30500},
    {0x31013, 31112, g_loadMessageLines_30500},
    {0x31014, 31114, g_loadMessageLines_30500},
    {0x31015, 31117, g_loadMessageLines_30500},
    {0x31016, 31119, g_loadMessageLines_30500},
    {0x31017, 31120, g_loadMessageLines_30500},
    {0x31018, 31122, g_loadMessageLines_30500},
    {0x3101A, 31125, g_loadMessageLines_30500},
    {0x3101B, 31127, g_loadMessageLines_30500},
    {0x3101D, 31130, g_loadMessageLines_30500},
    {0x3101E, 31132, g_loadMessageLines_30500},
    {0x3101F, 31134, g_loadMessageLines_30500},
    {0x31024, 31144, g_loadMessageLines_30500},
    {0x31026, 31147, g_loadMessageLines_30500},
    {0x31027, 31150, g_loadMessageLines_30500},
    {0x31028, 31152, g_loadMessageLines_30500},
    {0x31029, 31154, g_loadMessageLines_30500},
    {0x3102A, 31156, g_loadMessageLines_30500},
    {0x3102B, 31300, g_loadMessageLines_30500},
    {0x3102C, 31301, g_loadMessageLines_30500},
    {0x3102D, 31302, g_loadMessageLines_30500},
    {0x3102E, 31304, g_loadMessageLines_3102E},
    {0x31100, 31200, g_loadMessageLines_31100},
    {0x31101, 31201, g_loadMessageLines_31100},
    {0x31102, 31202, g_loadMessageLines_31100},
    {0x31103, 31203, g_loadMessageLines_31100},
    {0x31104, 31204, g_loadMessageLines_31100},
    {0x31105, 31205, g_loadMessageLines_31100},
    {-1, 0, 0}
};
/* Font names by player (row) and font (column). */
const char *g_loadFontNames[4][20] = {
    {"font000", "font001", "font002", "font003", "font004", "font005", "font006", "font007", "font008", "font009", "font010", "font011", "font012", "font013", "font014", "font015", "font016", "font017", "font018", "font019"},
    {"font100", "font101", "font102", "font103", "font104", "font105", "font106", "font107", "font108", "font109", "font110", "font111", "font112", "font113", "font114", "font115", "font116", "font117", "font118", "font119"},
    {"font200", "font201", "font202", "font203", "font204", "font205", "font206", "font207", "font208", "font209", "font210", "font211", "font212", "font213", "font214", "font215", "font216", "font217", "font218", "font219"},
    {"font300", "font301", "font302", "font303", "font304", "font305", "font306", "font307", "font308", "font309", "font310", "font311", "font312", "font313", "font314", "font315", "font316", "font317", "font318", "font319"}
};
}

/* A Digimon's save block: the data block of a beNDMWDegiData, one record per property of the
 * save. playerName[0] is 0xFFFF once the name has been converted to unicode. */
struct DegiSaveRecord {
    bool isUse; char pad1[3];
    int unique;
    char digimonName[32];
    unsigned short playerName[16];
    int level, hp, maxHp, mp, maxMp, xdata, bit;
    int deviceFolder[36];
    int diskFolder[12];
    bool cardList[50]; char pad294[2];
    int bankDevice[96];
    int bankBit;
    int powerSocket[3];
    int powerPocket[5];
    int mainSlot;
    int mainPocket[5];
    int subSlot;
    bool baseFlag[1024];
    bool baseFlagFolder[12];
    int baseCounter[16];
    bool baseIsUse[16];
    int baseLevel[16];
    int baseExp[16];
    int baseSkill[144];
    int baseUpcnt[176];
};


namespace Gap {
namespace Bec {

void beNDMWLoadIntf2TextOrder::configure(const char *line, const char *font, const char *text, int align, int color) {
    switch (align) {
    case 0:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->appendString("LEFT");
        _messenger->dispatchSelected("ALIGN");
        break;
    case 1:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->appendString("CENTER");
        _messenger->dispatchSelected("ALIGN");
        break;
    case 2:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->appendString("RIGHT");
        _messenger->dispatchSelected("ALIGN");
        break;
    }
    switch (color) {
    case 0:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->dispatchSelected("DEFAULTCOLOR");
        break;
    case 1:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->dispatchSelected("CANCELCOLOR");
        break;
    case 2:
        break;
    }
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(line);
    _messenger->appendString(font);
    _messenger->appendString(text);
    _messenger->dispatchSelected("TEXTSET");
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(line);
    _messenger->appendString(font);
    _messenger->appendString("SET");
    _messenger->dispatchSelected("SWITCH");
}

void beNDMWLoadIntf2TextOrder::publishLine(const char *line, const char *font) {
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(line);
    _messenger->appendString(font);
    _messenger->appendString("CLR");
    _messenger->dispatchSelected("SWITCH");
}

void beNDMWLoadIntf2TextOrder::configureFont(const char *line, int player, int fontIndex, const char *text, int align, int color) {
    configure(line, g_loadFontNames[player][fontIndex], text, align, color);
}

void beNDMWLoadIntf2TextOrder::clearFont(const char *line, int player, int fontIndex) {
    publishLine(line, g_loadFontNames[player][fontIndex]);
}

/* Shows the message at `index` of the table: its call number and the text script of its group. */
inline void beNDMWLoadIntf2TextOrder::callText(int index, int group) {
    g_txtCallNo = g_loadMessageTable[index].txtCallNo;
    g_mdlEntity = 0;
    switch (group) {
    case 0:
        _lua->runNamedChunk("txt_mem.lua", 0);
        break;
    case 0x1000:
    case 0x2000:
    case 0x3000:
        _lua->runNamedChunk("txt_Tar.lua", 0);
        break;
    }
}

void beNDMWLoadIntf2TextOrder::publishIdLines(int messageId, int withFollowUp) {
    int index = -1;
    int entry = 0;
    LoadMessage *message = g_loadMessageTable;
    for (;;) {
        if (message->id == -1) break;
        if ((message->id & kMessageIdMask) == messageId) { index = entry; break; }
        message++;
        entry++;
    }
    if (index != -1) {
        LoadMessageLine *line = g_loadMessageTable[index].lines;
        for (;;) {
            if (line->line == 0) break;
            publishLine(line->line, g_loadFontNames[line->player][line->fontIndex]);
            line++;
        }
        callText(index, messageId & 0xF000);
        if (withFollowUp == 1 && (g_loadMessageTable[index].id & kFollowUp)) {
            callText(++index, messageId & 0xF000);
        }
    }
}

void beNDMWLoadIntf2TextOrder::publishLineListOnly(int messageId) {
    int index = 0;
    LoadMessage *message = g_loadMessageTable;
    for (;;) {
        if ((message->id & kMessageIdMask) == messageId) break;
        message++;
        index++;
    }
    if (index != -1) {
        LoadMessageLine *line = g_loadMessageTable[index].lines;
        for (;;) {
            if (line->line == 0) break;
            publishLine(line->line, g_loadFontNames[line->player][line->fontIndex]);
            line++;
        }
    }
}

void beNDMWLoadIntf2TextOrder::configureUnicode(const char *line, int player, int fontIndex, beUnicodeObj *unicodeText, int align, int color) {

    _messenger->selectGroup("TEXTCTL");
    _messenger->appendObject(unicodeText);
    _messenger->appendInt(0x3F);
    _messenger->dispatchSelected("REPLACEUNKNOWN");
    const char *font = g_loadFontNames[player][fontIndex];
    switch (align) {
    case 0:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->appendString("LEFT");
        _messenger->dispatchSelected("ALIGN");
        break;
    case 1:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->appendString("CENTER");
        _messenger->dispatchSelected("ALIGN");
        break;
    case 2:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->appendString("RIGHT");
        _messenger->dispatchSelected("ALIGN");
        break;
    }
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString(line);
    _messenger->appendString(font);
    _messenger->appendObject(unicodeText);
    _messenger->dispatchSelected("TEXTSET");
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(line);
    _messenger->appendString(font);
    _messenger->appendString("SET");
    _messenger->dispatchSelected("SWITCH");
    switch (color) {
    case 0:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->dispatchSelected("DEFAULTCOLOR");
        return;
    case 1:
        _messenger->selectReceivers("TEXTCTL", 0, -1);
        _messenger->appendString(line);
        _messenger->appendString(font);
        _messenger->dispatchSelected("CANCELCOLOR");
    case 2:
        ;
    }
}

void beNDMWLoadIntf2MesWin::update() {
    if (_isWinOpen == 1) {
        if (_isSystemMes != 1) {
            if (_isCtrl == 1) {
                switch (_kindCtrl) {
                case 0:
                    switch (_statCtrl) {
                    case 0:
                        if (_curPoint == 0) {
                            _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_LINESL00");
                        } else {
                            _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_LINESL01");
                        }
                        _statCtrl = _statCtrl + 1;
                        break;
                    case 1: {
                        bePadData *pad = _padManager->getPadForPlayer(_ramNo);
                        int trigger = pad->_trigger;
                        int repeat = pad->_repeat;
                        int stick = pad->_lTrg | pad->_lRpt;
                        bool up = true;
                        if (!(stick & 1) && !((trigger | repeat) & 0x10)) up = false;
                        bool down = true;
                        if (!(stick & 4) && !((trigger | repeat) & 0x40)) down = false;
                        if (up) {
                            if (_curPoint == 1) {
                                _curPoint = 0;
                                _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_LINEUP00");
                                _statCtrl = 2;
                            }
                        } else if (down) {
                            if (_curPoint == 0) {
                                _curPoint = 1;
                                _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_LINEDW01");
                                _statCtrl = 3;
                            }
                        } else if (trigger & 0x4000) {
                            if (_curPoint == 0) {
                                _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_LINEON00");
                            } else {
                                _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_LINEON01");
                            }
                            _statCtrl = 4;
                        }
                        break;
                    }
                    case 2:
                        if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEUP00") == 0) _statCtrl = 1;
                        break;
                    case 3:
                        if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEDW01") == 0) _statCtrl = 1;
                        break;
                    case 4:
                        if (_curPoint == 0) {
                            if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEON00") == 0) {
                                requestMesErase();
                                _isSelect = 1;
                                _isCtrl = 0;
                            }
                        } else if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEON01") == 0) {
                            requestMesErase();
                            _isSelect = 1;
                            _isCtrl = 0;
                        }
                        break;
                    }
                    break;
                case 1:
                    switch (_statCtrl) {
                    case 0:
                        _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_NEXTSL00");
                        _statCtrl = _statCtrl + 1;
                        break;
                    case 1:
                        if (_padManager->getPadForPlayer(_ramNo)->_trigger & 0x4000) {
                            _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_NEXTON00");
                            _statCtrl = _statCtrl + 1;
                        }
                        break;
                    case 2:
                        if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_NEXTON00") == 0) {
                            requestMesErase();
                            _isSelect = 1;
                            _isCtrl = 0;
                        }
                        break;
                    }
                    break;
                }
            }
        } else {
            switch (_sysStat) {
            case 0:
                _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_WAIT");
                _sysStat = _sysStat + 1;
                break;
            case 1:
                break;
            }
        }
        if (_isMesCom == 1) {
            if (_isSystemMes == 1) {
                _textOrder->publishIdLines(_sysMesNo, 1);
            } else if (_isMesErase == 0) {
                _isDisp = 1;
                _textOrder->publishIdLines(_mesNo, 1);
            } else {
                int line = 0;
                do {
                    _textOrder->clearFont("CHRSELFONT06", _ramNo, line);
                    line += 1;
                } while (line < 4);
                line = 4;
                do {
                    _textOrder->clearFont("CHRSELFONT16", _ramNo, line - 4);
                    line += 1;
                } while (line < 6);
                _isMesErase = 0;
                _isDisp = 0;
                if (_isWinClose == 1) {
                    _isWinOpen = 0;
                }
            }
            _isMesCom = 0;
        }
    }
}

bool beNDMWLoadIntf2MesWin::isSequencePlaying(int player, const char *target, const char *sequence) {
    _messenger->selectReceivers("MODELCTRL", target, player);
    _messenger->appendString(sequence);
    _messenger->dispatchSelected("ISSEQNAME");
    return _messenger->getBool(0);
}

void beNDMWLoadIntf2MesWin::requestOpen() {
    _isWinOpen = 1;
    _isWinClose = 0;
    _isSelect = 0;
    _isCtrl = 0;
    _isSystemMes = 0;
    _isMesErase = 0;
    _isMesCom = 0;
}

void beNDMWLoadIntf2MesWin::requestClose() {
    requestMesErase();
    _isWinClose = 1;
}

void beNDMWLoadIntf2MesWin::requestMessage(int messageNo) {
    _isMesCom = 1;
    _mesNo = messageNo;
}

void beNDMWLoadIntf2MesWin::requestQuestion(int messageNo, int cursor) {
    _isMesCom = 1;
    _isCtrl = 1;
    _mesNo = messageNo;
    _curPoint = cursor;
    _statCtrl = 0;
    _kindCtrl = 0;
}

void beNDMWLoadIntf2MesWin::requestPrompt(int messageNo) {
    _isMesCom = 1;
    _isCtrl = 1;
    _mesNo = messageNo;
    _statCtrl = 0;
    _kindCtrl = 1;
}

void beNDMWLoadIntf2MesWin::cancel() {
    _isCtrl = 0;
    _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_WAIT");
    requestMesErase();
}

/* Whether a question or prompt is still waiting for the player. */
bool beNDMWLoadIntf2MesWin::getIsCtrl()
{
    return _isCtrl;
}

int beNDMWLoadIntf2MesWin::getCurPoint()
{
    return _curPoint;
}

void beNDMWLoadIntf2MesWin::requestMesErase() {
    _isMesErase = 1;
    _isMesCom = 1;
}

void beNDMWLoadIntf2MesWin::requestSystemMessage(int messageNo) {
    _isMesCom = 1;
    _isSystemMes = 1;
    _sysMesNo = messageNo;
    _sysStat = 0;
}

void beNDMWLoadIntf2MesWin::endSystemMessage() {
    _isSystemMes = 0;
    if (_isDisp == 1) {
        if (_isCtrl == 1) {
            switch (_kindCtrl) {
            case 0:
                requestQuestion(_mesNo, _curPoint);
                return;
            case 1:
                requestPrompt(_mesNo);
                return;
            }
        } else {
            requestMessage(_mesNo);
        }
    } else {
        requestMesErase();
    }
}
}
}

/* The interface's const accessor for its memory-card utility; it takes the interface by reference, as
 * a member function takes `this`. The compiler does not reuse a loop guard's read of a const object
 * in the loop's body, so the loop below loads the utility again for each use. */
static inline beNDMWMcUtilCtrl *mcUtilCtrl(const beNDMWLoadCtrl2CommonIntf &intf) { return intf._mcUtilCtrl.p; }

namespace Gap {
namespace Bec {

void beNDMWLoadCtrl2CommonIntf::updateCutConnect() {
    mcUtilCtrl(*this)->update();
    _flagWork->get(0)->_isCutConnect = 0;
    _flagWork->get(1)->_isCutConnect = 0;
    _flagWork->get(2)->_isCutConnect = 0;
    _flagWork->get(3)->_isCutConnect = 0;
    for (int slot = 0; slot < mcUtilCtrl(*this)->_slot->getCount(); slot++) {
        if (mcUtilCtrl(*this)->_slot->get(slot)->_isConnect == 0) {
            for (int slotPlayer = 0; slotPlayer < _slotSaveData->getCount(); slotPlayer++) {
                if (slot == _slotSaveData->get(slotPlayer)->_connectNO) {
                    igIntList *accessList = _slotSaveData->get(slotPlayer)->_accessPlList.p;
                    for (int k = 0; k < accessList->_count; k++) {
                        _flagWork->get(accessList->get(k))->_isCutConnect = 1;
                    }
                }
            }
        }
    }
}

int beNDMWLoadCtrl2CommonIntf::stepNoticeQuestion(int player, beNDMWLoadIntf2MesWin *mesWin, int promptNo, int questionNo, int cursor, int depth) {
    beNDMWLoadSavePlWork *work;

    int result = 0;
    int state = 0;
    switch (depth) {
    case 0:
        state = _flagWork->get(player)->_sysStat0;
        break;
    case 1:
        state = _flagWork->get(player)->_sysStat1;
        break;
    case 2:
        state = _flagWork->get(player)->_sysStat2;
        break;
    case 3:
        state = _flagWork->get(player)->_sysStat3;
        break;
    }
    switch (state) {
    case 0:
        mesWin->requestPrompt(promptNo);
        state += 1;
        break;
    case 1:
        if (mesWin->getIsCtrl() == 0) {
            state += 1;
        }
        break;
    case 2:
        mesWin->requestQuestion(questionNo, cursor);
        state += 1;
        break;
    case 3:
        if (mesWin->getIsCtrl() == 0) {
            int point = mesWin->getCurPoint();
            switch (point) {
            case 0:
                result = 1;
                break;
            case 1:
                result = 2;
                break;
            }
        }
        break;
    }
    switch (depth) {
    case 0:
        work = _flagWork->get(player);
        setStage(work, state);
        break;
    case 1:
        work = _flagWork->get(player);
        setStageStep(work, state);
        break;
    case 2:
        work = _flagWork->get(player);
        setStageSubStep(work, state);
        break;
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepCheckMemoryCard(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    beNDMWMcUtilCtrl *util;
    int result = 0;
    int state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
    switch (state) {
    case 0:
        _mcUtilCtrl->request(3, slot);
        state += 1;
        break;
    case 1:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case 2: state += 1; break;
            default: result = 2; break;
            }
        }
        break;
    case 2:
        _mcUtilCtrl->request(1, slot);
        state += 1;
        break;
    case 3:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case 2: result = 1; break;
            default: result = 2; break;
            }
        }
        break;
    }
    switch (depth) {
    case 0: {
        beNDMWLoadSavePlWork *r = _flagWork->get(player);
        setStage(r, state);
        break; }
    case 1: {
        beNDMWLoadSavePlWork *r = _flagWork->get(player);
        setStageStep(r, state);
        break; }
    case 2: {
        beNDMWLoadSavePlWork *r = _flagWork->get(player);
        setStageSubStep(r, state);
        break; }
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}
}
}

extern "C" {
PlayerModelRow g_playerModelRow[17] = {
    {"p_agumon", "SQ_agumonOPEN", "SQ_p_agumon"},
    {"p_vmon", "SQ_vmonOPEN", "SQ_p_vmon"},
    {"p_girumon", "SQ_girumonOPEN", "SQ_p_girumon"},
    {"p_dorumon", "SQ_dorumonOPEN", "SQ_p_dorumon"},
    {"p_weregaru", "SQ_weregaruOPEN", "SQ_p_weregaru"},
    {"p_hekabut", "SQ_hekabutOPEN", "SQ_p_hekabut"},
    {"p_wargrey", "SQ_wargreyOPEN", "SQ_p_wargrey"},
    {"p_angelr", "SQ_angelrOPEN", "SQ_p_angelr"},
    {"p_beelzeb", "SQ_beelzebOPEN", "SQ_p_beelzeb"},
    {"p_alpha", "SQ_alphaOPEN", "SQ_p_alpha"},
    {"p_bwargrey", "SQ_bwargreyOPEN", "SQ_p_bwargrey"},
    {"p_impdrafm", "SQ_impdrafmOPEN", "SQ_p_impdrafm"},
    {"p_impdrapm", "SQ_impdrapmOPEN", "SQ_p_impdrapm"},
    {"p_metalgaru", "SQ_metalgaruOPEN", "SQ_p_metalgaru"},
    {"p_dukecrim", "SQ_dukecrimOPEN", "SQ_p_dukecrim"},
    {"p_susanoo", "SQ_susanooOPEN", "SQ_p_susanoo"},
    {"", "SQ_nofaceOPEN", "SQ_p_noface"}
};
}

namespace Gap {
namespace Bec {

int beNDMWLoadCtrl2CommonIntf::stepCreateSaveFile(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    int result = 0;
    int state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
    beNDMWMcUtilCtrl *util;
    switch (state) {
    case 0: {
        int messageNo = -1;
        switch (_kindHard) {
        case 0: messageNo = (player << 16) | 0x1003; break;
        case 1: messageNo = (player << 16) | 0x2003; break;
        case 2: messageNo = (player << 16) | 0x3003; break;
        }
        mesWin->requestMessage(messageNo);
        _mcUtilCtrl->request(6, slot);
        state += 1;
        break;
    }
    case 1:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case 2: state += 1; break;
            default: result = 2; break;
            }
        }
        break;
    case 2:
        _mcUtilCtrl->request(0, slot);
        _inforam->startTimer("MakeDataTime", 0xB2D05E00ULL);
        state += 1;
        break;
    case 3:
        if (_mcUtilCtrl->_slot->get(slot)->_isConnect == 1) {
            if (_inforam->isTimerExpired("MakeDataTime") != 1) break;
            state += 1;
        } else {
            state += 1;
        }
    case 4:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case 2: result = 1; break;
            default: result = 2; break;
            }
        }
        break;
    }
    beNDMWLoadSavePlWork *work;
    switch (depth) {
    case 0:
        work = _flagWork->get(player);
        setStage(work, state);
        break;
    case 1:
        work = _flagWork->get(player);
        setStageStep(work, state);
        break;
    case 2:
        work = _flagWork->get(player);
        setStageSubStep(work, state);
        break;
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepReadMedia(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    unsigned short *unicodeText;

    int result = 0;
    int state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
    int charIndex;
    switch (state) {
    case 0:
        _mcUtilCtrl->request(4, slot);
        state += 1;
        break;
    case 1:
        if (_mcUtilCtrl->_isResult == 1) {
            switch (_mcUtilCtrl->_result) {
            case 2: {
                result = 1;
                igSmartPointer<beNDMWLoadSlotPlayer> slotPlayer = beNDMWLoadSlotPlayer::_instantiateRefFromPool(userPool(this));
                for (int i = 0; i < 4; i++) {
                    igSmartPointer<beNDMWDegiData> degi = beNDMWDegiData::_instantiateRefFromPool(userPool(this));
                    slotPlayer->_saveDataList->append(degi);
                }
                slotPlayer->readFromBuffer(_mcUtilCtrl->_svData->_data);
                slotPlayer->_connectNO = slot;
                slotPlayer->_accessPlList->append(player);
                _slotSaveData->append(slotPlayer);
                for (int j = 0; j < 4; j++) {
                    igSmartPointer<beNDMWDegiData> degi(slotPlayer->_saveDataList->get(j));
                    if (degi->_isUse == 1 && degi->_dmNameUni[0] != 0xFFFF) {
                        unsigned short *digimonName = (unsigned short *)(const char *)degi->_dmName;
                        beFont *font = (beFont *)_insight->getManagerByType(beFont::getClassMeta());
                        igSmartPointer<beUnicodeObj> str(font->convertToUnicode((const char *)digimonName));
                        unicodeText = str->_buffer;
                        for (charIndex = 0; ; ) {
                            degi->_dmNameUni[charIndex + 1] = unicodeText[charIndex];
                            if (unicodeText[charIndex] == 0) break;
                            charIndex++;
                            if (charIndex >= 8) break;
                        }
                        for (; charIndex < 8; charIndex++) {
                            degi->_dmNameUni[charIndex + 1] = 0;
                        }
                        degi->_dmNameUni[0] = 0xFFFF;
                    }
                }
                _flagWork->get(player)->_haveSaveData = slotPlayer.p;
                break;
            }
            default:
                result = 2;
                break;
            }
        }
        break;
    }
    beNDMWLoadSavePlWork *work;
    switch (depth) {
    case 0:
        work = _flagWork->get(player);
        setStage(work, state);
        break;
    case 1:
        work = _flagWork->get(player);
        setStageStep(work, state);
        break;
    case 2:
        work = _flagWork->get(player);
        setStageSubStep(work, state);
        break;
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepWriteSaveData(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int saveIndex, int depth) {
    beNDMWLoadSavePlWork *work;
    int result = 0;
    int state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
    switch (state) {
    case 0:
        _flagWork->get(player)->_haveSaveData->writeToBuffer(_mcUtilCtrl->_svData->_data, saveIndex, _gameUseData->get(player));
        _mcUtilCtrl->request(5, slot);
        _inforam->startTimer("SaveDataTime", 0xB2D05E00ULL);
        state += 1;
        break;
    case 1:
        if (_mcUtilCtrl->_slot->get(slot)->_isConnect == 1) {
            if (_inforam->isTimerExpired("SaveDataTime") != 1) break;
            state += 1;
        } else {
            state += 1;
        }
    case 2: {
        beNDMWMcUtilCtrl *util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case 2: result = 1; _flagWork->get(player)->_haveSaveData->_saveDataList->get(saveIndex)->copyFrom(_gameUseData->get(player)); break;
            default: result = 2; break;
            }
        }
        break;
    }
    }
    switch (depth) {
    case 0:
        work = _flagWork->get(player);
        setStage(work, state);
        break;
    case 1:
        work = _flagWork->get(player);
        setStageStep(work, state);
        break;
    case 2:
        work = _flagWork->get(player);
        setStageSubStep(work, state);
        break;
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepFormatMemoryCard(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    int result = 0;
    int state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
    switch (state) {
    case 0:
        _mcUtilCtrl->request(2, slot);
        state++;
        _mcUtilCtrl->_isFormatRun = 1;
        break;
    case 1: {
        beNDMWMcUtilCtrl *util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) { case 2: result = 1; break; default: result = 2; break; }
        }
        break;
    }
    }
    switch (depth) {
    case 0: {
        beNDMWLoadSavePlWork *work = _flagWork->get(player);
        setStage(work, state);
        break;
    }
    case 1: {
        beNDMWLoadSavePlWork *work = _flagWork->get(player);
        setStageStep(work, state);
        break;
    }
    case 2: {
        beNDMWLoadSavePlWork *work = _flagWork->get(player);
        setStageSubStep(work, state);
        break;
    }
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

void beNDMWLoadCtrl2CommonIntf::giveCtrlTo(int player) {
    beNDMWLoadSavePlWork *work;
    int i = 0;
    do {
        work = _flagWork->get(i);
        setStage(work, 1);
        _flagWork->get(i)->_isCtrl = 0;
        _flagWork->get(i)->_sysCount0 = 60;
        i++;
    } while (i < 4);
    work = _flagWork->get(player);
    setStage(work, 0);
    _flagWork->get(player)->_isCtrl = 1;
    _flagWork->get(player)->_sysCount0 = 0;
}

void beNDMWLoadCtrl2CommonIntf::startUtilFor(int player, int state) {
    beNDMWLoadSavePlWork *work;
    for (int i = 0; i < 4; i++) {
        work = _flagWork->get(i);
        setStage(work, 1);
        _flagWork->get(i)->_isCtrl = 0;
        if (_flagWork->get(i)->_sysCount0 <= 0) _flagWork->get(i)->_sysCount0 = 10;
    }
    work = _flagWork->get(player);
    setStage(work, state);
    _flagWork->get(player)->_isCtrl = 1;
    _flagWork->get(player)->_sysCount0 = 0;
    _utilUsePlNo = player;
}

void beNDMWLoadCtrl2CommonIntf::removeAccessPlayer(int player) {
    bool found = false;
    beNDMWLoadSlotPlayerList *slotPlayers = _slotSaveData;
    for (int i = slotPlayers->getCount() - 1; i >= 0; i--) {
        beNDMWLoadSlotPlayer *slotPlayer = slotPlayers->get(i);
        for (int j = 0; j < slotPlayer->_accessPlList->getCount(); j++) {
            if (player == slotPlayer->_accessPlList->get(j)) {
                slotPlayer->_accessPlList->remove(j);
                found = true;
                break;
            }
        }
        if (found == true) break;
    }
    if (found == true) {
        for (int i = slotPlayers->getCount() - 1; i >= 0; i--) {
            if (slotPlayers->get(i)->_accessPlList->getCount() == 0) {
                slotPlayers->remove(i);
            }
        }
    }
}
}
}

/* Empties a property list before it is filled again. */
static inline void ClearList(igObjectList *list) {
    if (list->getCount() > 0) {
        list->removeAll();
    }
}

/* A property list's values, copied into the save record. */
static inline void ReadBools(bool *values, const igBoolList *list) {
    for (int i = 0; i < list->getCount(); i++) {
        values[i] = list->get(i);
    }
}

static inline void ReadInts(int *values, const igIntList *list) {
    for (int i = 0; i < list->getCount(); i++) {
        values[i] = list->get(i);
    }
}

/* Where each of the list's first `count` items stands in `folder`, -1 for an empty place. */
static inline void FindIndices(int *indices, igObjectList *folder, const igObjectList *list, int count) {
    for (int i = 0; i < count; i++) {
        igObject *item = list->get(i);
        if (item == 0) {
            indices[i] = -1;
        } else {
            indices[i] = folder->find(item, 0);
        }
    }
}

/* The same for the whole list. */
static inline void FindIndices(int *indices, igObjectList *folder, const igObjectList *list) {
    for (int i = 0; i < list->getCount(); i++) {
        igObject *item = list->get(i);
        if (item == 0) {
            indices[i] = -1;
        } else {
            indices[i] = folder->find(item, 0);
        }
    }
}

/* The same for the list's first place alone. */
static inline void FindFirstIndex(int &index, igObjectList *folder, const igObjectList *list) {
    igObject *item = list->get(0);
    if (item == 0) {
        index = -1;
    } else {
        index = folder->find(item, 0);
    }
}

/* The list's item ids, the rest of `ids` set to -1; `isCut` first cuts the list to `capacity`. */
static inline void ReadIds(int *ids, igObjectList *list, int capacity, bool isCut) {
    if (isCut && list->getCount() > capacity) {
        list->setCount(capacity);
    }
    int i;
    for (i = 0; i < list->getCount(); i++) {
        ids[i] = ((beNDMWItemBase *)list->get(i))->pack();
    }
    for (; i < capacity; i++) {
        ids[i] = -1;
    }
}

/* The lists a Digimon's properties hold. */
static inline igObjectList *FolderList(beDataObjList *player, const char *name) {
    return player->searchObjectList(name)->_data;
}

static inline igBoolList *BoolList(beDataObjList *player, const char *name) {
    return player->searchBoolList(name)->_data;
}

static inline igIntList *IntList(beDataObjList *player, const char *name) {
    return player->searchIntList(name)->_data;
}

namespace Gap {
namespace Bec {

void beNDMWDegiData::copyFrom(beNDMWDegiData *src) {
    memcpy(_data, src->_data, _dataSize);
    updateFieldsFromData();
}

void beNDMWDegiData::updateFieldsFromData() {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    _isUse = record->isUse;
    _lv = record->level;
    _hp = record->hp;
    _maxHp = record->maxHp;
    _mp = record->mp;
    _maxMp = record->maxMp;
    _dmkind = record->digimonName;
    _dmName = (const char *)record->playerName;
    /* matching construct: the copy walks its place in the object by hand; written as _dmNameUni[i], two pointer
     * steps change places. */
    int i;
    unsigned short *name = record->playerName;
    i = 0;
    char *place = (char *)this;
    _id = record->unique;
    do {
        unsigned short letter = *name;
        if (letter == 0) break;
        ((beNDMWDegiData *)place)->_dmNameUni[0] = letter;
        i++;
        name++;
        place += sizeof(unsigned short);
    } while (i < 9);
    for (; i < 9; i++) {
        _dmNameUni[i] = 0;
    }
}


void beNDMWDegiData::loadFromBuffer(const char *buffer) {
    memcpy(_data, buffer, _dataSize);
    updateFieldsFromData();
}

void beNDMWDegiData::loadFromProperties(beDataObjList *player) {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    record->isUse = player->searchBool("ISUSE")->_data;
    record->unique = player->searchInt("UNIQUE")->_data;
    record->level = player->searchInt("LEVEL")->_data;
    record->hp = player->searchInt("HP")->_data;
    record->maxHp = player->searchInt("MHP")->_data;
    record->mp = player->searchInt("MP")->_data;
    record->maxMp = player->searchInt("MMP")->_data;
    igObjectList *names = FolderList(player, "PLAYERNAME");
    if (names->getCount() != 0) {
        igSmartPointer<beUnicodeObj> playerName((beUnicodeObj *)names->get(0));
        const unsigned short *text = playerName->_buffer;
        unsigned short *savedName = record->playerName;
        int i;
        for (i = 0;; i++) {
            savedName[i + 1] = text[i];
            if (text[i] == 0) break;
        }
        for (; i < 8; i++) {
            savedName[i + 1] = 0;
        }
        savedName[0] = 0xffff;
    }
    const char *digimonName = player->searchString("DIGIMONNAME")->_data;
    if (digimonName != 0) strcpy(record->digimonName, digimonName);
    record->xdata = player->searchInt("XDATA")->_data;
    record->bit = player->searchInt("BIT")->_data;
    ReadIds(record->deviceFolder, FolderList(player, "DEVICEFOLDER"), 36, true);
    ReadIds(record->diskFolder, FolderList(player, "DISKFOLDER"), 12, true);
    ReadBools(record->cardList, BoolList(player, "CARDLIST"));
    ReadIds(record->bankDevice, FolderList(player, "BANKDEVICE"), 96, false);
    record->bankBit = player->searchInt("BANKBIT")->_data;
    FindIndices(record->powerSocket, FolderList(player, "DEVICEFOLDER"), FolderList(player, "POWERSOCKET"), 3);
    FindIndices(record->powerPocket, FolderList(player, "DEVICEFOLDER"), FolderList(player, "POWERPOCKET"), 5);
    FindFirstIndex(record->mainSlot, FolderList(player, "DEVICEFOLDER"), FolderList(player, "MAINSLOT"));
    FindIndices(record->mainPocket, FolderList(player, "DEVICEFOLDER"), FolderList(player, "MAINPOCKET"));
    FindFirstIndex(record->subSlot, FolderList(player, "DEVICEFOLDER"), FolderList(player, "SUBSLOT"));
    ReadBools(record->baseFlag, BoolList(player, "BASE_FLAG"));
    ReadBools(record->baseFlagFolder, BoolList(player, "BASE_FLAGFOLDER"));
    ReadInts(record->baseCounter, IntList(player, "BASE_COUNTER"));
    ReadBools(record->baseIsUse, BoolList(player, "BASE_ISUSE"));
    ReadInts(record->baseLevel, IntList(player, "BASE_LEVEL"));
    ReadInts(record->baseExp, IntList(player, "BASE_EXP"));
    ReadInts(record->baseSkill, IntList(player, "BASE_SKILL"));
    ReadInts(record->baseUpcnt, IntList(player, "BASE_UPCNT"));
    updateFieldsFromData();
}
}
}

/* The pool `owner` creates its objects in: its own, or the default selector's. */
static inline igMemoryPool *itemPool(igObject *owner) {
    igMemoryPool *pool = owner->getMemoryPool();
    return g_useOwnerAllocator != 0 ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
}

namespace Gap {
namespace Bec {

igSmartPointer<beNDMWItemBase> beNDMWDegiData::createItem(int id) {
    int kind = (id >> 12) & 0xF;
    if (kind == 0) {
        {
            igSmartPointer<beNDMWItemWeapon> item = beNDMWItemWeapon::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item);
        }
    } else if (kind == 1) {
        {
            igSmartPointer<beNDMWItemBlueArmor> item = beNDMWItemBlueArmor::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item);
        }
    } else if (kind == 2) {
        {
            igSmartPointer<beNDMWItemYellowArmor> item = beNDMWItemYellowArmor::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item);
        }
    } else if (kind == 3) {
        {
            igSmartPointer<beNDMWItemAbilityChip> item = beNDMWItemAbilityChip::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item);
        }
    } else if (kind == 4) {
        {
            igSmartPointer<beNDMWItemDisk> item = beNDMWItemDisk::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item);
        }
    } else {
        return 0;
    }
}

void beNDMWDegiData::storeToProperties(beDataObjList *player, beFont *font) {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    player->searchBool("ISUSE")->_data = record->isUse;
    player->searchInt("UNIQUE")->_data = record->unique;
    player->searchInt("LEVEL")->_data = record->level;
    player->searchInt("HP")->_data = record->hp;
    player->searchInt("MHP")->_data = record->maxHp;
    player->searchInt("MP")->_data = record->mp;
    player->searchInt("MMP")->_data = record->maxMp;
    char *digimonName = record->digimonName;
    beDataObjString *nameRecord = player->searchString("DIGIMONNAME");
    nameRecord->_data = digimonName;
    igObjectList *playerNameList = player->searchObjectList("PLAYERNAME")->_data;
    ClearList(playerNameList);
    {
    igSmartPointer<beUnicodeObj> nameText = beUnicodeObj::_instantiateRefFromPool(itemPool(this));
    nameText->allocateBuffer(8);
    unsigned short *text = nameText->_buffer;
    unsigned short *savedName = record->playerName;
    if (savedName[0] != 0xffff) {
        igSmartPointer<beUnicodeObj> converted(font->convertToUnicode(_dmName));
        unsigned short *convertedText = converted->_buffer;
        int i = 0;
        for (; i < 8; i++) {
            text[i] = convertedText[i];
            if (convertedText[i] == 0)
                break;
        }
        for (; i < 8; i++)
            text[i] = 0;
    } else {
        int i = 0;
        for (; i < 8; i++) {
            text[i] = (savedName + 1)[i];
            if (text[i] == 0)
                break;
        }
        for (; i < 8; i++)
            text[i] = 0;
    }
    playerNameList->append(nameText);
    }
    player->searchInt("XDATA")->_data = record->xdata;
    player->searchInt("BIT")->_data = record->bit;
    igObjectList *deviceFolderList = player->searchObjectList("DEVICEFOLDER")->_data;
    ClearList(deviceFolderList);
    for (int i = 0; i < 36; i++) {
        int id = record->deviceFolder[i];
        if (id == -1)
            break;
        igSmartPointer<beNDMWItemBase> item(createItem(id));
        deviceFolderList->append(item);
    }
    igObjectList *diskFolderList = player->searchObjectList("DISKFOLDER")->_data;
    ClearList(diskFolderList);
    for (int i = 0; i < 12; i++) {
        int id = record->diskFolder[i];
        if (id == -1)
            break;
        igSmartPointer<beNDMWItemBase> item(createItem(id));
        diskFolderList->append(item);
    }
    igBoolList *cardList = player->searchBoolList("CARDLIST")->_data;
    for (int i = 0; i < 50; i++) {
        bool value = record->cardList[i];
        cardList->set(i, value);
    }
    igObjectList *bankDeviceList = player->searchObjectList("BANKDEVICE")->_data;
    ClearList(bankDeviceList);
    for (int i = 0; i < 96; i++) {
        int id = record->bankDevice[i];
        if (id == -1)
            break;
        igSmartPointer<beNDMWItemBase> item(createItem(id));
        bankDeviceList->append(item);
    }
    player->searchInt("BANKBIT")->_data = record->bankBit;
    igObjectList *powerSocketList = player->searchObjectList("POWERSOCKET")->_data;
    ClearList(powerSocketList);
    for (int i = 0; i < 3; i++) {
        int id = record->powerSocket[i];
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)player->searchObjectList("DEVICEFOLDER")->_data->get(id));
            powerSocketList->append(item);
        } else {
            powerSocketList->append(0);
        }
    }
    igObjectList *powerPocketList = player->searchObjectList("POWERPOCKET")->_data;
    ClearList(powerPocketList);
    for (int i = 0; i < 5; i++) {
        int id = record->powerPocket[i];
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)player->searchObjectList("DEVICEFOLDER")->_data->get(id));
            powerPocketList->append(item);
        } else {
            powerPocketList->append(0);
        }
    }
    igObjectList *mainSlotList = player->searchObjectList("MAINSLOT")->_data;
    ClearList(mainSlotList);
    {
        int id = record->mainSlot;
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)player->searchObjectList("DEVICEFOLDER")->_data->get(id));
            mainSlotList->append(item);
        } else {
            mainSlotList->append(0);
        }
    }
    igObjectList *mainPocketList = player->searchObjectList("MAINPOCKET")->_data;
    ClearList(mainPocketList);
    for (int i = 0; i < 5; i++) {
        int id = record->mainPocket[i];
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)player->searchObjectList("DEVICEFOLDER")->_data->get(id));
            mainPocketList->append(item);
        } else {
            mainPocketList->append(0);
        }
    }
    igObjectList *subSlotList = player->searchObjectList("SUBSLOT")->_data;
    int subSlotId = record->subSlot;
    ClearList(subSlotList);
    if (subSlotId != -1) {
        igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)player->searchObjectList("DEVICEFOLDER")->_data->get(subSlotId));
        subSlotList->append(item);
    } else {
        subSlotList->append(0);
    }
    igBoolList *baseFlagList = player->searchBoolList("BASE_FLAG")->_data;
    for (int i = 0; i < 1024; i++) {
        bool value = record->baseFlag[i];
        baseFlagList->set(i, value);
    }
    igBoolList *baseFlagFolderList = player->searchBoolList("BASE_FLAGFOLDER")->_data;
    for (int i = 0; i < 12; i++) {
        bool value = record->baseFlagFolder[i];
        baseFlagFolderList->set(i, value);
    }
    igIntList *baseCounterList = player->searchIntList("BASE_COUNTER")->_data;
    for (int i = 0; i < 16; i++) {
        int value = record->baseCounter[i];
        baseCounterList->set(i, value);
    }
    igBoolList *baseIsUseList = player->searchBoolList("BASE_ISUSE")->_data;
    for (int i = 0; i < 16; i++) {
        bool value = record->baseIsUse[i];
        baseIsUseList->set(i, value);
    }
    igIntList *baseLevelList = player->searchIntList("BASE_LEVEL")->_data;
    for (int i = 0; i < 16; i++) {
        int value = record->baseLevel[i];
        baseLevelList->set(i, value);
    }
    igIntList *baseExpList = player->searchIntList("BASE_EXP")->_data;
    for (int i = 0; i < 16; i++) {
        int value = record->baseExp[i];
        baseExpList->set(i, value);
    }
    igIntList *baseSkillList = player->searchIntList("BASE_SKILL")->_data;
    for (int i = 0; i < 144; i++) {
        int value = record->baseSkill[i];
        baseSkillList->set(i, value);
    }
    igIntList *baseUpcntList = player->searchIntList("BASE_UPCNT")->_data;
    for (int i = 0; i < 176; i++) {
        baseUpcntList->set(i, record->baseUpcnt[i]);
    }
}

void beNDMWLoadSlotPlayer::writeToBuffer(char *buffer, int replaceIndex, beNDMWDegiData *replacement) {
    char *position = buffer;
    int size;
    const char *data;
    for (int i = 0; i < _saveDataList->getCount(); i++) {
        if (i == replaceIndex) {
            data = replacement->_data;
            size = replacement->_dataSize;
        } else {
            data = _saveDataList->get(i)->_data;
            size = _saveDataList->get(i)->_dataSize;
        }
        memcpy(position, data, size);
        position += size;
    }
}

void beNDMWLoadSlotPlayer::readFromBuffer(const char *buffer) {
    for (int i = 0; i < _saveDataList->getCount(); i++) {
        _saveDataList->get(i)->loadFromBuffer(buffer);
        buffer += _saveDataList->get(i)->_dataSize;
    }
}

void beNDMWMcUtilCtrl::init(beMessenger *messenger, int kindHard) {
    int i;

    _messenger = messenger;
    _isRun = 0;
    _isResult = 0;
    _isRdy = 0;
    switch (kindHard) {
    case 0:
        for (i = 0; i < 5; i++) {
            igSmartPointer<beNDMWMcSlotPS2> slot = beNDMWMcSlotPS2::_instantiateRefFromPool(userPool(this));
            _slot->append(slot);
        }
        return;
    case 1:
        for (i = 0; i < 2; i++) {
            igSmartPointer<beNDMWMcSlotGC> slot = beNDMWMcSlotGC::_instantiateRefFromPool(userPool(this));
            _slot->append(slot);
        }
        return;
    case 2:
        for (i = 0; i < 9; i++) {
            igSmartPointer<beNDMWMcSlotXbox> slot = beNDMWMcSlotXbox::_instantiateRefFromPool(userPool(this));
            _slot->append(slot);
        }
        break;
    }
}

void beNDMWMcUtilCtrl::generate() {
    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
    _messenger->appendInt(4);
    _messenger->dispatchSelected("GENERATE");
    if (_messenger->getBoolCount() > 0) {
        _isUseUtil = 1;
    } else {
        _isUseUtil = 0;
    }
}

bool beNDMWMcUtilCtrl::checkReady() {
    bool ready = false;
    if (_isUseUtil == 1) {
        _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISRDY");
        if (_messenger->getBool(0) == 1) {
            _isRdy = 1;
            ready = true;
        }
    } else {
        _isRdy = 1;
        ready = true;
    }
    return ready;
}

void beNDMWMcUtilCtrl::remove() {
    if (_isUseUtil == 1) {
        _messenger->sendNamed("SAVEUTILITY", 0, -1, "REMOVE");
    }
}

bool beNDMWMcUtilCtrl::isRemoved() {
    bool removed = false;
    if (_isUseUtil == 1) {
        _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISRDY");
        if (_messenger->getBool(0) == 0) {
            removed = true;
        }
    } else {
        removed = true;
    }
    return removed;
}

void beNDMWMcUtilCtrl::request(int kind, int slot) {
    _tgCon = slot;
    _kind = kind;
    _result = 0;
    _isResult = 0;
    _isRun = 1;
    _isFormatRun = 0;
    setState(this, 0);
}
void beNDMWMcUtilCtrl::update() {
    if (_isRdy == 1) {
        if (_isUseUtil == 1) {
            _messenger->sendNamed("SAVEUTILITY", 0, -1, "GETDELIVER");
            beSvDeliver *deliver = (beSvDeliver *)_messenger->getObject(0);
            for (int i = 0; i < _slot->getCount(); i++) {
                if (deliver->_actConnect->get(i) == 1) {
                    _slot->get(i)->_isConnect = true;
                    _slot->get(i)->_totalSize = deliver->_totalSizeList->get(i);
                    _slot->get(i)->_freeSize = deliver->_freeSizeList->get(i);
                    if (deliver->_formatList->get(i) == 1) {
                        _slot->get(i)->_isFormat = true;
                    } else {
                        _slot->get(i)->_isFormat = false;
                    }
                } else {
                    _slot->get(i)->_isConnect = false;
                }
            }
            if (deliver->_useMtap == 1) {
                _isMtap = 1;
            } else {
                _isMtap = 0;
            }
        } else {
            _isMtap = 1;
            for (int i = 0; i < _slot->getCount(); i++) {
                _slot->get(i)->_isConnect = true;
            }
        }
    }
    if (_isRun == 1) {
        if (_isUseUtil == 1) {
            switch (_st0) {
            default:
                break;
            case 0:
                switch (_kind) {
                case 0:
                    memset(_svData->_data, 0, _svData->_size);
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->appendObject(_svData);
                    _messenger->dispatchSelected("REQUEST_FILEMAKE");
                    break;
                case 1:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_FILEFIND");
                    break;
                case 2:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_FORMAT");
                    break;
                case 3:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_USE_CHECK");
                    break;
                case 4:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->appendObject(_svData);
                    _messenger->dispatchSelected("REQUEST_READ_MEDIA");
                    break;
                case 5:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->appendObject(_svData);
                    _messenger->dispatchSelected("REQUEST_WRITE_MEDIA");
                    break;
                case 6:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_GETFREESIZE");
                    break;
                case 7:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REPORT_GAMEDATA");
                    break;
                }
                nextState(this);
                break;
            case 1:
                _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISBUSY");
                if (_messenger->getBool(0) == 0) {
                    nextState(this);
                }
                break;
            case 2:
                _messenger->sendNamed("SAVEUTILITY", 0, -1, "GETRESULT");
                _result = _messenger->getInt(0);
                _isRun = 0;
                _isResult = 1;
                nextState(this);
                break;
            case 3:
                break;
            }
        } else {
            _result = 2;
            _isRun = 0;
            _isResult = 1;
        }
    }
}

void beNDMWLoadCtrl2::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}
void beNDMWLoadCtrl2::updateRam(beBaseInfoRam *ram) {

    if (ram->_dataList == 0) return;
    beNDMWLoadCtrl2CtrlData *ctrl = (beNDMWLoadCtrl2CtrlData *)ram->getData("CTRL");
    beNDMWLoadCtrl2CommonIntf *intf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
    int readyCount;
    switch (ctrl->_st0) {
    case 0:
        break;
    case 1:
        switch (ctrl->_st1) {
        case 0:
            intf->_mcUtilCtrl->generate();
            nextStep(ctrl);
            break;
        case 1:
            if (intf->_mcUtilCtrl->checkReady() == 1) {
                setState(ctrl, 2);
            }
            break;
        }
        break;
    case 2:
        switch (ctrl->getSt1()) {
        case 0:
            _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "GENERATE");
            _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_OPEN");
            nextStep(ctrl);
            break;
        case 1:
            switch (ctrl->_st2) {
            case 0:
                _messenger->selectReceivers("MODELCTRL", "j_chrselback", 0);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) == 0) {
                    if (ctrl->_isTitle == 1) {
                        nextSubStep(ctrl);
                    } else {
                        nextStep(ctrl);
                    }
                }
                break;
            case 1:
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "ISRUN");
                if (_messenger->getBool(0) == 1) {
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "SQ_WTIN60");
                }
                nextSubStep(ctrl);
                break;
            case 2:
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "ISRUN");
                if (_messenger->getBool(0) == 0) {
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case 2:
            _messenger->sendNamed("LOADINTF2_ALL", 0, -1, "GENERATE");
            nextStep(ctrl);
            break;
        case 3:
            switch (intf->_intfStat) {
            case 0:
                intf->updateCutConnect();
                break;
            case 2:
                break;
            case 3:
                nextStep(ctrl);
                break;
            }
            break;
        case 4:
            switch (ctrl->_st2) {
            case 0: {
                int i = 0;
                do {
                    intf->_flagWork->get(i)->_isClose = 0;
                    beNDMWLoadSavePlWork *work = intf->_flagWork->get(i);
                    i++;
                    setStage(work, 2);
                } while (i < 4);
                nextSubStep(ctrl);
                break;
            }
            case 1: {
                bool allClosed = true;
                for (int j = 0; j < 4; j++) {
                    if (intf->_flagWork->get(j)->_isClose != 1) {
                        allClosed = false;
                        break;
                    }
                }
                if (allClosed == 1) {
                    nextSubStep(ctrl);
                }
                break;
            }
            case 2:
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "GENERATE");
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "SQ_BLOUT30");
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_CLOSE");
                nextSubStep(ctrl);
                break;
            case 3:
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "ISRUN");
                if (_messenger->getBool(0) == 0) {
                    nextSubStep(ctrl);
                }
                break;
            case 4: {
                _messenger->sendNamed("LOADINTF2_ALL", 0, -1, "SETSELECT_DATA");
                {
                readyCount = 0;
                for (int k = 0; k < 4; k++) {
                    if (intf->_flagWork->get(k)->_isRdy == 1) readyCount++;
                }
                }
                _messenger->sendGroup("GAMERAM", "GETCOMMON");
                beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
                common->searchInt("NINZU")->_data = readyCount;
                if (ctrl->_isTitle == 1) {
                    common->searchInt("DIFFICULTY")->_data = intf->_difficultMode;
                    common->searchInt("CAMERAMODE")->_data = _cameraMode;
                    common->searchInt("LIGHTMODE")->_data = _lightMode;
                    _messenger->sendGroup("TITLE2", "GAMESTART");
                }
                setState(ctrl, 3);
                break;
            }
            }
            break;
        }
        break;
    case 3:
        switch (ctrl->_st1) {
        case 0:
            intf->_mcUtilCtrl->remove();
            nextStep(ctrl);
            break;
        case 1:
            if (intf->_mcUtilCtrl->isRemoved() == 1) {
                if (ctrl->_isTitle == 0) {
                    _messenger->selectReceivers("PLAYERPOINT", 0, -1);
                    _messenger->appendInt(4);
                    _messenger->dispatchSelected("SETGENERATEPOS");
                } else {
                    g_mdlEntity = 0;
                    ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("gameStart.lua", 0);
                    _messenger->selectReceivers("PLAYERPOINT", 0, -1);
                    _messenger->appendInt(0);
                    _messenger->dispatchSelected("SETGENERATEPOS");
                }
                _messenger->selectGroup("STAGECTL");
                _messenger->appendString("stagML11");
                _messenger->dispatchSelected("NEXTSTAGE");
                nextState(ctrl);
            }
            break;
        }
        break;
    }
}

igMetaObject *beNDMWLoadCtrl2::getInfoMeta()
{
    return beNDMWLoadCtrl2Info::getClassMeta();
}

/* Registers the load controller with its messenger as the LOADCTRL2 receiver. */
void beNDMWLoadCtrl2::onAddRam(beBaseInfoRam *info)
{
    _messenger->registerReceiverFromInfo(info, "LOADCTRL2");
}

bool beNDMWLoadCtrl2::onMessage(beBaseInfoRam *ram, beMessengerWork *info) {
    int message;
    int j;
    message = _messenger->resolveEnumValue(getMessageMetaEnum(), info->_message);
    int i;
    if (message == GENERATE || message == GENERATE_TITLE) {
        if (message == GENERATE_TITLE) {
            if (_messenger->getIntCount() > 0) {
                _cameraMode = _messenger->getInt(0);
                _lightMode = _messenger->getInt(1);
            } else {
                _cameraMode = 0;
                _lightMode = 0;
            }
        }
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
            ram->_dataList = list;
            {
            igSmartPointer<beNDMWLoadCtrl2CtrlData> ctrl = beNDMWLoadCtrl2CtrlData::_instantiateRefFromPool(userPool(this));
            ram->_dataList->append(ctrl);
            /* matching construct: the first state through a plain pointer; through ctrl, 8 words. */
            beNDMWLoadCtrl2CtrlData *newCtrl = ctrl;
            i = 1;
            setState(newCtrl, i);
            if (message == GENERATE_TITLE) {
                ctrl->_isTitle = i;
                j = 0;
                do {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(j);
                    _messenger->dispatchSelected("GAMEDATAINIT");
                    j++;
                } while (j < 4);
            } else {
                do {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(i);
                    _messenger->dispatchSelected("GETPLAYER");
                    if (((beDataObjList *)_messenger->getObject(0))->searchBool("ISUSE")->_data != 1) {
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(i);
                        _messenger->dispatchSelected("GAMEDATAINIT");
                    }
                    i++;
                } while (i < 4);
                ctrl->_isTitle = 0;
            }
            }
            {
            igSmartPointer<beNDMWLoadCtrl2CommonIntf> common = beNDMWLoadCtrl2CommonIntf::_instantiateRefFromPool(userPool(this));
            beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
            common->_system = system;
            common->_inforam = ram;
            common->_insight = _insight;
            if (message == GENERATE_TITLE) {
                common->_isTitle = 1;
            }
            for (int i = 0; i < 4; i++) {
                {
                igSmartPointer<beNDMWDegiData> degi = beNDMWDegiData::_instantiateRefFromPool(userPool(this));
                common->_gameUseData->append(degi);
                }
                {
                igSmartPointer<beNDMWLoadSavePlWork> flag = beNDMWLoadSavePlWork::_instantiateRefFromPool(userPool(this));
                common->_flagWork->append(flag);
                }
            }
            common->_kindHard = 0;
            common->_mcUtilCtrl->init(_messenger, 0);
            ram->_dataList->append(common);
            }
        }
        return 1;
    }
    if (ram->_dataList == 0) return 1;
    ram->getData("CTRL");
    switch (message) {
    case CLOSE_WIN:
        return 1;
    case GETCOMMON:
        if (_messenger->getObjectCount() == 0) {
            _messenger->appendObject(ram->getData("COMMONINTF"));
        }
        return 1;
    default:
        return 0;
    }
}
}
}
