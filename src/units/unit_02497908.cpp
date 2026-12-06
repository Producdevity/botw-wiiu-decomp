#include "botw/teardown.h"

extern "C" void fn_024963c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef float f32;

extern "C" void fn_02495978(void*);

extern "C" void fn_0249649c(void*);

extern "C" void fn_02496554(void*);

extern "C" void fn_024966c8(void*);

extern "C" f32 data_100c37b4;

namespace {
struct FloatValueTarget {
    char unknown_0[0xB4];
    f32 value_b4;
};
} // namespace

extern "C" void fn_02496744(void* object) {
    fn_02495978(object);
    static_cast<FloatValueTarget*>(object)->value_b4 = data_100c37b4;
    fn_0249649c(object);
    fn_02496554(object);
    fn_024966c8(object);
}
