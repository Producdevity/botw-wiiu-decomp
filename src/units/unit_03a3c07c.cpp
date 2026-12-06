#include "botw/teardown.h"

extern "C" void fn_03c45880(void* object, unsigned flags);

extern "C" void fn_03a3b538(void* object, unsigned flags) {
    teardown::destroy<fn_03c45880, 0, 0>(object, flags);
}

extern "C" void fn_03a3f360(void*, void*);

extern "C" void fn_03c457e8(void*, unsigned char);

extern "C" float data_1035d3f8;

namespace {
struct Inner {
    char unknown_0[0x4C];
    void* target;
};
struct ValueInnerTarget {
    char unknown_0[0x24];
    int active;
    char unknown_28[4];
    float value;
    char unknown_30[4];
    Inner* inner;
};
} // namespace

extern "C" void fn_03a3bdc8(void* self) {
    fn_03c457e8(self, 0);
    static_cast<ValueInnerTarget*>(self)->value = data_1035d3f8;
    if (static_cast<ValueInnerTarget*>(self)->active != 0) {
        void* target = static_cast<ValueInnerTarget*>(self)->inner->target;
        fn_03a3f360(target, self);
    }
}
