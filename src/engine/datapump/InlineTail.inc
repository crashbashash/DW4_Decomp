namespace Gap {
namespace Utils {

unsigned int igMersenneTwisterRandomNumber::getNumber() {
    return getNumberNonVirtual();
}
}
}

namespace Gap {
namespace Utils {

void igLongStack::trimCapacity() {
    int count = _count;

    if (count < _capacity) {
        ((Gap::Core::igDataList *)this)->setCapacity(count, 8);
    }
}

void igMatrixStack::trimCapacity() {
    int count = _count;

    if (count < _capacity) {
        ((Gap::Core::igDataList *)this)->setCapacity(count, 0x40);
    }
}
}
}

