#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beFont.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include <string.h>
#define PLW_AT(list, off) (*(beNDMWLoadSavePlWork **)(((list))->_data + (off)))
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"

/* kept local: Gap::Core::igObjectList::setCount has no include/dw4 home (only CoreLibrary.h declares it). */
/* One text line of a load-screen message: the text-control line it fills and the font it uses. */
struct LoadMessageLine { const char *line; int player; int fontIndex; };
/* A load-screen message: its id (group in bits 12-15), the text call number the txt_ script plays,
 * and its lines. A message with a follow-up also plays the next entry's call number. The table
 * ends with an id of -1. */
struct LoadMessage { unsigned int id:20; unsigned int hasFollowUp:1; unsigned int pad:11; int txtCallNo; LoadMessageLine *lines; };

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
    {0xF0001, 0, 0, 30, g_loadMessageLines_F0001},
    {0xF0002, 0, 0, 40, g_loadMessageLines_F0002},
    {0xF0003, 0, 0, 41, g_loadMessageLines_F0002},
    {0xF0004, 0, 0, 42, g_loadMessageLines_F0004},
    {0xF0005, 0, 0, 43, g_loadMessageLines_F0004},
    {0xF0006, 0, 0, 44, g_loadMessageLines_F0006},
    {0xF0007, 0, 0, 45, g_loadMessageLines_F0007},
    {0xF0008, 0, 0, 46, g_loadMessageLines_F0007},
    {0xF0009, 0, 0, 47, g_loadMessageLines_F0007},
    {0xF000A, 0, 0, 48, g_loadMessageLines_F0007},
    {0xF000B, 0, 0, 49, g_loadMessageLines_F0007},
    {0xF000C, 0, 0, 50, g_loadMessageLines_F0007},
    {0xF000D, 0, 0, 51, g_loadMessageLines_F0007},
    {0x10, 0, 0, 116, g_loadMessageLines_10},
    {0x110, 0, 0, 136, g_loadMessageLines_110},
    {0x300, 0, 0, 150, g_loadMessageLines_300},
    {0x301, 0, 0, 151, g_loadMessageLines_301},
    {0x302, 0, 0, 152, g_loadMessageLines_302},
    {0x303, 0, 0, 153, g_loadMessageLines_303},
    {0x400, 0, 0, 160, g_loadMessageLines_400},
    {0x401, 0, 0, 161, g_loadMessageLines_401},
    {0x402, 0, 0, 163, g_loadMessageLines_401},
    {0x403, 0, 0, 165, g_loadMessageLines_403},
    {0x404, 0, 0, 168, g_loadMessageLines_404},
    {0x500, 0, 0, 200, g_loadMessageLines_404},
    {0x502, 0, 0, 201, g_loadMessageLines_404},
    {0x503, 1, 0, 204, g_loadMessageLines_404},
    {0x504, 0, 0, 300, g_loadMessageLines_504},
    {0x505, 0, 0, 205, g_loadMessageLines_404},
    {0x507, 0, 0, 208, g_loadMessageLines_404},
    {0x508, 0, 0, 211, g_loadMessageLines_404},
    {0x50A, 0, 0, 213, g_loadMessageLines_404},
    {0x50B, 0, 0, 216, g_loadMessageLines_404},
    {0x50D, 0, 0, 218, g_loadMessageLines_404},
    {0x50E, 0, 0, 221, g_loadMessageLines_404},
    {0x510, 0, 0, 222, g_loadMessageLines_404},
    {0x511, 0, 0, 225, g_loadMessageLines_404},
    {0x513, 0, 0, 227, g_loadMessageLines_404},
    {0x515, 0, 0, 230, g_loadMessageLines_404},
    {0x517, 0, 0, 232, g_loadMessageLines_404},
    {0x519, 0, 0, 235, g_loadMessageLines_404},
    {0x51B, 0, 0, 236, g_loadMessageLines_404},
    {0x51C, 0, 0, 239, g_loadMessageLines_404},
    {0x51D, 0, 0, 240, g_loadMessageLines_404},
    {0x51F, 0, 0, 243, g_loadMessageLines_404},
    {0x521, 0, 0, 246, g_loadMessageLines_404},
    {0x522, 0, 0, 248, g_loadMessageLines_404},
    {0x523, 0, 0, 250, g_loadMessageLines_404},
    {0x524, 0, 0, 251, g_loadMessageLines_404},
    {0x525, 0, 0, 252, g_loadMessageLines_404},
    {0x527, 0, 0, 255, g_loadMessageLines_404},
    {0x529, 0, 0, 257, g_loadMessageLines_404},
    {0x52A, 0, 0, 260, g_loadMessageLines_404},
    {0x52B, 0, 0, 262, g_loadMessageLines_404},
    {0x52C, 0, 0, 264, g_loadMessageLines_404},
    {0x52D, 0, 0, 265, g_loadMessageLines_404},
    {0x52F, 0, 0, 268, g_loadMessageLines_404},
    {0x530, 0, 0, 270, g_loadMessageLines_404},
    {0x1000, 0, 0, 1000, g_loadMessageLines_404},
    {0x1002, 0, 0, 1002, g_loadMessageLines_404},
    {0x1003, 0, 0, 1005, g_loadMessageLines_404},
    {0x1004, 0, 0, 1007, g_loadMessageLines_404},
    {0x1005, 0, 0, 1009, g_loadMessageLines_404},
    {0x1007, 0, 0, 1012, g_loadMessageLines_404},
    {0x1008, 0, 0, 1015, g_loadMessageLines_404},
    {0x1009, 0, 0, 1017, g_loadMessageLines_404},
    {0x100A, 0, 0, 1019, g_loadMessageLines_404},
    {0x100B, 0, 0, 1021, g_loadMessageLines_404},
    {0x100C, 0, 0, 1050, g_loadMessageLines_100C},
    {0x100D, 0, 0, 1100, g_loadMessageLines_404},
    {0x100E, 0, 0, 1102, g_loadMessageLines_404},
    {0x100F, 0, 0, 1104, g_loadMessageLines_404},
    {0x1010, 0, 0, 1106, g_loadMessageLines_404},
    {0x1011, 0, 0, 1108, g_loadMessageLines_404},
    {0x1012, 0, 0, 1110, g_loadMessageLines_404},
    {0x1013, 0, 0, 1112, g_loadMessageLines_404},
    {0x1014, 0, 0, 1114, g_loadMessageLines_404},
    {0x1015, 0, 0, 1117, g_loadMessageLines_404},
    {0x1016, 0, 0, 1119, g_loadMessageLines_404},
    {0x1017, 0, 0, 1120, g_loadMessageLines_404},
    {0x1018, 0, 0, 1122, g_loadMessageLines_404},
    {0x101A, 0, 0, 1125, g_loadMessageLines_404},
    {0x101B, 0, 0, 1127, g_loadMessageLines_404},
    {0x101D, 0, 0, 1130, g_loadMessageLines_404},
    {0x101E, 0, 0, 1132, g_loadMessageLines_404},
    {0x101F, 0, 0, 1134, g_loadMessageLines_404},
    {0x1024, 0, 0, 1144, g_loadMessageLines_404},
    {0x1026, 0, 0, 1147, g_loadMessageLines_404},
    {0x1027, 0, 0, 1150, g_loadMessageLines_404},
    {0x1028, 0, 0, 1152, g_loadMessageLines_404},
    {0x1029, 0, 0, 1154, g_loadMessageLines_404},
    {0x102A, 0, 0, 1156, g_loadMessageLines_404},
    {0x102B, 0, 0, 1300, g_loadMessageLines_404},
    {0x102C, 0, 0, 1301, g_loadMessageLines_404},
    {0x102D, 0, 0, 1302, g_loadMessageLines_404},
    {0x102E, 0, 0, 1304, g_loadMessageLines_102E},
    {0x1100, 0, 0, 1200, g_loadMessageLines_1100},
    {0x1101, 0, 0, 1201, g_loadMessageLines_1100},
    {0x1102, 0, 0, 1202, g_loadMessageLines_1100},
    {0x1103, 0, 0, 1203, g_loadMessageLines_1100},
    {0x1104, 0, 0, 1204, g_loadMessageLines_1100},
    {0x1105, 0, 0, 1205, g_loadMessageLines_1100},
    {0x10010, 0, 0, 10116, g_loadMessageLines_10010},
    {0x10110, 0, 0, 10136, g_loadMessageLines_10110},
    {0x10300, 0, 0, 10150, g_loadMessageLines_10300},
    {0x10301, 0, 0, 10151, g_loadMessageLines_10301},
    {0x10302, 0, 0, 10152, g_loadMessageLines_10302},
    {0x10303, 0, 0, 10153, g_loadMessageLines_10303},
    {0x10400, 0, 0, 10160, g_loadMessageLines_10400},
    {0x10401, 0, 0, 10161, g_loadMessageLines_10401},
    {0x10500, 0, 0, 10200, g_loadMessageLines_10500},
    {0x10502, 0, 0, 10201, g_loadMessageLines_10500},
    {0x10503, 1, 0, 10204, g_loadMessageLines_10500},
    {0x10504, 0, 0, 10300, g_loadMessageLines_10504},
    {0x10505, 0, 0, 10205, g_loadMessageLines_10500},
    {0x10507, 0, 0, 10208, g_loadMessageLines_10500},
    {0x10508, 0, 0, 10211, g_loadMessageLines_10500},
    {0x1050A, 0, 0, 10213, g_loadMessageLines_10500},
    {0x1050B, 0, 0, 10216, g_loadMessageLines_10500},
    {0x1050D, 0, 0, 10218, g_loadMessageLines_10500},
    {0x1050E, 0, 0, 10221, g_loadMessageLines_10500},
    {0x10510, 0, 0, 10222, g_loadMessageLines_10500},
    {0x10511, 0, 0, 10225, g_loadMessageLines_10500},
    {0x10513, 0, 0, 10227, g_loadMessageLines_10500},
    {0x10515, 0, 0, 10230, g_loadMessageLines_10500},
    {0x10517, 0, 0, 10232, g_loadMessageLines_10500},
    {0x10519, 0, 0, 10235, g_loadMessageLines_10500},
    {0x1051B, 0, 0, 10236, g_loadMessageLines_10500},
    {0x1051C, 0, 0, 10239, g_loadMessageLines_10500},
    {0x1051D, 0, 0, 10240, g_loadMessageLines_10500},
    {0x1051F, 0, 0, 10243, g_loadMessageLines_10500},
    {0x10521, 0, 0, 10246, g_loadMessageLines_10500},
    {0x10522, 0, 0, 10248, g_loadMessageLines_10500},
    {0x10523, 0, 0, 10250, g_loadMessageLines_10500},
    {0x10524, 0, 0, 10251, g_loadMessageLines_10500},
    {0x10525, 0, 0, 10252, g_loadMessageLines_10500},
    {0x10527, 0, 0, 10255, g_loadMessageLines_10500},
    {0x10529, 0, 0, 10257, g_loadMessageLines_10500},
    {0x1052A, 0, 0, 10260, g_loadMessageLines_10500},
    {0x1052B, 0, 0, 10262, g_loadMessageLines_10500},
    {0x1052C, 0, 0, 10264, g_loadMessageLines_10500},
    {0x1052D, 0, 0, 10265, g_loadMessageLines_10500},
    {0x1052F, 0, 0, 10268, g_loadMessageLines_10500},
    {0x10530, 0, 0, 10270, g_loadMessageLines_10500},
    {0x11000, 0, 0, 11000, g_loadMessageLines_10500},
    {0x11002, 0, 0, 11002, g_loadMessageLines_10500},
    {0x11003, 0, 0, 11005, g_loadMessageLines_10500},
    {0x11004, 0, 0, 11007, g_loadMessageLines_10500},
    {0x11005, 0, 0, 11009, g_loadMessageLines_10500},
    {0x11007, 0, 0, 11012, g_loadMessageLines_10500},
    {0x11008, 0, 0, 11015, g_loadMessageLines_10500},
    {0x11009, 0, 0, 11017, g_loadMessageLines_10500},
    {0x1100A, 0, 0, 11019, g_loadMessageLines_10500},
    {0x1100B, 0, 0, 11021, g_loadMessageLines_10500},
    {0x1100C, 0, 0, 11050, g_loadMessageLines_1100C},
    {0x1100D, 0, 0, 11100, g_loadMessageLines_10500},
    {0x1100E, 0, 0, 11102, g_loadMessageLines_10500},
    {0x1100F, 0, 0, 11104, g_loadMessageLines_10500},
    {0x11010, 0, 0, 11106, g_loadMessageLines_10500},
    {0x11011, 0, 0, 11108, g_loadMessageLines_10500},
    {0x11012, 0, 0, 11110, g_loadMessageLines_10500},
    {0x11013, 0, 0, 11112, g_loadMessageLines_10500},
    {0x11014, 0, 0, 11114, g_loadMessageLines_10500},
    {0x11015, 0, 0, 11117, g_loadMessageLines_10500},
    {0x11016, 0, 0, 11119, g_loadMessageLines_10500},
    {0x11017, 0, 0, 11120, g_loadMessageLines_10500},
    {0x11018, 0, 0, 11122, g_loadMessageLines_10500},
    {0x1101A, 0, 0, 11125, g_loadMessageLines_10500},
    {0x1101B, 0, 0, 11127, g_loadMessageLines_10500},
    {0x1101D, 0, 0, 11130, g_loadMessageLines_10500},
    {0x1101E, 0, 0, 11132, g_loadMessageLines_10500},
    {0x1101F, 0, 0, 11134, g_loadMessageLines_10500},
    {0x11024, 0, 0, 11144, g_loadMessageLines_10500},
    {0x11026, 0, 0, 11147, g_loadMessageLines_10500},
    {0x11027, 0, 0, 11150, g_loadMessageLines_10500},
    {0x11028, 0, 0, 11152, g_loadMessageLines_10500},
    {0x11029, 0, 0, 11154, g_loadMessageLines_10500},
    {0x1102A, 0, 0, 11156, g_loadMessageLines_10500},
    {0x1102B, 0, 0, 11300, g_loadMessageLines_10500},
    {0x1102C, 0, 0, 11301, g_loadMessageLines_10500},
    {0x1102D, 0, 0, 11302, g_loadMessageLines_10500},
    {0x1102E, 0, 0, 11304, g_loadMessageLines_1102E},
    {0x11100, 0, 0, 11200, g_loadMessageLines_11100},
    {0x11101, 0, 0, 11201, g_loadMessageLines_11100},
    {0x11102, 0, 0, 11202, g_loadMessageLines_11100},
    {0x11103, 0, 0, 11203, g_loadMessageLines_11100},
    {0x11104, 0, 0, 11204, g_loadMessageLines_11100},
    {0x11105, 0, 0, 11205, g_loadMessageLines_11100},
    {0x20010, 0, 0, 20116, g_loadMessageLines_20010},
    {0x20110, 0, 0, 20136, g_loadMessageLines_20110},
    {0x20300, 0, 0, 20150, g_loadMessageLines_20300},
    {0x20301, 0, 0, 20151, g_loadMessageLines_20301},
    {0x20302, 0, 0, 20152, g_loadMessageLines_20302},
    {0x20303, 0, 0, 20153, g_loadMessageLines_20303},
    {0x20400, 0, 0, 20160, g_loadMessageLines_20400},
    {0x20401, 0, 0, 20161, g_loadMessageLines_20401},
    {0x20500, 0, 0, 20200, g_loadMessageLines_20500},
    {0x20502, 0, 0, 20201, g_loadMessageLines_20500},
    {0x20503, 1, 0, 20204, g_loadMessageLines_20500},
    {0x20504, 0, 0, 20300, g_loadMessageLines_20504},
    {0x20505, 0, 0, 20205, g_loadMessageLines_20500},
    {0x20507, 0, 0, 20208, g_loadMessageLines_20500},
    {0x20508, 0, 0, 20211, g_loadMessageLines_20500},
    {0x2050A, 0, 0, 20213, g_loadMessageLines_20500},
    {0x2050B, 0, 0, 20216, g_loadMessageLines_20500},
    {0x2050D, 0, 0, 20218, g_loadMessageLines_20500},
    {0x2050E, 0, 0, 20221, g_loadMessageLines_20500},
    {0x20510, 0, 0, 20222, g_loadMessageLines_20500},
    {0x20511, 0, 0, 20225, g_loadMessageLines_20500},
    {0x20513, 0, 0, 20227, g_loadMessageLines_20500},
    {0x20515, 0, 0, 20230, g_loadMessageLines_20500},
    {0x20517, 0, 0, 20232, g_loadMessageLines_20500},
    {0x20519, 0, 0, 20235, g_loadMessageLines_20500},
    {0x2051B, 0, 0, 20236, g_loadMessageLines_20500},
    {0x2051C, 0, 0, 20239, g_loadMessageLines_20500},
    {0x2051D, 0, 0, 20240, g_loadMessageLines_20500},
    {0x2051F, 0, 0, 20243, g_loadMessageLines_20500},
    {0x20521, 0, 0, 20246, g_loadMessageLines_20500},
    {0x20522, 0, 0, 20248, g_loadMessageLines_20500},
    {0x20523, 0, 0, 20250, g_loadMessageLines_20500},
    {0x20524, 0, 0, 20251, g_loadMessageLines_20500},
    {0x20525, 0, 0, 20252, g_loadMessageLines_20500},
    {0x20527, 0, 0, 20255, g_loadMessageLines_20500},
    {0x20529, 0, 0, 20257, g_loadMessageLines_20500},
    {0x2052A, 0, 0, 20260, g_loadMessageLines_20500},
    {0x2052B, 0, 0, 20262, g_loadMessageLines_20500},
    {0x2052C, 0, 0, 20264, g_loadMessageLines_20500},
    {0x2052D, 0, 0, 20265, g_loadMessageLines_20500},
    {0x2052F, 0, 0, 20268, g_loadMessageLines_20500},
    {0x20530, 0, 0, 20270, g_loadMessageLines_20500},
    {0x21000, 0, 0, 21000, g_loadMessageLines_20500},
    {0x21002, 0, 0, 21002, g_loadMessageLines_20500},
    {0x21003, 0, 0, 21005, g_loadMessageLines_20500},
    {0x21004, 0, 0, 21007, g_loadMessageLines_20500},
    {0x21005, 0, 0, 21009, g_loadMessageLines_20500},
    {0x21007, 0, 0, 21012, g_loadMessageLines_20500},
    {0x21008, 0, 0, 21015, g_loadMessageLines_20500},
    {0x21009, 0, 0, 21017, g_loadMessageLines_20500},
    {0x2100A, 0, 0, 21019, g_loadMessageLines_20500},
    {0x2100B, 0, 0, 21021, g_loadMessageLines_20500},
    {0x2100C, 0, 0, 21050, g_loadMessageLines_2100C},
    {0x2100D, 0, 0, 21100, g_loadMessageLines_20500},
    {0x2100E, 0, 0, 21102, g_loadMessageLines_20500},
    {0x2100F, 0, 0, 21104, g_loadMessageLines_20500},
    {0x21010, 0, 0, 21106, g_loadMessageLines_20500},
    {0x21011, 0, 0, 21108, g_loadMessageLines_20500},
    {0x21012, 0, 0, 21110, g_loadMessageLines_20500},
    {0x21013, 0, 0, 21112, g_loadMessageLines_20500},
    {0x21014, 0, 0, 21114, g_loadMessageLines_20500},
    {0x21015, 0, 0, 21117, g_loadMessageLines_20500},
    {0x21016, 0, 0, 21119, g_loadMessageLines_20500},
    {0x21017, 0, 0, 21120, g_loadMessageLines_20500},
    {0x21018, 0, 0, 21122, g_loadMessageLines_20500},
    {0x2101A, 0, 0, 21125, g_loadMessageLines_20500},
    {0x2101B, 0, 0, 21127, g_loadMessageLines_20500},
    {0x2101D, 0, 0, 21130, g_loadMessageLines_20500},
    {0x2101E, 0, 0, 21132, g_loadMessageLines_20500},
    {0x2101F, 0, 0, 21134, g_loadMessageLines_20500},
    {0x21024, 0, 0, 21144, g_loadMessageLines_20500},
    {0x21026, 0, 0, 21147, g_loadMessageLines_20500},
    {0x21027, 0, 0, 21150, g_loadMessageLines_20500},
    {0x21028, 0, 0, 21152, g_loadMessageLines_20500},
    {0x21029, 0, 0, 21154, g_loadMessageLines_20500},
    {0x2102A, 0, 0, 21156, g_loadMessageLines_20500},
    {0x2102B, 0, 0, 21300, g_loadMessageLines_20500},
    {0x2102C, 0, 0, 21301, g_loadMessageLines_20500},
    {0x2102D, 0, 0, 21302, g_loadMessageLines_20500},
    {0x2102E, 0, 0, 21304, g_loadMessageLines_2102E},
    {0x21100, 0, 0, 21200, g_loadMessageLines_21100},
    {0x21101, 0, 0, 21201, g_loadMessageLines_21100},
    {0x21102, 0, 0, 21202, g_loadMessageLines_21100},
    {0x21103, 0, 0, 21203, g_loadMessageLines_21100},
    {0x21104, 0, 0, 21204, g_loadMessageLines_21100},
    {0x21105, 0, 0, 21205, g_loadMessageLines_21100},
    {0x30010, 0, 0, 30116, g_loadMessageLines_30010},
    {0x30110, 0, 0, 30136, g_loadMessageLines_30110},
    {0x30300, 0, 0, 30150, g_loadMessageLines_30300},
    {0x30301, 0, 0, 30151, g_loadMessageLines_30301},
    {0x30302, 0, 0, 30152, g_loadMessageLines_30302},
    {0x30303, 0, 0, 30153, g_loadMessageLines_30303},
    {0x30400, 0, 0, 30160, g_loadMessageLines_30400},
    {0x30401, 0, 0, 30161, g_loadMessageLines_30401},
    {0x30500, 0, 0, 30200, g_loadMessageLines_30500},
    {0x30502, 0, 0, 30201, g_loadMessageLines_30500},
    {0x30503, 1, 0, 30204, g_loadMessageLines_30500},
    {0x30504, 0, 0, 30300, g_loadMessageLines_30504},
    {0x30505, 0, 0, 30205, g_loadMessageLines_30500},
    {0x30507, 0, 0, 30208, g_loadMessageLines_30500},
    {0x30508, 0, 0, 30211, g_loadMessageLines_30500},
    {0x3050A, 0, 0, 30213, g_loadMessageLines_30500},
    {0x3050B, 0, 0, 30216, g_loadMessageLines_30500},
    {0x3050D, 0, 0, 30218, g_loadMessageLines_30500},
    {0x3050E, 0, 0, 30221, g_loadMessageLines_30500},
    {0x30510, 0, 0, 30222, g_loadMessageLines_30500},
    {0x30511, 0, 0, 30225, g_loadMessageLines_30500},
    {0x30513, 0, 0, 30227, g_loadMessageLines_30500},
    {0x30515, 0, 0, 30230, g_loadMessageLines_30500},
    {0x30517, 0, 0, 30232, g_loadMessageLines_30500},
    {0x30519, 0, 0, 30235, g_loadMessageLines_30500},
    {0x3051B, 0, 0, 30236, g_loadMessageLines_30500},
    {0x3051C, 0, 0, 30239, g_loadMessageLines_30500},
    {0x3051D, 0, 0, 30240, g_loadMessageLines_30500},
    {0x3051F, 0, 0, 30243, g_loadMessageLines_30500},
    {0x30521, 0, 0, 30246, g_loadMessageLines_30500},
    {0x30522, 0, 0, 30248, g_loadMessageLines_30500},
    {0x30523, 0, 0, 30250, g_loadMessageLines_30500},
    {0x30524, 0, 0, 30251, g_loadMessageLines_30500},
    {0x30525, 0, 0, 30252, g_loadMessageLines_30500},
    {0x30527, 0, 0, 30255, g_loadMessageLines_30500},
    {0x30529, 0, 0, 30257, g_loadMessageLines_30500},
    {0x3052A, 0, 0, 30260, g_loadMessageLines_30500},
    {0x3052B, 0, 0, 30262, g_loadMessageLines_30500},
    {0x3052C, 0, 0, 30264, g_loadMessageLines_30500},
    {0x3052D, 0, 0, 30265, g_loadMessageLines_30500},
    {0x3052F, 0, 0, 30268, g_loadMessageLines_30500},
    {0x30530, 0, 0, 30270, g_loadMessageLines_30500},
    {0x31000, 0, 0, 31000, g_loadMessageLines_30500},
    {0x31002, 0, 0, 31002, g_loadMessageLines_30500},
    {0x31003, 0, 0, 31005, g_loadMessageLines_30500},
    {0x31004, 0, 0, 31007, g_loadMessageLines_30500},
    {0x31005, 0, 0, 31009, g_loadMessageLines_30500},
    {0x31007, 0, 0, 31012, g_loadMessageLines_30500},
    {0x31008, 0, 0, 31015, g_loadMessageLines_30500},
    {0x31009, 0, 0, 31017, g_loadMessageLines_30500},
    {0x3100A, 0, 0, 31019, g_loadMessageLines_30500},
    {0x3100B, 0, 0, 31021, g_loadMessageLines_30500},
    {0x3100C, 0, 0, 31050, g_loadMessageLines_3100C},
    {0x3100D, 0, 0, 31100, g_loadMessageLines_30500},
    {0x3100E, 0, 0, 31102, g_loadMessageLines_30500},
    {0x3100F, 0, 0, 31104, g_loadMessageLines_30500},
    {0x31010, 0, 0, 31106, g_loadMessageLines_30500},
    {0x31011, 0, 0, 31108, g_loadMessageLines_30500},
    {0x31012, 0, 0, 31110, g_loadMessageLines_30500},
    {0x31013, 0, 0, 31112, g_loadMessageLines_30500},
    {0x31014, 0, 0, 31114, g_loadMessageLines_30500},
    {0x31015, 0, 0, 31117, g_loadMessageLines_30500},
    {0x31016, 0, 0, 31119, g_loadMessageLines_30500},
    {0x31017, 0, 0, 31120, g_loadMessageLines_30500},
    {0x31018, 0, 0, 31122, g_loadMessageLines_30500},
    {0x3101A, 0, 0, 31125, g_loadMessageLines_30500},
    {0x3101B, 0, 0, 31127, g_loadMessageLines_30500},
    {0x3101D, 0, 0, 31130, g_loadMessageLines_30500},
    {0x3101E, 0, 0, 31132, g_loadMessageLines_30500},
    {0x3101F, 0, 0, 31134, g_loadMessageLines_30500},
    {0x31024, 0, 0, 31144, g_loadMessageLines_30500},
    {0x31026, 0, 0, 31147, g_loadMessageLines_30500},
    {0x31027, 0, 0, 31150, g_loadMessageLines_30500},
    {0x31028, 0, 0, 31152, g_loadMessageLines_30500},
    {0x31029, 0, 0, 31154, g_loadMessageLines_30500},
    {0x3102A, 0, 0, 31156, g_loadMessageLines_30500},
    {0x3102B, 0, 0, 31300, g_loadMessageLines_30500},
    {0x3102C, 0, 0, 31301, g_loadMessageLines_30500},
    {0x3102D, 0, 0, 31302, g_loadMessageLines_30500},
    {0x3102E, 0, 0, 31304, g_loadMessageLines_3102E},
    {0x31100, 0, 0, 31200, g_loadMessageLines_31100},
    {0x31101, 0, 0, 31201, g_loadMessageLines_31100},
    {0x31102, 0, 0, 31202, g_loadMessageLines_31100},
    {0x31103, 0, 0, 31203, g_loadMessageLines_31100},
    {0x31104, 0, 0, 31204, g_loadMessageLines_31100},
    {0x31105, 0, 0, 31205, g_loadMessageLines_31100},
    {0xFFFFF, 1, 0x7FF, 0, 0}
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

void beNDMWLoadIntf2TextOrder::publishIdLines(int messageId, int withFollowUp) {
    int group;
    int index;
    int i;
    int off;
    LoadMessage *e;
    LoadMessageLine *p;
    index = -1;
    i = 0;
    e = g_loadMessageTable;
    for (;;) {
        if (*(int *)e == -1) break;
        if (e->id == messageId) { index = i; break; }
        e++;
        i++;
    }
    if (index != -1) {
        off = index * (int)sizeof(LoadMessage);
        p = *(LoadMessageLine **)((char *)&g_loadMessageTable->lines + off);
        for (;;) {
            if (p->line == 0) break;
            publishLine(p->line, g_loadFontNames[p->player][p->fontIndex]);
            p++;
        }
        group = messageId & 0xF000;
        g_txtCallNo = *(int *)((char *)&g_loadMessageTable->txtCallNo + off);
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
        if (withFollowUp == 1 && (*(int *)((char *)g_loadMessageTable + off) & 0x100000)) {
            g_txtCallNo = *(int *)((char *)&g_loadMessageTable->txtCallNo + (index + 1) * (int)sizeof(LoadMessage));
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
    }
}

void beNDMWLoadIntf2TextOrder::publishLineListOnly(int messageId) {
    LoadMessage *e; int i; LoadMessageLine *q;
    i = 0;
    e = g_loadMessageTable;
    for (;;) { if (e->id == messageId) break; e = e + 1; i = i + 1; }
    if (i != -1) {
        q = g_loadMessageTable[i].lines;
        for (;;) {
            if (q->line == 0) break;
            publishLine(q->line, g_loadFontNames[q->player][q->fontIndex]);
            q = q + 1;
        }
    }
}

void beNDMWLoadIntf2TextOrder::configureUnicode(const char *line, int player, int fontIndex, beUnicodeObj *unicodeText, int align, int color) {
    const char *font;

    _messenger->selectGroup("TEXTCTL");
    _messenger->appendObject(unicodeText);
    _messenger->appendInt(0x3F);
    _messenger->dispatchSelected("REPLACEUNKNOWN");
    font = g_loadFontNames[player][fontIndex];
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
    int line;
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
                line = 0;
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
    int slot;
    int slotPlayer;
    igIntList *accessList;
    int k;
    mcUtilCtrl(*this)->update();
    _flagWork->get(0)->_isCutConnect = 0;
    _flagWork->get(1)->_isCutConnect = 0;
    _flagWork->get(2)->_isCutConnect = 0;
    _flagWork->get(3)->_isCutConnect = 0;
    for (slot = 0; slot < mcUtilCtrl(*this)->_slot->_count; slot++) {
        if (((beNDMWMcSlot **)mcUtilCtrl(*this)->_slot->_data)[slot]->_isConnect == 0) {
            for (slotPlayer = 0; slotPlayer < _slotSaveData.p->_count; slotPlayer++) {
                if (slot == ((beNDMWLoadSlotPlayer **)_slotSaveData.p->_data)[slotPlayer]->_connectNO) {
                    accessList = ((beNDMWLoadSlotPlayer **)_slotSaveData.p->_data)[slotPlayer]->_accessPlList.p;
                    for (k = 0; k < accessList->_count; k++) {
                        _flagWork->get(((int *)accessList->_data)[k])->_isCutConnect = 1;
                    }
                }
            }
        }
    }
}

int beNDMWLoadCtrl2CommonIntf::stepNoticeQuestion(int player, beNDMWLoadIntf2MesWin *mesWin, int promptNo, int questionNo, int cursor, int depth) {
    int point;
    int result;
    int state;
    beNDMWLoadSavePlWork *work;

    result = 0;
    state = 0;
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
            point = mesWin->getCurPoint();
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
        work->_sysStat0 = state;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        work->_sysStat1 = 0;
        break;
    case 1:
        work = _flagWork->get(player);
        work->_sysStat1 = state;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        break;
    case 2:
        work = _flagWork->get(player);
        work->_sysStat2 = state;
        work->_sysStat3 = 0;
        break;
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepCheckMemoryCard(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    int result;
    int state;
    beNDMWMcUtilCtrl *util;
    result = 0;
    state = 0;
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
        r->_sysStat0 = state; r->_sysStat3 = 0; r->_sysStat2 = 0; r->_sysStat1 = 0;
        break; }
    case 1: {
        beNDMWLoadSavePlWork *r = _flagWork->get(player);
        r->_sysStat1 = state; r->_sysStat3 = 0; r->_sysStat2 = 0;
        break; }
    case 2: {
        beNDMWLoadSavePlWork *r = _flagWork->get(player);
        r->_sysStat2 = state; r->_sysStat3 = 0;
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
    int result;
    int state;
    int messageNo;
    beNDMWLoadSavePlWork *work;
    beNDMWMcUtilCtrl *util;
    result = 0;
    state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
    switch (state) {
    case 0:
        messageNo = -1;
        switch (_kindHard) {
        case 0: messageNo = (player << 16) | 0x1003; break;
        case 1: messageNo = (player << 16) | 0x2003; break;
        case 2: messageNo = (player << 16) | 0x3003; break;
        }
        mesWin->requestMessage(messageNo);
        _mcUtilCtrl->request(6, slot);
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
    switch (depth) {
    case 0:
        work = _flagWork->get(player);
        work->_sysStat0 = state; work->_sysStat3 = 0; work->_sysStat2 = 0; work->_sysStat1 = 0;
        break;
    case 1:
        work = _flagWork->get(player);
        work->_sysStat1 = state; work->_sysStat3 = 0; work->_sysStat2 = 0;
        break;
    case 2:
        work = _flagWork->get(player);
        work->_sysStat2 = state; work->_sysStat3 = 0;
        break;
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepReadMedia(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    int result;
    int state;
    int i;
    int j;
    beNDMWLoadSavePlWork *work;
    unsigned short *unicodeText;
    int charIndex;
    unsigned short *digimonName;

    result = 0;
    state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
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
                for (i = 0; i < 4; i++) {
                    igSmartPointer<beNDMWDegiData> degi = beNDMWDegiData::_instantiateRefFromPool(userPool(this));
                    slotPlayer->_saveDataList->append(degi);
                }
                slotPlayer.p->readFromBuffer((int)((_mcUtilCtrl->_svData.p)->_data));
                slotPlayer->_connectNO = slot;
                slotPlayer->_accessPlList->append(player);
                ((igObjectList *)_slotSaveData)->append(slotPlayer.p);
                for (j = 0; j < 4; j++) {
                    igSmartPointer<beNDMWDegiData> degi(slotPlayer->_saveDataList->get(j), kRetainReference);
                    if (degi->_isUse == 1 && degi->_dmNameUni[0] != 0xFFFF) {
                        digimonName = (unsigned short *)(const char *)degi->_dmName;
                        beFont *font = (beFont *)_insight->getManagerByType(beFont::getClassMeta());
                        igSmartPointer<beUnicodeObj> str(font->convertToUnicode((const char *)digimonName));
                        unicodeText = (unsigned short *)str->_buffer;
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
    switch (depth) {
    case 0:
        work = _flagWork->get(player);
        work->_sysStat0 = state;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        work->_sysStat1 = 0;
        break;
    case 1:
        work = _flagWork->get(player);
        work->_sysStat1 = state;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        break;
    case 2:
        work = _flagWork->get(player);
        work->_sysStat2 = state;
        work->_sysStat3 = 0;
        break;
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepWriteSaveData(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int saveIndex, int depth) {
    int result;
    int state;
    beNDMWLoadSavePlWork *work;
    beNDMWMcUtilCtrl *util;
    result = 0;
    state = 0;
    switch (depth) {
    case 0: state = _flagWork->get(player)->_sysStat0; break;
    case 1: state = _flagWork->get(player)->_sysStat1; break;
    case 2: state = _flagWork->get(player)->_sysStat2; break;
    case 3: state = _flagWork->get(player)->_sysStat3; break;
    }
    switch (state) {
    case 0:
        ((_flagWork->get(player)->_haveSaveData))->writeToBuffer((int)(_mcUtilCtrl->_svData.p)->_data, saveIndex, (((beNDMWDegiData **)_gameUseData.p->_data)[player]));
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
    case 2:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case 2: result = 1; ((((beNDMWDegiData **)((_flagWork->get(player)->_haveSaveData)->_saveDataList)->_data)[saveIndex]))->copyFrom((((beNDMWDegiData **)_gameUseData.p->_data)[player])); break;
            default: result = 2; break;
            }
        }
        break;
    }
    switch (depth) {
    case 0:
        work = _flagWork->get(player);
        work->_sysStat0 = state; work->_sysStat3 = 0; work->_sysStat2 = 0; work->_sysStat1 = 0;
        break;
    case 1:
        work = _flagWork->get(player);
        work->_sysStat1 = state; work->_sysStat3 = 0; work->_sysStat2 = 0;
        break;
    case 2:
        work = _flagWork->get(player);
        work->_sysStat2 = state; work->_sysStat3 = 0;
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
        work->_sysStat0 = state;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        work->_sysStat1 = 0;
        break;
    }
    case 1: {
        beNDMWLoadSavePlWork *work = _flagWork->get(player);
        work->_sysStat1 = state;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        break;
    }
    case 2: {
        beNDMWLoadSavePlWork *work = _flagWork->get(player);
        work->_sysStat2 = state;
        work->_sysStat3 = 0;
        break;
    }
    case 3:
        _flagWork->get(player)->_sysStat3 = state;
        break;
    }
    return result;
}

void beNDMWLoadCtrl2CommonIntf::giveCtrlTo(int player) {
    int i;
    beNDMWLoadSavePlWork *work;
    i = 0;
    do {
        work = _flagWork->get(i);
        work->_sysStat0 = 1;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        work->_sysStat1 = 0;
        _flagWork->get(i)->_isCtrl = 0;
        _flagWork->get(i)->_sysCount0 = 60;
        i++;
    } while (i < 4);
    work = _flagWork->get(player);
    work->_sysStat0 = 0;
    work->_sysStat3 = 0;
    work->_sysStat2 = 0;
    work->_sysStat1 = 0;
    _flagWork->get(player)->_isCtrl = 1;
    _flagWork->get(player)->_sysCount0 = 0;
}

void beNDMWLoadCtrl2CommonIntf::startUtilFor(int player, int state) {
    int i;
    int offset;
    int *count;
    beNDMWLoadSavePlWork *work;

    i = 0;
    offset = 0;
    do {
        work = PLW_AT(_flagWork, offset);
        work->_sysStat0 = 1;
        work->_sysStat3 = 0;
        work->_sysStat2 = 0;
        work->_sysStat1 = 0;
        PLW_AT(_flagWork, offset)->_isCtrl = 0;
        work = PLW_AT(_flagWork, offset);
        count = &work->_sysCount0;
        if (*count <= 0) {
            *count = 0xA;
        }
        i += 1;
        offset += 4;
    } while (i < 4);
    work = _flagWork->get(player);
    work->_sysStat0 = state;
    work->_sysStat3 = 0;
    work->_sysStat2 = 0;
    work->_sysStat1 = 0;
    _flagWork->get(player)->_isCtrl = 1;
    _flagWork->get(player)->_sysCount0 = 0;
    _utilUsePlNo = player;
}

void beNDMWLoadCtrl2CommonIntf::removeAccessPlayer(int player) {
    bool found = false;
    beNDMWLoadSlotPlayerList *slotPlayers = _slotSaveData.p;
    for (int i = slotPlayers->_count - 1; i >= 0; i--) {
        int offset; igIntList *accessList; int j; int count; igIntList *list;
        accessList = ((beNDMWLoadSlotPlayer **)slotPlayers->_data)[i]->_accessPlList.p; count = accessList->_count; list = accessList; j = 0;
        if (j < count) { offset = 0;
          do { if (player == *(int*)(list->_data + offset)) { List_RemoveWordAt(accessList, j); found = true; break; } j++; offset += 4; list = accessList; } while (j < count); }
        if (found == true) break;
    }
    if (found == true) {
        for (int i = slotPlayers->_count - 1; i >= 0; i--) {
            beNDMWLoadSlotPlayer *slotPlayer = ((beNDMWLoadSlotPlayer **)slotPlayers->_data)[i];
            if (slotPlayer->_accessPlList.p->_count == 0) {
                igObject::release(slotPlayer);
                List_RemoveWordAt(slotPlayers, i);
                ((beNDMWLoadSlotPlayer **)slotPlayers->_data)[slotPlayers->_count] = 0;
            }
        }
    }
}
}
}

/* The size reads as unsigned, so it is loaded before the copy's other arguments. */
static inline unsigned dataSize(const beNDMWDegiData *data) { return data->_dataSize; }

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
static inline igObjectList *FolderList(int props, const char *name) {
    return ((beDataObjList *)props)->searchObjectList(name)->_data;
}

static inline igBoolList *BoolList(int props, const char *name) {
    return ((beDataObjList *)props)->searchBoolList(name)->_data;
}

static inline igIntList *IntList(int props, const char *name) {
    return ((beDataObjList *)props)->searchIntList(name)->_data;
}

namespace Gap {
namespace Bec {

void beNDMWDegiData::copyFrom(beNDMWDegiData *src) {
    memcpy((void *)_data, (const void *)src->_data, dataSize(this));
    updateFieldsFromData();
}

void beNDMWDegiData::updateFieldsFromData() {
    DegiSaveRecord *record;
    record = (DegiSaveRecord *)_data;
    _isUse = record->isUse;
    _lv = record->level;
    _hp = record->hp;
    _maxHp = record->maxHp;
    _mp = record->mp;
    _maxMp = record->maxMp;
    _dmkind = record->digimonName;
    _dmName = (const char *)record->playerName;
    {
        int n;
        unsigned short *pa;
        char *p;
        pa = record->playerName;
        n = 0;
        p = (char *)this;
        _id = record->unique;
        do {
            unsigned short v = *pa;
            if (v == 0) break;
            *(unsigned short *)(p + 8) = v;
            n += 1;
            pa += 1;
            p += 2;
        } while (n < 9);
        for (; n < 9; n++) {
            *(unsigned short *)((char *)this + n * 2 + 8) = 0;
        }
    }
}


void beNDMWDegiData::loadFromBuffer(int buffer) {
    memcpy((void *)_data, (const void *)buffer, dataSize(this));
    updateFieldsFromData();
}

void beNDMWDegiData::loadFromProperties(int props) {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    record->isUse = ((beDataObjList *)props)->searchBool("ISUSE")->_data;
    record->unique = ((beDataObjList *)props)->searchInt("UNIQUE")->_data;
    record->level = ((beDataObjList *)props)->searchInt("LEVEL")->_data;
    record->hp = ((beDataObjList *)props)->searchInt("HP")->_data;
    record->maxHp = ((beDataObjList *)props)->searchInt("MHP")->_data;
    record->mp = ((beDataObjList *)props)->searchInt("MP")->_data;
    record->maxMp = ((beDataObjList *)props)->searchInt("MMP")->_data;
    {
        igStringObjList *sl = (igStringObjList *)((igObjectList *)FolderList(props, "PLAYERNAME"));
        if (sl->_count != 0) {
            igSmartPointer<beUnicodeObj> s(((beUnicodeObj **)sl->_data)[0], kRetainReference);
            {
                const unsigned short *text = (const unsigned short *)s.p->_buffer;
                unsigned short *name = record->playerName;
                int i;
                for (i = 0;; i++) {
                    name[i + 1] = text[i];
                    if (text[i] == 0) break;
                }
                for (; i < 8; i++) {
                    name[i + 1] = 0;
                }
                name[0] = 0xffff;
            }
        }
    }
    {
        beDataObjString *rs = ((beDataObjList *)props)->searchString("DIGIMONNAME");
        char *str = rs->_data.p;
        if (str != 0) strcpy(record->digimonName, str);
    }
    record->xdata = ((beDataObjList *)props)->searchInt("XDATA")->_data;
    record->bit = ((beDataObjList *)props)->searchInt("BIT")->_data;
    ReadIds(record->deviceFolder, FolderList(props, "DEVICEFOLDER"), 36, true);
    ReadIds(record->diskFolder, FolderList(props, "DISKFOLDER"), 12, true);
    ReadBools(record->cardList, BoolList(props, "CARDLIST"));
    ReadIds(record->bankDevice, FolderList(props, "BANKDEVICE"), 96, false);
    record->bankBit = ((beDataObjList *)props)->searchInt("BANKBIT")->_data;
    FindIndices(record->powerSocket, FolderList(props, "DEVICEFOLDER"), FolderList(props, "POWERSOCKET"), 3);
    FindIndices(record->powerPocket, FolderList(props, "DEVICEFOLDER"), FolderList(props, "POWERPOCKET"), 5);
    FindFirstIndex(record->mainSlot, FolderList(props, "DEVICEFOLDER"), FolderList(props, "MAINSLOT"));
    FindIndices(record->mainPocket, FolderList(props, "DEVICEFOLDER"), FolderList(props, "MAINPOCKET"));
    FindFirstIndex(record->subSlot, FolderList(props, "DEVICEFOLDER"), FolderList(props, "SUBSLOT"));
    ReadBools(record->baseFlag, BoolList(props, "BASE_FLAG"));
    ReadBools(record->baseFlagFolder, BoolList(props, "BASE_FLAGFOLDER"));
    ReadInts(record->baseCounter, IntList(props, "BASE_COUNTER"));
    ReadBools(record->baseIsUse, BoolList(props, "BASE_ISUSE"));
    ReadInts(record->baseLevel, IntList(props, "BASE_LEVEL"));
    ReadInts(record->baseExp, IntList(props, "BASE_EXP"));
    ReadInts(record->baseSkill, IntList(props, "BASE_SKILL"));
    ReadInts(record->baseUpcnt, IntList(props, "BASE_UPCNT"));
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
            return igSmartPointer<beNDMWItemBase>(item, kRetainReference);
        }
    } else if (kind == 1) {
        {
            igSmartPointer<beNDMWItemBlueArmor> item = beNDMWItemBlueArmor::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item, kRetainReference);
        }
    } else if (kind == 2) {
        {
            igSmartPointer<beNDMWItemYellowArmor> item = beNDMWItemYellowArmor::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item, kRetainReference);
        }
    } else if (kind == 3) {
        {
            igSmartPointer<beNDMWItemAbilityChip> item = beNDMWItemAbilityChip::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item, kRetainReference);
        }
    } else if (kind == 4) {
        {
            igSmartPointer<beNDMWItemDisk> item = beNDMWItemDisk::_instantiateRefFromPool(itemPool(this));
            item->unpack(id);
            return igSmartPointer<beNDMWItemBase>(item, kRetainReference);
        }
    } else {
        return igSmartPointer<beNDMWItemBase>(0, kRetainReference);
    }
}

void beNDMWDegiData::storeToProperties(void *props, int font) {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    ((beDataObjList *)props)->searchBool("ISUSE")->_data = record->isUse;
    ((beDataObjList *)props)->searchInt("UNIQUE")->_data = record->unique;
    ((beDataObjList *)props)->searchInt("LEVEL")->_data = record->level;
    ((beDataObjList *)props)->searchInt("HP")->_data = record->hp;
    ((beDataObjList *)props)->searchInt("MHP")->_data = record->maxHp;
    ((beDataObjList *)props)->searchInt("MP")->_data = record->mp;
    ((beDataObjList *)props)->searchInt("MMP")->_data = record->maxMp;
    char *digimonName = record->digimonName;
    beDataObjString *rs = ((beDataObjList *)props)->searchString("DIGIMONNAME");
    rs->_data = digimonName;
    igObjectList *playerNameList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("PLAYERNAME"))->_data;
    ClearList(playerNameList);
    {
    igSmartPointer<beUnicodeObj> nameText = beUnicodeObj::_instantiateRefFromPool(itemPool(this));
    nameText->allocateBuffer(8);
    unsigned short *dst = (unsigned short *)nameText->_buffer;
    unsigned short *q = record->playerName;
    if (q[0] != 0xffff) {
        igSmartPointer<beUnicodeObj> converted(((beFont *)font)->convertToUnicode((const char *)_dmName));
        unsigned short *src = (unsigned short *)converted->_buffer;
        int i = 0;
        for (; i < 8; i++) {
            dst[i] = src[i];
            if (src[i] == 0)
                break;
        }
        for (; i < 8; i++)
            dst[i] = 0;
    } else {
        int i = 0;
        for (; i < 8; i++) {
            dst[i] = (q + 1)[i];
            if (dst[i] == 0)
                break;
        }
        for (; i < 8; i++)
            dst[i] = 0;
    }
    playerNameList->append(nameText);
    }
    ((beDataObjList *)props)->searchInt("XDATA")->_data = record->xdata;
    ((beDataObjList *)props)->searchInt("BIT")->_data = record->bit;
    igObjectList *deviceFolderList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("DEVICEFOLDER"))->_data;
    ClearList(deviceFolderList);
    for (int i = 0; i < 36; i++) {
        int id = record->deviceFolder[i];
        if (id == -1)
            break;
        igSmartPointer<beNDMWItemBase> item(createItem(id));
        deviceFolderList->append(item);
    }
    igObjectList *diskFolderList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("DISKFOLDER"))->_data;
    ClearList(diskFolderList);
    for (int i = 0; i < 12; i++) {
        int id = record->diskFolder[i];
        if (id == -1)
            break;
        igSmartPointer<beNDMWItemBase> item(createItem(id));
        diskFolderList->append(item);
    }
    igBoolList *cardList = ((beDataObjList *)props)->searchBoolList("CARDLIST")->_data;
    for (int i = 0; i < 50; i++) {
        bool v = record->cardList[i];
        cardList->set(i, v);
    }
    igObjectList *bankDeviceList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("BANKDEVICE"))->_data;
    ClearList(bankDeviceList);
    for (int i = 0; i < 96; i++) {
        int id = record->bankDevice[i];
        if (id == -1)
            break;
        igSmartPointer<beNDMWItemBase> item(createItem(id));
        bankDeviceList->append(item);
    }
    ((beDataObjList *)props)->searchInt("BANKBIT")->_data = record->bankBit;
    igObjectList *powerSocketList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("POWERSOCKET"))->_data;
    ClearList(powerSocketList);
    for (int i = 0; i < 3; i++) {
        int id = record->powerSocket[i];
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)((igObjectList *)((igObjectList *)((beDataObjList *)props)->searchObjectList("DEVICEFOLDER")->_data))->get(id), kRetainReference);
            powerSocketList->append(item);
        } else {
            powerSocketList->append(0);
        }
    }
    igObjectList *powerPocketList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("POWERPOCKET"))->_data;
    ClearList(powerPocketList);
    for (int i = 0; i < 5; i++) {
        int id = record->powerPocket[i];
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)((igObjectList *)((igObjectList *)((beDataObjList *)props)->searchObjectList("DEVICEFOLDER")->_data))->get(id), kRetainReference);
            powerPocketList->append(item);
        } else {
            powerPocketList->append(0);
        }
    }
    igObjectList *mainSlotList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("MAINSLOT"))->_data;
    ClearList(mainSlotList);
    {
        int id = record->mainSlot;
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)((igObjectList *)((igObjectList *)((beDataObjList *)props)->searchObjectList("DEVICEFOLDER")->_data))->get(id), kRetainReference);
            mainSlotList->append(item);
        } else {
            mainSlotList->append(0);
        }
    }
    igObjectList *mainPocketList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("MAINPOCKET"))->_data;
    ClearList(mainPocketList);
    for (int i = 0; i < 5; i++) {
        int id = record->mainPocket[i];
        if (id != -1) {
            igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)((igObjectList *)((igObjectList *)((beDataObjList *)props)->searchObjectList("DEVICEFOLDER")->_data))->get(id), kRetainReference);
            mainPocketList->append(item);
        } else {
            mainPocketList->append(0);
        }
    }
    igObjectList *subSlotList = ((beDataObjObjectList *)((beDataObjList *)props)->searchObjectList("SUBSLOT"))->_data;
    int subSlotId = record->subSlot;
    ClearList(subSlotList);
    if (subSlotId != -1) {
        igSmartPointer<beNDMWItemBase> item((beNDMWItemBase *)((igObjectList *)((igObjectList *)((beDataObjList *)props)->searchObjectList("DEVICEFOLDER")->_data))->get(subSlotId), kRetainReference);
        subSlotList->append(item);
    } else {
        subSlotList->append(0);
    }
    igBoolList *baseFlagList = ((beDataObjList *)props)->searchBoolList("BASE_FLAG")->_data;
    for (int i = 0; i < 1024; i++) {
        bool v = record->baseFlag[i];
        baseFlagList->set(i, v);
    }
    igBoolList *baseFlagFolderList = ((beDataObjList *)props)->searchBoolList("BASE_FLAGFOLDER")->_data;
    for (int i = 0; i < 12; i++) {
        bool v = record->baseFlagFolder[i];
        baseFlagFolderList->set(i, v);
    }
    igIntList *baseCounterList = (igIntList *)((beDataObjList *)props)->searchIntList("BASE_COUNTER")->_data;
    for (int i = 0; i < 16; i++) {
        int v = record->baseCounter[i];
        baseCounterList->set(i, v);
    }
    igBoolList *baseIsUseList = ((beDataObjList *)props)->searchBoolList("BASE_ISUSE")->_data;
    for (int i = 0; i < 16; i++) {
        bool v = record->baseIsUse[i];
        baseIsUseList->set(i, v);
    }
    igIntList *baseLevelList = (igIntList *)((beDataObjList *)props)->searchIntList("BASE_LEVEL")->_data;
    for (int i = 0; i < 16; i++) {
        int v = record->baseLevel[i];
        baseLevelList->set(i, v);
    }
    igIntList *baseExpList = (igIntList *)((beDataObjList *)props)->searchIntList("BASE_EXP")->_data;
    for (int i = 0; i < 16; i++) {
        int v = record->baseExp[i];
        baseExpList->set(i, v);
    }
    igIntList *baseSkillList = (igIntList *)((beDataObjList *)props)->searchIntList("BASE_SKILL")->_data;
    for (int i = 0; i < 144; i++) {
        int v = record->baseSkill[i];
        baseSkillList->set(i, v);
    }
    igIntList *baseUpcntList = (igIntList *)((beDataObjList *)props)->searchIntList("BASE_UPCNT")->_data;
    for (int i = 0; i < 176; i++) {
        baseUpcntList->set(i, record->baseUpcnt[i]);
    }
}

void beNDMWLoadSlotPlayer::writeToBuffer(int buffer, int replaceIndex, beNDMWDegiData *replacement) {
    int index = replaceIndex;
    beNDMWDegiData *record = replacement;
    int pos = buffer;
    beNDMWDegiDataList *list = _saveDataList.p;
    int i = 0;
    int data, size;
    beNDMWDegiData *degi;
    while (i < list->_count) {
        if (i == index) {
            data = record->_data;
            size = record->_dataSize;
        } else {
            degi = ((beNDMWDegiData **)list->_data)[i];
            data = degi->_data;
            size = degi->_dataSize;
        }
        memcpy((void *)pos, (const void *)data, size);
        list = _saveDataList.p;
        i++;
        pos += size;
    }
}

void beNDMWLoadSlotPlayer::readFromBuffer(int buffer) {
    int i;
    int offset;
    beNDMWDegiDataList *list;

    list = _saveDataList.p;
    i = 0;
    if (0 < list->_count) {
        offset = 0;
        do {
            ((beNDMWDegiData *)(*(int *)(list->_data + offset)))->loadFromBuffer(buffer);
            list = _saveDataList.p;
            i += 1;
            buffer += ((beNDMWDegiData *)*(int *)(list->_data + offset))->_dataSize;
            offset += 4;
        } while (i < list->_count);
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
    bool ready = 0;
    if (_isUseUtil == 1) {
        _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISRDY");
        if (_messenger->getBool(0) == 1) {
            _isRdy = 1;
            ready = 1;
        }
    } else {
        _isRdy = 1;
        ready = 1;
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
    _st0 = 0;
    _st3 = 0;
    _st2 = 0;
    _st1 = 0;
}
}
}

static inline unsigned int sizeOf(const beSaveDataDeliver *d) { return d->_size; }

namespace Gap {
namespace Bec {

void beNDMWMcUtilCtrl::update() {
    if (_isRdy == 1) {
        if (_isUseUtil == 1) {
            beSvDeliver *deliver;
            beNDMWMcSlotList *slots;
            int i;
            int off;
            _messenger->sendNamed("SAVEUTILITY", 0, -1, "GETDELIVER");
            deliver = (beSvDeliver *)_messenger->getObject(0);
            slots = _slot.p;
            i = 0;
            if (i < slots->_count) {
                off = 0;
                do {
                    if (*(int *)(deliver->_actConnect->_data + off) == 1) {
                        (*(beNDMWMcSlot **)(slots->_data + off))->_isConnect = 1;
                        (*(beNDMWMcSlot **)(_slot.p->_data + off))->_totalSize = *(int *)(deliver->_totalSizeList->_data + off);
                        (*(beNDMWMcSlot **)(_slot.p->_data + off))->_freeSize = *(int *)(deliver->_freeSizeList->_data + off);
                        if (*(int *)(deliver->_formatList->_data + off) == 1) {
                            (*(beNDMWMcSlot **)(_slot.p->_data + off))->_isFormat = 1;
                        } else {
                            (*(beNDMWMcSlot **)(_slot.p->_data + off))->_isFormat = 0;
                        }
                    } else {
                        (*(beNDMWMcSlot **)(slots->_data + off))->_isConnect = 0;
                    }
                    slots = _slot.p;
                    i++;
                    off += 4;
                } while (i < slots->_count);
            }
            if (deliver->_useMtap == 1) {
                _isMtap = 1;
            } else {
                _isMtap = 0;
            }
        } else {
            int i;
            int offset;
            beNDMWMcSlotList *slots;
            _isMtap = 1;
            slots = _slot.p;
            i = 0;
            if (i < slots->_count) {
                offset = 0;
                do {
                    i++;
                    (*(beNDMWMcSlot **)(slots->_data + offset))->_isConnect = 1;
                    slots = _slot.p;
                    offset += 4;
                } while (i < slots->_count);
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
                    memset(_svData.p->_data, 0, sizeOf(_svData.p));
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
                _st0 = _st0 + 1;
                _st3 = 0;
                _st2 = 0;
                _st1 = 0;
                break;
            case 1:
                _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISBUSY");
                if (_messenger->getBool(0) == 0) {
                    _st0 = _st0 + 1;
                    _st3 = 0;
                    _st2 = 0;
                    _st1 = 0;
                }
                break;
            case 2:
                _messenger->sendNamed("SAVEUTILITY", 0, -1, "GETRESULT");
                _result = _messenger->getInt(0);
                _isRun = 0;
                _isResult = 1;
                _st0 = _st0 + 1;
                _st3 = 0;
                _st2 = 0;
                _st1 = 0;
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
}
}

static inline int st1(const beNDMWLoadCtrl2CtrlData *data) { return data->_st1; }

namespace Gap {
namespace Bec {

void beNDMWLoadCtrl2::updateRam(beBaseInfoRam *ram) {
    beNDMWLoadCtrl2CtrlData *ctrl;
    beNDMWLoadCtrl2CommonIntf *intf;
    int i;
    int readyCount;
    bool allClosed;
    int j;
    beNDMWLoadSavePlWorkList *flagWork;
    int k;

    if (ram->_dataList == 0) return;
    {
        ctrl = (beNDMWLoadCtrl2CtrlData *)ram->getData("CTRL");
        intf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
        switch (ctrl->_st0) {
        case 0:
            break;
        case 1:
            switch (ctrl->_st1) {
            case 0:
                intf->_mcUtilCtrl.p->generate();
                ctrl->_st1 = ctrl->_st1 + 1;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                break;
            case 1:
                if (intf->_mcUtilCtrl.p->checkReady() == 1) {
                    ctrl->_st0 = 2;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    ctrl->_st1 = 0;
                }
                break;
            }
            break;
        case 2:
            switch (st1(ctrl)) {
            case 0:
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "GENERATE");
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_OPEN");
                ctrl->_st1 = ctrl->_st1 + 1;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                break;
            case 1:
                switch (ctrl->_st2) {
                case 0:
                    _messenger->selectReceivers("MODELCTRL", "j_chrselback", 0);
                    _messenger->appendString("SQ_OPEN");
                    _messenger->dispatchSelected("ISSEQNAME");
                    if (_messenger->getBool(0) == 0) {
                        if (ctrl->_isTitle == 1) {
                            ctrl->_st2 = ctrl->_st2 + 1;
                            ctrl->_st3 = 0;
                        } else {
                            ctrl->_st1 = ctrl->_st1 + 1;
                            ctrl->_st3 = 0;
                            ctrl->_st2 = 0;
                        }
                    }
                    break;
                case 1:
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "ISRUN");
                    if (_messenger->getBool(0) == 1) {
                        _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "SQ_WTIN60");
                    }
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                    break;
                case 2:
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "ISRUN");
                    if (_messenger->getBool(0) == 0) {
                        ctrl->_st1 = ctrl->_st1 + 1;
                        ctrl->_st3 = 0;
                        ctrl->_st2 = 0;
                    }
                    break;
                }
                break;
            case 2:
                _messenger->sendNamed("LOADINTF2_ALL", 0, -1, "GENERATE");
                ctrl->_st1 = ctrl->_st1 + 1;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                break;
            case 3:
                switch (intf->_intfStat) {
                case 0:
                    intf->updateCutConnect();
                    break;
                case 2:
                    break;
                case 3:
                    ctrl->_st1 = ctrl->_st1 + 1;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    break;
                }
                break;
            case 4:
                switch (ctrl->_st2) {
                case 0:
                    i = 0;
                    do {
                        beNDMWLoadSavePlWork *u;
                        intf->_flagWork->get(i)->_isClose = 0;
                        u = intf->_flagWork->get(i);
                        i++;
                        u->_sysStat0 = 2;
                        u->_sysStat3 = 0;
                        u->_sysStat2 = 0;
                        u->_sysStat1 = 0;
                    } while (i < 4);
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                    break;
                case 1:
                    allClosed = 1;
                    j = 0;
                    flagWork = intf->_flagWork;
                    do {
                        if (((beNDMWLoadSavePlWork **)flagWork->_data)[j]->_isClose != 1) { allClosed = 0; break; }
                        j++;
                        flagWork = intf->_flagWork;
                    } while (j < 4);
                    if (allClosed == 1) {
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                    }
                    break;
                case 2:
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "GENERATE");
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "SQ_BLOUT30");
                    _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_CLOSE");
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                    break;
                case 3:
                    _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "ISRUN");
                    if (_messenger->getBool(0) == 0) {
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                    }
                    break;
                case 4: {
                    int common;
                    int difficulty, cameraMode, lightMode;
                    _messenger->sendNamed("LOADINTF2_ALL", 0, -1, "SETSELECT_DATA");
                    {
                    readyCount = 0;
                    for (k = 0; k < 4; k++) {
                        if (intf->_flagWork->get(k)->_isRdy == 1) readyCount++;
                    }
                    }
                    _messenger->sendGroup("GAMERAM", "GETCOMMON");
                    common = ((int)_messenger->getObject(0));
                    ((beDataObjList *)common)->searchInt("NINZU")->_data = readyCount;
                    if (ctrl->_isTitle == 1) {
                        difficulty = intf->_difficultMode;
                        ((beDataObjList *)common)->searchInt("DIFFICULTY")->_data = difficulty;
                        cameraMode = _cameraMode;
                        ((beDataObjList *)common)->searchInt("CAMERAMODE")->_data = cameraMode;
                        lightMode = _lightMode;
                        ((beDataObjList *)common)->searchInt("LIGHTMODE")->_data = lightMode;
                        _messenger->sendGroup("TITLE2", "GAMESTART");
                    }
                    ctrl->_st0 = 3;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    ctrl->_st1 = 0;
                    break;
                }
                }
                break;
            }
            break;
        case 3:
            switch (ctrl->_st1) {
            case 0:
                intf->_mcUtilCtrl.p->remove();
                ctrl->_st1 = ctrl->_st1 + 1;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                break;
            case 1:
                if (intf->_mcUtilCtrl.p->isRemoved() == 1) {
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
                    ctrl->_st0 = ctrl->_st0 + 1;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    ctrl->_st1 = 0;
                }
                break;
            }
            break;
        }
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
    int i;
    message = _messenger->resolveEnumValue(getMessageMetaEnum(), info->_message);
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
            beNDMWLoadCtrl2CtrlData *o = ctrl;
            i = 1;
            o->_st0 = i;
            o->_st3 = 0;
            o->_st2 = 0;
            o->_st1 = 0;
            if (message == 1) {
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
            if (message == 1) {
                common->_isTitle = 1;
            }
            i = 0;
            do {
                {
                igSmartPointer<beNDMWDegiData> degi = beNDMWDegiData::_instantiateRefFromPool(userPool(this));
                common->_gameUseData->append(degi);
                }
                {
                igSmartPointer<beNDMWLoadSavePlWork> flag = beNDMWLoadSavePlWork::_instantiateRefFromPool(userPool(this));
                common->_flagWork->append(flag);
                }
                i++;
            } while (i < 4);
            common->_kindHard = 0;
            common->_mcUtilCtrl.p->init(_messenger, 0);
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
