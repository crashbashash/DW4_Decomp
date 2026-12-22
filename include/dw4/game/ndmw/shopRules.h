#ifndef DW4_GAME_NDMW_SHOPRULES_H
#define DW4_GAME_NDMW_SHOPRULES_H

/* Stats on the XDATA stat list, in list order. */
enum XdataStat {
    XDATA_STAT_STRENGTH,
    XDATA_STAT_DEFENSE,
    XDATA_STAT_WISDOM,
    XDATA_STAT_SPIRIT,
    XDATA_STAT_SPEED,
    XDATA_STAT_MAX_HP,
    XDATA_STAT_MAX_MP,
    XDATA_STAT_COUNT
};

enum {
    XDATA_STAT_CAP = 9999,
    XDATA_HP_MP_CAP = 99999,
    XDATA_COST_FREE_STAT = 45,
    XDATA_COST_STEP = 5,
    XDATA_COST_MAX = 400,
    QUOTE_PROMPT_ROWS = 4
};

/* XDATA price of one upgrade of a stat: one per started step of 5 above 45, at most 400 (a
 * negative price becomes 1). */
static inline void ComputeXdataCost(int &cost, int stat)
{
    int remainder = (stat - XDATA_COST_FREE_STAT) % XDATA_COST_STEP;
    int steps = (stat - XDATA_COST_FREE_STAT - remainder) / XDATA_COST_STEP;
    cost = steps + (remainder != 0);
    cost = cost > XDATA_COST_MAX ? XDATA_COST_MAX : (cost < 0 ? 1 : cost);
}

/* What the window for an amount of bits is opened for: the bank's two counters and the gift to the junk shop. The window
 * knows a fourth, with cells of its own, that nothing asks for. */
enum EditBitMode { EDITBIT_DEPOSIT, EDITBIT_WITHDRAW, EDITBIT_JUNK, EDITBIT_UNUSED };
enum { BIT_DIGITS = 7 };

/* The junk shop: the place of all bits ever given to it in the common COUNTER list, and the sums from which it has more to
 * sell. Nothing can be given beyond the last. */
enum { COUNTER_JUNK_GIFT = 1 };
enum {
    JUNK_GIFT_1 = 1000,
    JUNK_GIFT_2 = 6000,
    JUNK_GIFT_3 = 26000,
    JUNK_GIFT_4 = 86000,
    JUNK_GIFT_5 = 206000,
    JUNK_GIFT_6 = 456000,
    JUNK_GIFT_7 = 956000,
    JUNK_GIFT_8 = 1956000,
    JUNK_GIFT_9 = 3956000,
    JUNK_GIFT_MAX = JUNK_GIFT_9
};

#endif
