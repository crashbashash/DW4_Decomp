#ifndef DW4_DATAPUMP_IGMERSENNETWISTERRANDOMNUMBER_H
#define DW4_DATAPUMP_IGMERSENNETWISTERRANDOMNUMBER_H

#include "dw4/datapump/igRandomNumber.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* Random numbers by the Mersenne Twister, MT19937. 2508 bytes. */
class igMersenneTwisterRandomNumber : public igRandomNumber {
public:
    int _mti;                                      /* +8 */
    unsigned int _mt[624];                         /* +12 */
    IG_OBJECT_DEFINE(igMersenneTwisterRandomNumber)
private:
    static igMetaField *k_mti;
public:
    static igMetaField *k_mt;
    virtual void userResetFields(bool resetPersistent);
    virtual void seed(unsigned int seed);
    virtual unsigned int getNumber();
    unsigned int getNumberNonVirtual();
};
}
}

#endif
