#include "botw/ghs_intrinsics.h"

extern "C" void fn_02b1834c(float* output, const float* input) {
    output[36] = input[0];
    output[37] = input[1];
    output[38] = input[2];
}

extern "C" void fn_02b1a7a4(void* context);

extern "C" void fn_02b1a810(void* context);

extern "C" void fn_02b1a87c(void* context) {
    __schedule_barrier();
    fn_02b1a7a4(context);
    fn_02b1a810(context);
}

extern "C" bool fn_02b1abf0(void* p) { return false; }

extern "C" void fn_02b18140(void*, void*);

namespace {
struct FlagGroupOwner {
    char unknown_0[4];
    char field_4;
    char unknown_5[0xF];
    char flag_14;
    char unknown_15[0x8B];
    char flag_a0;
};
} // namespace

extern "C" void fn_02b1abf8(void* object) {
    FlagGroupOwner* self = static_cast<FlagGroupOwner*>(object);
    char zero = 0;
    self->flag_a0 = zero;
    fn_02b18140(object, &self->field_4);
    self->flag_14 = zero;
}
