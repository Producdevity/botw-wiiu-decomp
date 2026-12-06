#include "botw/teardown.h"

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

extern "C" void fn_02b1acb4(void* object) {
    FlagGroupOwner* self = static_cast<FlagGroupOwner*>(object);
    self->flag_a0 = 0;
    fn_02b18140(object, &self->field_4);
    self->flag_14 = 0;
}

extern "C" void fn_02b151f8(void* object, unsigned flags);

extern "C" void fn_02b1b04c(void* object, unsigned flags) {
    teardown::destroy<fn_02b151f8, 0, 0>(object, flags);
}
