#include "botw/zeroed_pair.h"

extern "C" void fn_02b27174(void* arg0);

namespace {
struct Slot {
    char data[0x16C];
    int active;
    char unknown_170[4];
};

struct SlotArrayOwner {
    char unknown_0[0xEE8];
    Slot slots[3];
};
} // namespace

extern "C" void fn_02475d30(void* object) {
    if (static_cast<SlotArrayOwner*>(object)->slots[0].active != 0) {
        fn_02b27174(static_cast<SlotArrayOwner*>(object)->slots[0].data);
    }
    if (static_cast<SlotArrayOwner*>(object)->slots[1].active != 0) {
        fn_02b27174(static_cast<SlotArrayOwner*>(object)->slots[1].data);
    }
    if (static_cast<SlotArrayOwner*>(object)->slots[2].active != 0) {
        fn_02b27174(static_cast<SlotArrayOwner*>(object)->slots[2].data);
    }
}

extern "C" bool fn_024790dc(void* p) { return false; }

extern "C" bool fn_024790e8(void* p) { return false; }

extern "C" bool fn_024790f0(void* p) { return false; }

extern "C" bool fn_02479100(void* p) { return false; }

extern "C" void* fn_0247919c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" const float data_100bf830;

extern "C" float fn_0247922c(void* p) { return data_100bf830; }
