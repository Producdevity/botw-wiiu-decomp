#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_038a04cc(void* context) {
    if (!context)
        context = fn_0308e578(16);
    if (context) {
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 12) = 0;
        *static_cast<unsigned*>(context) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 8) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 4) = 0;
    }
    return context;
}

extern "C" void fn_038a0514(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_038a0afc(void*);

namespace {
struct FlagClearTarget {
    char unknown_0[0xC];
    u8 flag_c;
};
} // namespace

extern "C" void fn_038a0bac(void* object) {
    if (static_cast<FlagClearTarget*>(object)->flag_c == 0) {
        fn_038a0afc(object);
    }
    static_cast<FlagClearTarget*>(object)->flag_c = 0;
}
