#include "botw/teardown.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032c2ab0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" int fn_037e5ec0(void*);

namespace {
struct ValuePairMemberInitTarget {
    char unknown_0[0x10];
    int value_10;
    int value_14;
    char member[1];
};
} // namespace

extern "C" void* fn_032c2b04(void* self) {
    if (self != 0 || (self = fn_0308e578(0x48)) != 0) {
        static_cast<ValuePairMemberInitTarget*>(self)->value_10 = 0;
        static_cast<ValuePairMemberInitTarget*>(self)->value_14 = 0;
        fn_037e5ec0(static_cast<ValuePairMemberInitTarget*>(self)->member);
    }
    return self;
}

extern "C" int fn_032c2e9c() { return 1; }

extern "C" unsigned data_1054d23c;

extern "C" float data_1054d240;

extern "C" float data_1054d244;

extern "C" unsigned data_1054d248;

extern "C" const float data_102a77a4;

extern "C" const float data_102a77a8;

extern "C" void fn_032c36e8() {
    data_1054d23c = 0;
    data_1054d240 = data_102a77a4;
    data_1054d244 = data_102a77a8;
    data_1054d248 = 0x8004efu;
}
