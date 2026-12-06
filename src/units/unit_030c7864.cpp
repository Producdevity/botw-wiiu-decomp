#include "botw/teardown.h"

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_030c65f0(void*);

namespace {
struct ZeroCountGate {
    char unknown_0[8];
    s32 count;
};
} // namespace

extern "C" u8 fn_030c73b4(void* object) {
    ZeroCountGate* self = static_cast<ZeroCountGate*>(object);
    s32 result = 1;

    if (self->count == 0 && fn_030c65f0(self) == 0) {
        result = 0;
    }
    return result;
}

extern "C" void fn_030c73fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
