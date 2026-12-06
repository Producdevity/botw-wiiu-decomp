#include "botw/teardown.h"

extern "C" void fn_03a4c4b0(void* object, int value, int index) {
    *(int*)((char*)object + 192) = value;
    *(unsigned char*)((char*)object + 196) = index;
}

extern "C" void fn_03c485a0(void* object, unsigned flags);

extern "C" void fn_03a4c5d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c485a0, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03a36144(void*, void*, void*, void*);

extern "C" unsigned char data_1035e9b4[];

namespace {
struct TableValueFlagInitTarget {
    char unknown_0[8];
    const void* table;
    char unknown_c[0xCC];
    int value_d8;
    char flag_dc;
};
} // namespace

extern "C" void* fn_03a4c624(void* self, void* first, void* second, void* third) {
    if (self != 0 || (self = fn_0308e578(0xE0)) != 0) {
        fn_03a36144(self, first, second, third);
        static_cast<TableValueFlagInitTarget*>(self)->table = data_1035e9b4;
        static_cast<TableValueFlagInitTarget*>(self)->value_d8 = 0;
        static_cast<TableValueFlagInitTarget*>(self)->flag_dc = 0;
    }
    return self;
}

extern "C" void fn_03a4c728(void* object, int value, int index) {
    *(int*)((char*)object + 216) = value;
    *(unsigned char*)((char*)object + 220) = index;
}

extern "C" void fn_03c4d9c8(void* object, unsigned flags);

extern "C" void fn_03a4c848(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c4d9c8, 0, 0>(object, release_flags);
}
