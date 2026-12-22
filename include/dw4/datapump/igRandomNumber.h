#ifndef DW4_DATAPUMP_IGRANDOMNUMBER_H
#define DW4_DATAPUMP_IGRANDOMNUMBER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* 8 bytes */
class igRandomNumber : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igRandomNumber)
    virtual void seed(unsigned int seed) = 0;
    virtual unsigned int getNumber() = 0;
};
}
}

#endif
